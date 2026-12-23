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

    // ---- D3D9 hardware presenter (MrD3D9Presenter.dll); falls back to GDI+ Paint when unavailable ----
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern int mr_d3d9_init(IntPtr hwnd, int w, int h);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr mr_d3d9_info();
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_resize(int w, int h);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_upload_video(IntPtr data, int w, int h, int stride);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_upload_ui(IntPtr data, int w, int h, int stride);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_present(int hasVideo, int hasUi, int x, int y, int w, int h);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_stats(out int frames, out int vup, out int uup);
    [DllImport("MrD3D9Presenter.dll", CallingConvention = CallingConvention.Cdecl)] static extern void mr_d3d9_shutdown();
    public static volatile bool UseD3D = false;
    static int D3DUiSeq = -1, D3DVidSerial = -1;
    static long D3DLastStats = 0; static int D3DLastFrames = 0;

    public static bool InitD3D(Control target)
    {
        if (Environment.GetEnvironmentVariable("MR_NO_D3D9") != null) { L("D3D9 disabled by MR_NO_D3D9; using GDI+ OnPaint"); return false; }
        try
        {
            int ok = mr_d3d9_init(target.Handle, target.ClientSize.Width, target.ClientSize.Height);
            string info = Marshal.PtrToStringAnsi(mr_d3d9_info());
            L((ok != 0 ? "D3D9 OK: " : "D3D9 init FAILED (fallback to GDI+ OnPaint): ") + info);
            UseD3D = ok != 0;
            if (UseD3D) { target.Resize += delegate { try { mr_d3d9_resize(target.ClientSize.Width, target.ClientSize.Height); PresentD3D(); } catch { } }; D3DLastStats = DateTime.UtcNow.Ticks; }
        }
        catch (Exception ex) { UseD3D = false; L("D3D9 presenter unavailable (fallback to GDI+ OnPaint): " + ex.GetType().Name + " " + ex.Message); }
        return UseD3D;
    }

    // sends only changed layers to the presenter; the presenter's own thread draws with VSync
    public static void PresentD3D()
    {
        if (!UseD3D || Target == null) return;
        Rectangle client = Target.ClientRectangle;
        if (client.Width <= 0 || client.Height <= 0) return;
        float sx = client.Width / (float)W, sy = client.Height / (float)H;
        int hasV = 0, rx = 0, ry = 0, rw = 0, rh = 0;
        lock (VL)
        {
            if (VidFront != null)
            {
                if (D3DVidSerial != VidSerial)
                {
                    GCHandle gh = GCHandle.Alloc(VidFront, GCHandleType.Pinned);
                    try { mr_d3d9_upload_video(gh.AddrOfPinnedObject(), VidW, VidH, VidW * 4); } finally { gh.Free(); }
                    D3DVidSerial = VidSerial;
                }
                hasV = 1;
            }
        }
        if (HaveUi && LastSeq != D3DUiSeq)
        {
            GCHandle gh = GCHandle.Alloc(UiBuf, GCHandleType.Pinned);
            try { mr_d3d9_upload_ui(gh.AddrOfPinnedObject(), W, H, W * 4); } finally { gh.Free(); }
            D3DUiSeq = LastSeq;
        }
        if (++RectTick % 8 == 1 || VidRect.IsEmpty) VidRect = DetectRect();
        if (hasV != 0 && !VidRect.IsEmpty)
        {
            rx = (int)Math.Round(VidRect.X * sx); ry = (int)Math.Round(VidRect.Y * sy);
            rw = (int)Math.Round(VidRect.Width * sx); rh = (int)Math.Round(VidRect.Height * sy);
        }
        else hasV = 0;
        mr_d3d9_present(hasV, HaveUi ? 1 : 0, rx, ry, rw, rh);
        FramesDrawn++;
        long now = DateTime.UtcNow.Ticks;
        if (now - D3DLastStats > 10L * 10000000L)
        {
            int f, vu, uu; mr_d3d9_stats(out f, out vu, out uu);
            L("D3D9 stats presented=" + f + " (+" + (f - D3DLastFrames) + " in " + ((now - D3DLastStats) / 10000000.0).ToString("F1") + "s) videoUploads=" + vu + " uiUploads=" + uu + " vidSerial=" + VidSerial + " vidRect=" + VidRect + " client=" + client.Width + "x" + client.Height);
            D3DLastFrames = f; D3DLastStats = now;
        }
    }
    public static void ShutdownD3D() { if (UseD3D) { UseD3D = false; try { mr_d3d9_shutdown(); } catch { } } }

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
        PaintTimer.Tick += delegate { try { if (Refresh()) { if (UseD3D) PresentD3D(); else Target.Invalidate(); } } catch { } };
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
                if (!UseD3D)
                {
                    BitmapData bd = UiBmp.LockBits(new Rectangle(0, 0, W, H), ImageLockMode.WriteOnly, PixelFormat.Format32bppPArgb);
                    for (int y = 0; y < H; y++) Marshal.Copy(UiBuf, y * W * 4, new IntPtr(bd.Scan0.ToInt64() + y * bd.Stride), W * 4);
                    UiBmp.UnlockBits(bd);
                }
                LastSeq = s1; HaveUi = true; UiUpdates++; changed = true;
                if (GuideOpen)
                {
                    if (GuideUiVisible()) GuideUiGoneSince = DateTime.MinValue;
                    else if (GuideUiGoneSince == DateTime.MinValue) GuideUiGoneSince = DateTime.UtcNow;
                    else if ((DateTime.UtcNow - GuideUiGoneSince).TotalMilliseconds > 1200)
                    {
                        GuideUiGoneSince = DateTime.MinValue;
                        if (RecentOk() && PendingTune != null) { SetGuideOpen(false, "enter"); }
                        else { GuideOpen = false; PendingTune = null; L("VIDEO Guide left the screen: preview suppression off"); }
                    }
                }
            }
        }
        lock (VL) { if (VidDirty) { changed = true; VidDirty = false; } }
        return changed; // repaint only when the UI layer or a new video frame changed (was: every 16 ms tick while video ran)
    }
    static bool VidDirty = false;
    static volatile bool VideoRunning = false;
    static int LastVidSerial = -1; static int VidSerial = 0;

    // video rectangle in 1280x720 UI coordinates; full screen unless the UI shows video only in a sub-window
    static Rectangle VidRect = new Rectangle(0, 0, W, H);
    static int RectTick = 0;
    static Rectangle LastLoggedRect = new Rectangle(0, 0, W, H);
    static Rectangle DetectRect()
    {
        // Video is drawn full screen (1280x720) behind the alpha-blended UI layer, unless the UI has ONE compact,
        // solid, ~16:9 transparent hole (a real PIP box). Scattered transparent pixels (e.g. the transparent bottom
        // strip left by the Options sidebar, whose bounding box was 912x148) must never shrink/squish the video.
        if (!HaveUi) return new Rectangle(0, 0, W, H);
        const int ST = 4, GW = W / ST, GH = H / ST;
        int minx = GW, miny = GH, maxx = -1, maxy = -1; int cnt = 0;
        for (int gy = 0; gy < GH; gy++)
        {
            int row = gy * ST * W * 4;
            for (int gx = 0; gx < GW; gx++)
            {
                if (UiBuf[row + gx * ST * 4 + 3] < 16)
                {
                    cnt++;
                    if (gx < minx) minx = gx; if (gx > maxx) maxx = gx; if (gy < miny) miny = gy; if (gy > maxy) maxy = gy;
                }
            }
        }
        Rectangle full = new Rectangle(0, 0, W, H);
        if (maxx < 0) return Rectangle.Empty; // UI fully opaque: video hidden behind it
        int bw = (maxx - minx + 1) * ST, bh = (maxy - miny + 1) * ST;
        Rectangle res = full;
        string why = "full";
        if (bw > W * 0.9 && bh > H * 0.9) why = "full (hole spans screen)";
        else
        {
            double ar = bw / (double)Math.Max(1, bh);
            int boxCells = (maxx - minx + 1) * (maxy - miny + 1);
            double fill = cnt / (double)Math.Max(1, boxCells);
            bool pip = ar >= 1.45 && ar <= 2.05 && bw >= 240 && bh >= 135 && fill >= 0.80 && bw <= W * 0.75;
            if (pip) { res = new Rectangle(minx * ST, miny * ST, bw, bh); why = "pip"; }
            else why = "full (rejected hole " + (minx * ST) + "," + (miny * ST) + " " + bw + "x" + bh + " ar=" + ar.ToString("F2") + " fill=" + fill.ToString("F2") + ")";
        }
        if (res != LastLoggedRect) { LastLoggedRect = res; L("VIDEO rect " + res + " " + why); }
        return res;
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
                if (VidFront != null && LastVidSerial != VidSerial)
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
        if (GuideOpen || GuideUiVisible())
        {
            if (!GuideOpen) { GuideOpen = true; L("VIDEO Guide detected on screen: preview tunes suppressed until OK"); }
            // Guide preview tune (client tunes every highlighted listing while scrolling): keep the live channel.
            PendingTune = clean; PendingIdx = idx;
            L("VIDEO guide preview tune ignored (Guide open): " + clean + (idx >= 0 ? " idx=" + idx : ""));
            return;
        }
        TunedIndex = idx; TunedUrl = clean;
        if (OnTuned != null) try { OnTuned(idx); } catch { }
        if (clean == CurUrl && VideoRunning && Behind < 0.5) { L("VIDEO tune to current channel ignored (already playing)"); return; }
        SwitchAsync(clean);
    }

    // UI-layer heuristic: the Guide paints its listing grid as opaque dark-blue cells (alpha ~244, B>R).
    static int GuideUiTick = 0; static bool GuideUiLast = false; static DateTime GuideUiGoneSince = DateTime.MinValue;
    static bool GuideUiVisible()
    {
        if (!HaveUi) return false;
        int[,] pts = { { 700, 450 }, { 900, 390 }, { 600, 320 }, { 1000, 280 }, { 800, 390 }, { 500, 450 } };
        int hit = 0;
        for (int i = 0; i < pts.GetLength(0); i++)
        {
            int o = (pts[i, 1] * W + pts[i, 0]) * 4;
            int b = UiBuf[o], g = UiBuf[o + 1], r = UiBuf[o + 2], a = UiBuf[o + 3];
            if (a > 200 && b > r + 20 && b < 140 && r < 60) hit++;
        }
        bool vis = hit >= 3;
        GuideUiLast = vis;
        return vis;
    }

    // ---- Guide scroll preview suppression (launcher tracks Guide open/close) ----
    public static volatile bool GuideOpen = false;
    static string PendingTune = null; static int PendingIdx = -1;
    static string LastGuideKey = ""; static DateTime LastGuideKeyAt = DateTime.MinValue;
    public static void NoteGuideKey(string key) { LastGuideKey = key ?? ""; LastGuideKeyAt = DateTime.UtcNow; }
    static bool RecentOk()
    {
        return LastGuideKey == "enter" && (DateTime.UtcNow - LastGuideKeyAt).TotalSeconds < 4;
    }
    public static void SetGuideOpen(bool open, string why)
    {
        if (open) { if (!GuideOpen) { GuideOpen = true; PendingTune = null; PendingIdx = -1; L("VIDEO Guide opened (" + why + "): preview tunes suppressed until OK"); } return; }
        if (!GuideOpen) return;
        GuideOpen = false;
        string p = PendingTune; int pi = PendingIdx; PendingTune = null; PendingIdx = -1;
        if (why == "enter" && p != null)
        {
            if (p == CurUrl && VideoRunning && Behind < 0.5) { L("VIDEO Guide OK: selected listing is the current channel"); return; }
            L("VIDEO Guide OK: tuning selected listing " + p);
            TunedIndex = pi; TunedUrl = p;
            if (OnTuned != null) try { OnTuned(pi); } catch { }
            SwitchAsync(p);
        }
        else L("VIDEO Guide closed (" + why + ")" + (p != null ? ", preview selection discarded" : ""));
    }

    public static void SwitchAsync(string url)
    {
        int gen = Interlocked.Increment(ref VidGen);
        Thread t = new Thread(delegate () { SwitchWorker(url, gen, -1); });
        t.IsBackground = true; t.Start();
    }

    static void Kill(ref Process p)
    {
        try { if (p != null && !p.HasExited) p.Kill(); } catch { }
        p = null;
    }

    // url = live channel URL; fileOffset < 0 => play live, otherwise play the local timeshift file from that offset (seconds)
    static void SwitchWorker(string url, int gen, double fileOffset)
    {
        Process oldV, oldA;
        lock (VL) { oldV = VidProc; oldA = AudProc; VidProc = null; AudProc = null; }
        Kill(ref oldV); Kill(ref oldA);
        if (gen != VidGen) return;
        string ff = FfmpegPath;
        if (ff == null) { L("VIDEO ffmpeg not found"); return; }
        bool fromFile = fileOffset >= 0 && TsFile != null && File.Exists(TsFile);
        if (!fromFile)
        {
            if (url != CurUrl || TsProc == null) StartTimeshift(url, ff);
            CurUrl = url;
            Behind = 0;
        }
        string src = fromFile
            ? "-ss " + fileOffset.ToString("F2", System.Globalization.CultureInfo.InvariantCulture) + " -re -i \"" + TsFile + "\""
            : "-re -fflags nobuffer -extension_picky 0 -i \"" + url + "\"";
        bool reachedEnd = false;
        try
        {
            var psi = new ProcessStartInfo(ff, "-hide_banner -loglevel error " + (fromFile ? "" : "-flags low_delay ") + src + " -an -vf scale=" + VidW + ":" + VidH + " -pix_fmt bgra -f rawvideo pipe:1");
            psi.UseShellExecute = false; psi.RedirectStandardOutput = true; psi.RedirectStandardError = true; psi.CreateNoWindow = true;
            Process p = Process.Start(psi);
            p.ErrorDataReceived += delegate (object s, DataReceivedEventArgs e) { if (e.Data != null) L("VIDEO ffmpeg: " + e.Data); };
            p.BeginErrorReadLine();
            var apsi = new ProcessStartInfo(ff, "-hide_banner -loglevel error " + src + " -vn -f s16le -ac 2 -ar 48000 pipe:1");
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
            L("VIDEO decoding " + (fromFile ? "timeshift file @" + fileOffset.ToString("F1") + "s (" + Behind.ToString("F0") + "s behind live)" : url));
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
            reachedEnd = gen == VidGen;
            L("VIDEO stream ended " + (fromFile ? "timeshift playback" : url) + (gen != VidGen ? " (switched)" : ""));
        }
        catch (Exception ex) { L("VIDEO decode error " + ex.Message); }
        if (gen == VidGen) VideoRunning = false;
        // timeshift playback caught up with the recorder (end of file) -> back to live
        if (reachedEnd && fromFile && gen == VidGen && CurUrl != null)
        {
            L("VIDEO timeshift reached live edge -> LIVE");
            Behind = 0;
            int g2 = Interlocked.Increment(ref VidGen);
            SwitchWorker(CurUrl, g2, -1);
        }
    }

    // ---- local timeshift buffer: stream-copy of the tuned channel into %TEMP%\mr-timeshift-<pid>.ts ----
    static Process TsProc = null;
    static string TsFile = null;
    static DateTime TsStart = DateTime.MinValue;   // wall clock when the first byte landed in the file
    static volatile bool TsHasData = false;
    public static double Behind = 0;      // seconds behind the live edge (0 = live)
    const double TsStep = 10.0;

    static void StopTimeshift()
    {
        Process t = TsProc; TsProc = null;
        Kill(ref t);
        if (TsFile != null) { try { if (File.Exists(TsFile)) File.Delete(TsFile); } catch { } }
        TsHasData = false; TsStart = DateTime.MinValue;
    }

    static void StartTimeshift(string url, string ff)
    {
        StopTimeshift();
        try
        {
            TsFile = Path.Combine(Path.GetTempPath(), "mr-timeshift-" + Process.GetCurrentProcess().Id + ".ts");
            try { foreach (string old in Directory.GetFiles(Path.GetTempPath(), "mr-timeshift-*.ts")) { try { File.Delete(old); } catch { } } } catch { }
            var psi = new ProcessStartInfo(ff, "-hide_banner -loglevel error -extension_picky 0 -i \"" + url + "\" -c copy -f mpegts -flush_packets 1 \"" + TsFile + "\"");
            psi.UseShellExecute = false; psi.CreateNoWindow = true; psi.RedirectStandardError = true;
            Process t = Process.Start(psi);
            t.ErrorDataReceived += delegate (object s, DataReceivedEventArgs e) { };
            t.BeginErrorReadLine();
            TsProc = t;
            Thread w = new Thread(delegate ()
            {
                for (int i = 0; i < 600 && TsProc == t; i++)
                {
                    try { if (File.Exists(TsFile) && new FileInfo(TsFile).Length > 0) { TsStart = DateTime.UtcNow; TsHasData = true; L("VIDEO timeshift buffer recording " + TsFile); return; } } catch { }
                    Thread.Sleep(100);
                }
            });
            w.IsBackground = true; w.Start();
        }
        catch (Exception ex) { L("VIDEO timeshift recorder failed: " + ex.Message); TsProc = null; }
    }

    static double BufferedSeconds()
    {
        if (!TsHasData || TsStart == DateTime.MinValue) return 0;
        return Math.Max(0, (DateTime.UtcNow - TsStart).TotalSeconds);
    }

    static void PlayAt(double behind)
    {
        Behind = behind;
        double off = Math.Max(0, BufferedSeconds() - behind - 1.0);
        int gen = Interlocked.Increment(ref VidGen);
        string url = CurUrl;
        Thread t = new Thread(delegate () { SwitchWorker(url, gen, off); });
        t.IsBackground = true; t.Start();
    }

    static void GoLive(string why)
    {
        Behind = 0;
        L("VIDEO " + why + " -> LIVE");
        SwitchAsync(CurUrl);
    }

    public static string Rewind()
    {
        if (CurUrl == null) return "Nothing playing";
        double avail = BufferedSeconds();
        if (TsProc == null || avail < 4) return "Rewind: timeshift buffer still filling";
        double target = Behind + TsStep;
        double maxBehind = Math.Max(0, avail - 3.0);
        if (target > maxBehind) target = maxBehind;
        if (target <= Behind + 0.5) return "Rewind: at start of buffer (" + Behind.ToString("F0") + "s behind live)";
        if (Paused) { Paused = false; }
        PlayAt(target);
        string m = "<< " + target.ToString("F0") + "s behind live";
        L("VIDEO rewind " + m);
        return m;
    }

    public static string FastForward()
    {
        if (CurUrl == null) return "Nothing playing";
        if (Behind < 0.5) { string m0 = "Live (already at live edge)"; L("VIDEO ff: " + m0); return m0; }
        if (Paused) { Paused = false; }
        double target = Behind - TsStep;
        if (target < 3.0) { GoLive("fast-forward"); return "Live"; }
        PlayAt(target);
        string m = ">> " + target.ToString("F0") + "s behind live";
        L("VIDEO fast-forward " + m);
        return m;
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
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)] struct WAVEOUTCAPS { public ushort wMid, wPid; public uint vDriverVersion; [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string szPname; public uint dwFormats; public ushort wChannels, wReserved1; public uint dwSupport; }
    [DllImport("winmm.dll", CharSet = CharSet.Unicode)] static extern uint waveOutGetNumDevs();
    [DllImport("winmm.dll", CharSet = CharSet.Unicode)] static extern uint waveOutGetDevCaps(uint uDeviceID, ref WAVEOUTCAPS pwoc, uint cbwoc);
    static int PickAudioDevice(out string pickedName)
    {
        string want = Environment.GetEnvironmentVariable("MR_AUDIO_DEVICE");
        if (string.IsNullOrEmpty(want)) want = "DENON";
        uint n = waveOutGetNumDevs();
        for (uint i = 0; i < n; i++)
        {
            WAVEOUTCAPS c = new WAVEOUTCAPS();
            if (waveOutGetDevCaps(i, ref c, (uint)Marshal.SizeOf(typeof(WAVEOUTCAPS))) == 0 && c.szPname != null && c.szPname.IndexOf(want, StringComparison.OrdinalIgnoreCase) >= 0)
            {
                pickedName = c.szPname;
                return (int)i;
            }
        }
        pickedName = "WAVE_MAPPER (default)";
        return -1;
    }

    // playback controls (launcher keys): pause/play, volume, mute
    public static volatile bool Paused = false;
    public static volatile bool Muted = false;
    public static volatile int Volume = 100;
    static IntPtr CurWo = IntPtr.Zero;
    static uint VolDword() { int v = Muted ? 0 : Volume; uint w = (uint)(v * 0xFFFF / 100); return w | (w << 16); }
    static void ApplyVolume() { IntPtr h = CurWo; if (h != IntPtr.Zero) try { waveOutSetVolume(h, VolDword()); } catch { } }
    static DateTime PausedAt = DateTime.MinValue;
    public static string TogglePause()
    {
        if (!Paused)
        {
            Paused = true; PausedAt = DateTime.UtcNow;
            IntPtr h0 = CurWo; if (h0 != IntPtr.Zero) try { waveOutPause(h0); } catch { }
            string m0 = "PAUSED (P / Space to resume)"; L("VIDEO " + m0 + (Behind > 0.5 ? " at " + Behind.ToString("F0") + "s behind live" : "")); return m0;
        }
        // resuming
        double pausedFor = PausedAt == DateTime.MinValue ? 0 : (DateTime.UtcNow - PausedAt).TotalSeconds;
        Paused = false;
        IntPtr h1 = CurWo; if (h1 != IntPtr.Zero) try { waveOutRestart(h1); } catch { }
        string m1 = "Playing";
        if (Behind < 0.5 && pausedFor > 2.0 && TsProc != null && BufferedSeconds() > pausedFor + 2)
        {
            // live pipes kept only a little; continue from the timeshift buffer where we paused
            PlayAt(pausedFor);
            m1 = "Playing " + pausedFor.ToString("F0") + "s behind live (>> to catch up)";
        }
        L("VIDEO resumed: " + m1); return m1;
    }
    public static string ToggleMute() { Muted = !Muted; ApplyVolume(); string m = Muted ? "Muted" : "Unmuted, volume " + Volume + "%"; L("VIDEO " + m); return m; }
    public static string ChangeVolume(int d) { Volume = Math.Max(0, Math.Min(100, Volume + d)); if (d > 0) Muted = false; ApplyVolume(); string m = "Volume " + Volume + "%" + (Muted ? " (muted)" : ""); L("VIDEO " + m); return m; }

    static void AudioLoop(Process a, int gen)
    {
        IntPtr wo;
        WAVEFORMATEX f = new WAVEFORMATEX(); f.wFormatTag = 1; f.nChannels = 2; f.nSamplesPerSec = 48000; f.wBitsPerSample = 16; f.nBlockAlign = 4; f.nAvgBytesPerSec = 48000 * 4;
        string devName; int devId = PickAudioDevice(out devName);
        if (waveOutOpen(out wo, devId, ref f, IntPtr.Zero, IntPtr.Zero, 0) != 0) { L("VIDEO waveOutOpen failed dev=" + devId + " (" + devName + ")"); return; }
        CurWo = wo; ApplyVolume(); bool audioPaused = false;
        L("VIDEO audio output opened (waveOut dev=" + devId + " " + devName + "), volume " + Volume + "%");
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
                    while (gen == VidGen && (Marshal.ReadInt32(hp, (int)Marshal.OffsetOf(typeof(WAVEHDR), "dwFlags")) & 1) == 0) Thread.Sleep(5);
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
        StopTimeshift();
        Process v, a; lock (VL) { v = VidProc; a = AudProc; VidProc = null; AudProc = null; }
        Kill(ref v); Kill(ref a);
    }
    public static string Stats() { return "frames=" + FramesDrawn + " ui=" + UiUpdates + " vidRect=" + VidRect; }
}
