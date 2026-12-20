$ErrorActionPreference = 'Stop'
$root = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
function Rep([string]$s, [string]$old, [string]$new, [string]$what) {
  $i = $s.IndexOf($old)
  if ($i -lt 0) { throw "not found: $what" }
  if ($s.IndexOf($old, $i + 1) -ge 0) { throw "multiple: $what" }
  return $s.Substring(0, $i) + $new + $s.Substring($i + $old.Length)
}
# ---- mock server ----
$p = Join-Path $root 'src\MrMockServer.cs'
$s = [IO.File]::ReadAllText($p)
$nl = [string][char]10
# listings: catalog with an empty entries element (b = empty array, not null)
$s = Rep $s '<GetListingsInBackgroundResponse xmlns=\"Microsoft.TV2.MD\"><catalog /></GetListingsInBackgroundResponse>' '<GetListingsInBackgroundResponse xmlns=\"Microsoft.TV2.MD\"><catalog version=\"1\"><entries></entries></catalog></GetListingsInBackgroundResponse>' 'listings'
# media descriptions: attach a NEWLIVE service to each ServiceCollection so the tune URL is not empty
$oldMd = 'isHD=\"false\" /></MediaDescription>");'
$newMd = 'isHD=\"false\"><ServiceCollectionService serviceId=\"" + SvcGuid(i) + "\" serviceOrder=\"0\" /></ServiceCollection></MediaDescription>");' + $nl + '    }' + $nl + '    for (int i = 0; i < Channels.Length; i++) {' + $nl + '      sb.Append("<Service id=\"" + SvcGuid(i) + "\" name=\"" + System.Security.SecurityElement.Escape(Channels[i]) + "\" subSystem=\"NEWLIVE\"><data>&lt;LiveServiceData ver=\"1.0\"&gt;&lt;mcast address=\"239.100.0." + (i + 1) + ":5000\"/&gt;&lt;/LiveServiceData&gt;</data></Service>");'
$s = Rep $s $oldMd $newMd 'mediadesc'
$s = Rep $s '  static string ChannelMapXml() {' ('  static Guid SvcGuid(int i) { return new Guid(string.Format("eeeeeeee-0000-0000-0000-{0:x12}", i + 1)); }' + $nl + '  static string ChannelMapXml() {') 'svcguid'
# rights
$oldR = '      bin = new byte[6];' + $nl + '      return "[binary GetRights response, 6 bytes, no rights]";'
$newR = '      bin = RightsBlob();' + $nl + '      return "[binary GetRights v1 response, " + bin.Length + " bytes, Play rights for " + Channels.Length + " mock channels]";'
$s = Rep $s $oldR $newR 'rights'
$rightsFn = @'
  // GetRights v1: version(4)=1, flags(7)=0 (no error, VLC rights field), skip 5, ushort result 0, ushort count,
  // per entry: Guid, VLC rights (7 = Play|Pause|Record), uint32 start secs, uint32 end secs since 2000-01-01 UTC
  static byte[] RightsBlob() {
    var ms = new MemoryStream();
    ms.WriteByte(0x10); ms.WriteByte(0x00);
    ms.WriteByte(0x00); ms.WriteByte(0x00);
    ms.WriteByte((byte)(Channels.Length & 0xff)); ms.WriteByte((byte)(Channels.Length >> 8));
    uint start = 0;
    uint end = (uint)(new DateTime(2036, 1, 1, 0, 0, 0, DateTimeKind.Utc) - new DateTime(2000, 1, 1, 0, 0, 0, DateTimeKind.Utc)).TotalSeconds;
    for (int i = 0; i < Channels.Length; i++) {
      ms.Write(ChanGuid(i).ToByteArray(), 0, 16);
      ms.WriteByte(0x07);
      ms.Write(BitConverter.GetBytes(start), 0, 4);
      ms.Write(BitConverter.GetBytes(end), 0, 4);
    }
    return ms.ToArray();
  }

'@
$rightsFn = $rightsFn.Replace([string][char]13 + [char]10, $nl)
$s = Rep $s '  static string SoapResp(string path, string soapAction, out byte[] bin) {' ($rightsFn + '  static string SoapResp(string path, string soapAction, out byte[] bin) {') 'rightsfn'
[IO.File]::WriteAllText($p, $s)
'mock patched'
# ---- engine: text clipping ----
$p = Join-Path $root 'src\tv2engine_stub.c'
$s = [IO.File]::ReadAllText($p)
$nl = if ($s.Contains([string][char]13 + [char]10)) { [string][char]13 + [char]10 } else { [string][char]10 }
$decl = 'extern GpStatus WINAPI GdipDrawString(GpGraphics*, const WCHAR*, INT, const GpFont*, const void*, const void*, GpBrush*);'
$s = Rep $s $decl ($decl + $nl + 'extern GpStatus WINAPI GdipStringFormatGetGenericTypographic(void**);' + $nl + 'extern GpStatus WINAPI GdipMeasureString(GpGraphics*, const WCHAR*, INT, const GpFont*, const void*, const void*, void*, INT*, INT*);') 'decl'
$oldT = 'GdipDrawString(g, txt, -1, f, &(RectF_){ x, y - sz, 4000.0f, sz * 1.6f }, NULL, br); }'
$newT = 'void* sf = NULL; GdipStringFormatGetGenericTypographic(&sf); float use = sz; RectF_ bb = {0,0,0,0}; unsigned cw = t->iw; if (sf && cw > 0 && GdipMeasureString(g, txt, -1, f, &(RectF_){ 0, 0, 10000.0f, sz * 3.0f }, sf, &bb, NULL, NULL) == 0 && bb.w + x > (float)cw && bb.w > 0) { use = sz * ((float)cw - x) / bb.w * 0.99f; GdipDeleteFont(f); f = NULL; GdipCreateFont(g_family, use, 0, 2, &f); logf_("   RENDER text shrink %.1f -> %.1f (measured %.0f, canvas %u)", sz, use, bb.w, cw); } if (f) GdipDrawString(g, txt, -1, f, &(RectF_){ x, y - sz, 4000.0f, sz * 1.6f }, sf, br); }'
$s = Rep $s $oldT $newT 'draw'
[IO.File]::WriteAllText($p, $s)
'engine patched'
# ---- launcher: key injection ----
$p = Join-Path $root 'src\MrDesktopLauncher.cs'
$s = [IO.File]::ReadAllText($p)
$nl = if ($s.Contains([string][char]13 + [char]10)) { [string][char]13 + [char]10 } else { [string][char]10 }
$s = Rep $s '    [StructLayout(LayoutKind.Sequential)] struct RECT { public int L, T, R, B; }' ('    [StructLayout(LayoutKind.Sequential)] struct RECT { public int L, T, R, B; }' + $nl + '    [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, uint msg, IntPtr w, IntPtr l);' + $nl + '    static DateTime Started; static List<string> KeyPlan = new List<string>(); static int KeyNext = 0; static IntPtr ClientWnd = IntPtr.Zero;') 'imp'
$find = @'
    static void InjectKeys()
    {
        if (KeyNext >= KeyPlan.Count) return;
        string[] parts = KeyPlan[KeyNext].Split(':');
        double at = double.Parse(parts[0], System.Globalization.CultureInfo.InvariantCulture);
        if ((DateTime.Now - Started).TotalSeconds < at) return;
        if (ClientWnd == IntPtr.Zero)
        {
            uint me = (uint)Process.GetCurrentProcess().Id;
            EnumWindows(delegate(IntPtr h, IntPtr l)
            {
                uint pid; GetWindowThreadProcessId(h, out pid);
                if (pid != me) return true;
                StringBuilder sb = new StringBuilder(256); GetWindowText(h, sb, 256);
                if (sb.ToString() == "TV2Client") { ClientWnd = h; return false; }
                return true;
            }, IntPtr.Zero);
        }
        int vk = Convert.ToInt32(parts[1], 16);
        bool ok1 = ClientWnd != IntPtr.Zero && PostMessage(ClientWnd, 0x0100, (IntPtr)vk, (IntPtr)1);
        bool ok2 = ClientWnd != IntPtr.Zero && PostMessage(ClientWnd, 0x0101, (IntPtr)vk, (IntPtr)unchecked((int)0xC0000001));
        Log("KEYINJECT t+" + (DateTime.Now - Started).TotalSeconds.ToString("F1") + "s plan=" + KeyPlan[KeyNext] + " hwnd=0x" + ClientWnd.ToInt64().ToString("X") + " vk=0x" + vk.ToString("X") + " down=" + ok1 + " up=" + ok2);
        KeyNext++;
    }

'@
$find = $find.Replace([string][char]13 + [char]10, $nl)
$s = Rep $s '    static void LogModules()' ($find + '    static void LogModules()') 'injectfn'
$s = Rep $s '        DateTime end = DateTime.Now.AddSeconds(seconds);' ('        Started = DateTime.Now;' + $nl + '        string kp = Environment.GetEnvironmentVariable("MR_KEYS");' + $nl + '        if (!string.IsNullOrEmpty(kp)) KeyPlan.AddRange(kp.Split(new char[] { '','' }, StringSplitOptions.RemoveEmptyEntries));' + $nl + '        Log("key plan: " + (kp ?? "(none)"));' + $nl + '        DateTime end = DateTime.Now.AddSeconds(seconds);') 'plan'
$s = Rep $s '            DrainNative();' + $nl + '            tick++;' ('            DrainNative();' + $nl + '            InjectKeys();' + $nl + '            tick++;') 'call'
[IO.File]::WriteAllText($p, $s)
'mock/launcher patched'
