using System;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.IO;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;

// MrVideo.cs - in-window live video for the Mediaroom desktop stand-in.
// The TV2Engine stand-in publishes the client UI layer (1280x720, premultiplied ARGB, transparent where video shows)
// and the URL of the client's own TV2AVEngine tune call through shared memory "Local\MrUiFrame".
// This composites: black background, decoded video (ffmpeg, async) in the video rectangle, then the UI layer on top.
internal static class MrVideo
{
    const int W = 1280, H = 720, HDR = 20 + 1024 + 256, PXOFF = 20 + 1024 + 256;
    [DllImport("kernel32.dll", CharSet = CharSet.Ansi, SetLastError = true)] static extern IntPtr OpenFileMappingA(uint access, bool inherit, string name);
    [DllImport("kernel32.dll", SetLastError = true)] static extern IntPtr MapViewOfFile(IntPtr h, uint access, uint hi, uint lo, UIntPtr bytes);
    [DllImport("kernel32.dll")] static extern uint GetTickCount();

    static IntPtr View = IntPtr.Zero;
    static byte[] UiBuf = new byte[W * H * 4];
    static Bitmap UiBmp = new Bitmap(W, H, PixelFormat.Format32bppPArgb);
    static int LastSeq = -1;
    static int LastTuneSeq = 0;
    static bool HaveUi = false;

    // video frames
    static readonly object VL = new object();
    static byte[] VidFront = null; static int VidW = 960, VidH = 540;
    static Bitmap VidBmp = null;
    static volatile int VidGen = 0;
    static Process VidProc = null, AudProc = null;
    static string CurUrl = null;
    public static volatile int TunedIndex = -1;
    public static string TunedUrl = null;
    static Thread WatchThread;
    static System.Windows.Forms.Timer PaintTimer;
    static Control Target;
    static long FramesDrawn = 0, UiUpdates = 0;
    static Bitmap Back = null;

    static void L(string m) { try { MrDesktopLauncherLog(m); } catch { } }
    public static Action<string> Logger = null;
    static void MrDesktopLauncherLog(string m) { if (Logger != null) Logger(m); }

    static bool Map()
    {
        if (View != IntPtr.Zero) return true;
        IntPtr h = OpenFileMappingA(0x0002 | 0x0004, false, "Local\\MrUiFrame");
        if (h == IntPtr.Zero) return false;
        View = MapViewOfFile(h, 0x0002 | 0x0004, 0, 0, UIntPtr.Zero);
        return View != IntPtr.Zero;
    }

    public static void Start(Control target)
    {
        Target = target;
        WatchThread = new Thread(Watch); WatchThread.IsBackground = true; WatchThread.Start();
        PaintTimer = new System.Windows.Forms.Timer();
        PaintTimer.Interval = 16;
        PaintTimer.Tick += delegate { try { if (Refresh()) Target.Invalidate(); } catch { } };
        PaintTimer.Start();
    }

    static string ReadStr(int off, int max)
    {
        byte[] b = new byte[max];
        Marshal.Copy(new IntPtr(View.ToInt64() + off), b, 0, max);
        int n = Array.IndexOf(b, (byte)0); if (n < 0) n = max;
        return System.Text.Encoding.ASCII.GetString(b, 0, n);
    }

    // returns true if something changed
    static bool Refresh()
    {
        if (!Map()) return false;
        Marshal.WriteInt32(View, 16, unchecked((int)GetTickCount()));
        bool changed = false;
        int s1 = Marshal.ReadInt32(View, 0);
        if ((s1 & 1) == 0 && s1 != LastSeq)
        {
            Marshal.Copy(new IntPtr(View.ToInt64() + PXOFF), UiBuf, 0, UiBuf.Length);
            int s2 = Marshal.ReadInt32(View, 0);
            if (s1 == s2)
            {
                BitmapData bd = UiBmp.LockBits(new Rectangle(0, 0, W, H), ImageLockMode.WriteOnly, PixelFormat.Format32bppPArgb);
                for (int y = 0; y < H; y++) Marshal.Copy(UiBuf, y * W * 4, new IntPtr(bd.Scan0.ToInt64() + y * bd.Stride), W * 4);
                UiBmp.UnlockBits(bd);
                LastSeq = s1; HaveUi = true; UiUpdates++; changed = true;
            }
        }
        lock (VL) { if (VidDirty) { changed = true; VidDirty = false; } }
        return changed || VideoRunning;
    }
    static bool VidDirty = false;
    static volatile bool VideoRunning = false;
    static int LastVidSerial = -1; static int VidSerial = 0;

    // video rectangle in 1280x720 UI coordinates; full screen unless the UI shows video only in a sub-window
    static Rectangle VidRect = new Rectangle(0, 0, W, H);
    static int RectTick = 0;
    static Rectangle DetectRect()
    {
        // Find bounding box of (almost) transparent pixels in the UI layer; if it covers most of the screen use full screen.
        if (!HaveUi) return new Rectangle(0, 0, W, H);
        int minx = W, miny = H, maxx = -1, maxy = -1; int cnt = 0;
        for (int y = 0; y < H; y += 4)
        {
            int row = y * W * 4;
            for (int x = 0; x < W; x += 4)
            {
                if (UiBuf[row + x * 4 + 3] < 16)
                {
                    cnt++;
                    if (x < minx) minx = x; if (x > maxx) maxx = x; if (y < miny) miny = y; if (y > maxy) maxy = y;
                }
            }
        }
        if (maxx < 0) return Rectangle.Empty; // UI fully opaque: video hidden behind it
        int bw = maxx - minx + 4, bh = maxy - miny + 4;
        if (bw > W * 0.9 && bh > H * 0.9) return new Rectangle(0, 0, W, H);
        // ignore tiny transparent specks
        if (bw < 80 || bh < 60) return new Rectangle(0, 0, W, H);
        return new Rectangle(minx, miny, bw, bh);
    }

    public static void Paint(Graphics g, Rectangle client)
    {
        if (Back == null || Back.Width != Math.Max(1, client.Width) || Back.Height != Math.Max(1, client.Height))
        {
            if (Back != null) Back.Dispose();
            Back = new Bitmap(Math.Max(1, client.Width), Math.Max(1, client.Height), PixelFormat.Format32bppPArgb);
        }
        using (Graphics bg = Graphics.FromImage(Back))
        {
            bg.Clear(Color.Black);
            bg.InterpolationMode = InterpolationMode.Bilinear;
            bg.PixelOffsetMode = PixelOffsetMode.Half;
            float sx = client.Width / (float)W, sy = client.Height / (float)H;
            lock (VL)
            {
                if (VidFront != null)
                {
                    if (VidBmp == null || VidBmp.Width != VidW || VidBmp.Height != VidH) { if (VidBmp != null) VidBmp.Dispose(); VidBmp = new Bitmap(VidW, VidH, PixelFormat.Format32bppArgb); }
                    BitmapData bd = VidBmp.LockBits(new Rectangle(0, 0, VidW, VidH), ImageLockMode.WriteOnly, PixelFormat.Format32bppArgb);
                    for (int y = 0; y < VidH; y++) Marshal.Copy(VidFront, y * VidW * 4, new IntPtr(bd.Scan0.ToInt64() + y * bd.Stride), VidW * 4);
                    VidBmp.UnlockBits(bd);
                    LastVidSerial = VidSerial;
                }
            }
            if (++RectTick % 8 == 1 || VidRect.IsEmpty) VidRect = DetectRect();
            if (VidBmp != null && !VidRect.IsEmpty)
                bg.DrawImage(VidBmp, new RectangleF(VidRect.X * sx, VidRect.Y * sy, VidRect.Width * sx, VidRect.Height * sy), new RectangleF(0, 0, VidW, VidH), GraphicsUnit.Pixel);
            if (HaveUi) bg.DrawImage(UiBmp, new Rectangle(0, 0, client.Width, client.Height), new Rectangle(0, 0, W, H), GraphicsUnit.Pixel);
        }
        g.DrawImageUnscaled(Back, 0, 0);
        FramesDrawn++;
    }

    // ---- tune following: read the client's tune URL from shared memory ----
    static void Watch()
    {
        for (;;)
        {
            try
            {
                if (Map())
                {
                    int ts = Marshal.ReadInt32(View, 12);
                    if (ts != LastTuneSeq)
                    {
                        LastTuneSeq = ts;
                        string url = ReadStr(20, 1024);
                        L("VIDEO client tune url: " + url);
                        OnTune(url);
                    }
                }
            }
            catch (Exception ex) { L("VIDEO watch error " + ex.Message); }
            Thread.Sleep(40);
        }
    }

    public static Func<string, int> UrlToIndex = null;
    public static Action<int> OnTuned = null;
    static void OnTune(string url)
    {
        if (string.IsNullOrEmpty(url)) return;
        string clean = url;
        int amp = clean.LastIndexOf("&ch=", StringComparison.Ordinal);
        if (amp > 0) clean = clean.Substring(0, amp);
        int idx = UrlToIndex != null ? UrlToIndex(clean) : -1;
        TunedIndex = idx; TunedUrl = clean;
        if (OnTuned != null) try { OnTuned(idx); } catch { }
        SwitchAsync(clean);
    }

    public static void SwitchAsync(string url)
    {
        int gen = Interlocked.Increment(ref VidGen);
        Thread t = new Thread(delegate () { SwitchWorker(url, gen); });
        t.IsBackground = true; t.Start();
    }

    static void Kill(ref Process p)
    {
        try { if (p != null && !p.HasExited) p.Kill(); } catch { }
        p = null;
    }

    static void SwitchWorker(string url, int gen)
    {
        Process oldV, oldA;
        lock (VL) { oldV = VidProc; oldA = AudProc; VidProc = null; AudProc = null; }
        Kill(ref oldV); Kill(ref oldA);
        if (gen != VidGen) return;
        string ff = FfmpegPath;
        if (ff == null) { L("VIDEO ffmpeg not found"); return; }
        CurUrl = url;
        try
        {
            var psi = new ProcessStartInfo(ff, "-hide_banner -loglevel error -fflags nobuffer -flags low_delay -i \"" + url + "\" -an -vf scale=" + VidW + ":" + VidH + " -pix_fmt bgra -f rawvideo pipe:1");
            psi.UseShellExecute = false; psi.RedirectStandardOutput = true; psi.RedirectStandardError = true; psi.CreateNoWindow = true;
            Process p = Process.Start(psi);
            p.ErrorDataReceived += delegate (object s, DataReceivedEventArgs e) { if (e.Data != null) L("VIDEO ffmpeg: " + e.Data); };
            p.BeginErrorReadLine();
            var apsi = new ProcessStartInfo(ff, "-hide_banner -loglevel error -fflags nobuffer -i \"" + url + "\" -vn -f s16le -ac 2 -ar 48000 pipe:1");
            apsi.UseShellExecute = false; apsi.RedirectStandardOutput = true; apsi.CreateNoWindow = true;
            Process a = null;
            try
            {
                a = Process.Start(apsi);
                Thread at = new Thread(delegate () { AudioLoop(a, gen); }); at.IsBackground = true; at.Start();
            }
            catch (Exception aex) { L("VIDEO audio start failed " + aex.Message); }
            lock (VL) { if (gen != VidGen) { Process pv = p; Kill(ref pv); Kill(ref a); return; } VidProc = p; AudProc = a; }
            VideoRunning = true;
            L("VIDEO decoding " + url);
            Stream so = p.StandardOutput.BaseStream;
            int size = VidW * VidH * 4; byte[] buf = new byte[size];
            while (gen == VidGen)
            {
                while (Paused && gen == VidGen) Thread.Sleep(30);
                int got = 0;
                while (got < size) { int n = so.Read(buf, got, size - got); if (n <= 0) break; got += n; }
                if (got < size) break;
                lock (VL) { byte[] tmp = VidFront; VidFront = buf; buf = tmp ?? new byte[size]; VidDirty = true; VidSerial++; }
            }
            L("VIDEO stream ended " + url + (gen != VidGen ? " (switched)" : ""));
        }
        catch (Exception ex) { L("VIDEO decode error " + ex.Message); }
        if (gen == VidGen) VideoRunning = false;
    }
    public static string FfmpegPath = null;

    // ---- audio via waveOut ----
    [StructLayout(LayoutKind.Sequential)] struct WAVEFORMATEX { public ushort wFormatTag, nChannels; public uint nSamplesPerSec, nAvgBytesPerSec; public ushort nBlockAlign, wBitsPerSample, cbSize; }
    [StructLayout(LayoutKind.Sequential)] struct WAVEHDR { public IntPtr lpData; public uint dwBufferLength, dwBytesRecorded; public IntPtr dwUser; public uint dwFlags, dwLoops; public IntPtr lpNext, reserved; }
    [DllImport("winmm.dll")] static extern int waveOutOpen(out IntPtr h, int dev, ref WAVEFORMATEX f, IntPtr cb, IntPtr inst, int flags);
    [DllImport("winmm.dll")] static extern int waveOutPrepareHeader(IntPtr h, IntPtr hdr, int size);
    [DllImport("winmm.dll")] static extern int waveOutUnprepareHeader(IntPtr h, IntPtr hdr, int size);
    [DllImport("winmm.dll")] static extern int waveOutWrite(IntPtr h, IntPtr hdr, int size);
    [DllImport("winmm.dll")] static extern int waveOutReset(IntPtr h);
    [DllImport("winmm.dll")] static extern int waveOutClose(IntPtr h);
    [DllImport("winmm.dll")] static extern int waveOutSetVolume(IntPtr h, uint vol);
    [DllImport("winmm.dll")] static extern int waveOutPause(IntPtr h);
    [DllImport("winmm.dll")] static extern int waveOutRestart(IntPtr h);

    // playback controls (launcher keys): pause/play, volume, mute
    public static volatile bool Paused = false;
    public static volatile bool Muted = false;
    public static volatile int Volume = 100;
    static IntPtr CurWo = IntPtr.Zero;
    static uint VolDword() { int v = Muted ? 0 : Volume; uint w = (uint)(v * 0xFFFF / 100); return w | (w << 16); }
    static void ApplyVolume() { IntPtr h = CurWo; if (h != IntPtr.Zero) try { waveOutSetVolume(h, VolDword()); } catch { } }
    public static string TogglePause() { Paused = !Paused; IntPtr h = CurWo; if (h != IntPtr.Zero) try { if (Paused) waveOutPause(h); else waveOutRestart(h); } catch { } string m = Paused ? "PAUSED (P to resume)" : "Playing"; L("VIDEO " + m); return m; }
    public static string ToggleMute() { Muted = !Muted; ApplyVolume(); string m = Muted ? "Muted" : "Unmuted, volume " + Volume + "%"; L("VIDEO " + m); return m; }
    public static string ChangeVolume(int d) { Volume = Math.Max(0, Math.Min(100, Volume + d)); if (d > 0) Muted = false; ApplyVolume(); string m = "Volume " + Volume + "%" + (Muted ? " (muted)" : ""); L("VIDEO " + m); return m; }

    static void AudioLoop(Process a, int gen)
    {
        IntPtr wo;
        WAVEFORMATEX f = new WAVEFORMATEX(); f.wFormatTag = 1; f.nChannels = 2; f.nSamplesPerSec = 48000; f.wBitsPerSample = 16; f.nBlockAlign = 4; f.nAvgBytesPerSec = 48000 * 4;
        if (waveOutOpen(out wo, -1, ref f, IntPtr.Zero, IntPtr.Zero, 0) != 0) { L("VIDEO waveOutOpen failed"); return; }
        CurWo = wo; ApplyVolume(); bool audioPaused = false;
        L("VIDEO audio output opened (waveOut), volume " + Volume + "%");
        const int NB = 8, BS = 48000 * 4 / 20; // 50 ms buffers
        IntPtr[] hdrs = new IntPtr[NB]; bool[] queued = new bool[NB];
        int hs = Marshal.SizeOf(typeof(WAVEHDR));
        for (int i = 0; i < NB; i++) { hdrs[i] = Marshal.AllocHGlobal(hs); WAVEHDR h = new WAVEHDR(); h.lpData = Marshal.AllocHGlobal(BS); h.dwBufferLength = BS; Marshal.StructureToPtr(h, hdrs[i], false); }
        try
        {
            Stream s = a.StandardOutput.BaseStream; int next = 0;
            byte[] buf = new byte[BS];
            while (gen == VidGen)
            {
                if (Paused != audioPaused) { audioPaused = Paused; try { if (audioPaused) waveOutPause(wo); else waveOutRestart(wo); } catch { } }
                if (Paused) { Thread.Sleep(30); continue; }
                IntPtr hp = hdrs[next];
                if (queued[next])
                {
                    while (gen == VidGen && (Marshal.ReadInt32(hp, IntPtr.Size + 4 + IntPtr.Size + IntPtr.Size) & 1) == 0) Thread.Sleep(5);
                    if (gen != VidGen) break;
                    waveOutUnprepareHeader(wo, hp, hs);
                }
                int got = 0;
                while (got < BS) { int n = s.Read(buf, got, BS - got); if (n <= 0) break; got += n; }
                if (got <= 0) break;
                WAVEHDR h = (WAVEHDR)Marshal.PtrToStructure(hp, typeof(WAVEHDR));
                Marshal.Copy(buf, 0, h.lpData, got);
                h.dwBufferLength = (uint)got; h.dwFlags = 0;
                Marshal.StructureToPtr(h, hp, false);
                waveOutPrepareHeader(wo, hp, hs);
                waveOutWrite(wo, hp, hs);
                queued[next] = true;
                next = (next + 1) % NB;
            }
        }
        catch (Exception ex) { L("VIDEO audio error " + ex.Message); }
        finally
        {
            try { waveOutReset(wo); } catch { }
            for (int i = 0; i < NB; i++) { try { if (queued[i]) waveOutUnprepareHeader(wo, hdrs[i], hs); } catch { } WAVEHDR h = (WAVEHDR)Marshal.PtrToStructure(hdrs[i], typeof(WAVEHDR)); Marshal.FreeHGlobal(h.lpData); Marshal.FreeHGlobal(hdrs[i]); }
            if (CurWo == wo) CurWo = IntPtr.Zero;
            waveOutClose(wo);
        }
    }

    public static void StopAll()
    {
        Interlocked.Increment(ref VidGen);
        Process v, a; lock (VL) { v = VidProc; a = AudProc; VidProc = null; AudProc = null; }
        Kill(ref v); Kill(ref a);
    }
    public static string Stats() { return "frames=" + FramesDrawn + " ui=" + UiUpdates + " vidRect=" + VidRect; }
}
