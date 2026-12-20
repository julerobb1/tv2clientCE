cd 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
Copy-Item src\MrDesktopLauncher.cs src\MrDesktopLauncher.pre-livefeeds.cs
Copy-Item MrDesktopLauncher.exe MrDesktopLauncher.pre-livefeeds.exe
$code = @'
    // ---- live TV playback (Samsung TV Plus HLS via ffplay, synced to remote keys) ----
    static string[] LvName = new string[0], LvUrl = new string[0], LvProgs = new string[0]; static int[] LvNum = new int[0];
    static int LvCur = 0, LvHi = 0; static bool LvGuide = false; static string LvDigits = ""; static DateTime LvDigitAt = DateTime.MinValue;
    static Process LvProc = null; static string LvFfplay = null;
    static void LvLoad()
    {
        try
        {
            string lp = Path.Combine(Root, "feeds\\lineup.txt");
            if (!File.Exists(lp)) { Log("LIVE no feeds\\lineup.txt"); return; }
            var n = new List<string>(); var u = new List<string>(); var p = new List<string>(); var nums = new List<int>();
            foreach (string line in File.ReadAllLines(lp, Encoding.UTF8))
            {
                string[] f = line.Split('|');
                if (f.Length < 5 || f[0] == "pos") continue;
                int num; if (!int.TryParse(f[1], out num)) num = n.Count + 1;
                n.Add(f[2]); nums.Add(num); u.Add(f[4]); p.Add(f.Length > 5 ? f[5] : "");
            }
            LvName = n.ToArray(); LvUrl = u.ToArray(); LvProgs = p.ToArray(); LvNum = nums.ToArray();
            string[] cands = { @"C:\Users\juler\Desktop\kmttg_v2.9.5-l\ffmpeg\ffplay.exe", @"C:\Users\juler\Documents\GitHub\FeedFetcher\bin\ffplay.exe" };
            foreach (string c in cands) if (File.Exists(c)) { LvFfplay = c; break; }
            Log("LIVE lineup channels=" + LvName.Length + " ffplay=" + (LvFfplay ?? "none"));
        }
        catch (Exception ex) { Log("LIVE load failed: " + ex.Message); }
    }
    static string LvNowNext(int i)
    {
        try
        {
            DateTime now = DateTime.UtcNow; string cur = null, next = null;
            foreach (string s in LvProgs[i].Split(';'))
            {
                string[] f = s.Split('~'); if (f.Length < 3) continue;
                DateTime st = DateTime.ParseExact(f[0].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
                DateTime en = DateTime.ParseExact(f[1].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
                if (st <= now && now < en) cur = f[2];
                else if (st > now && next == null) next = f[2];
            }
            return (cur ?? "No info") + (next != null ? "  |  Next: " + next : "");
        }
        catch { return ""; }
    }
    static void LvStop()
    {
        try { if (LvProc != null && !LvProc.HasExited) { LvProc.CloseMainWindow(); if (!LvProc.WaitForExit(1500)) LvProc.Kill(); } } catch { }
        LvProc = null;
    }
    static void LvTune(int i, string why)
    {
        if (LvName.Length == 0 || LvFfplay == null) return;
        if (i < 0) i = LvName.Length - 1; if (i >= LvName.Length) i = 0;
        LvCur = i; LvHi = i;
        LvStop();
        try
        {
            int x = 40, y = 40;
            if (ViewForm != null) { x = ViewForm.Right + 8; y = ViewForm.Top; if (x + 660 > Screen.PrimaryScreen.WorkingArea.Right) x = Math.Max(0, ViewForm.Left - 668); }
            string title = "Live TV - " + LvNum[i] + " " + LvName[i];
            var psi = new ProcessStartInfo(LvFfplay, "-hide_banner -loglevel error -window_title \"" + title + "\" -left " + x + " -top " + y + " -x 640 -y 360 -fflags nobuffer -i \"" + LvUrl[i] + "\"");
            psi.UseShellExecute = false; psi.CreateNoWindow = true;
            LvProc = Process.Start(psi);
            Log("LIVE tune (" + why + ") ch " + LvNum[i] + " " + LvName[i] + " now: " + LvNowNext(i));
            if (StatusLabel != null) StatusLabel.Text = "Ch " + LvNum[i] + "  " + LvName[i] + "   " + LvNowNext(i);
        }
        catch (Exception ex) { Log("LIVE ffplay failed: " + ex.Message); }
    }
    static int LvFindNum(int num) { for (int i = 0; i < LvNum.Length; i++) if (LvNum[i] == num) return i; return -1; }
    static void LvKey(string key)
    {
        if (LvName.Length == 0) return;
        if (LvDigits.Length > 0 && (DateTime.Now - LvDigitAt).TotalSeconds > 4) LvDigits = "";
        int d;
        if (key.Length == 1 && int.TryParse(key, out d)) { LvDigits += key; LvDigitAt = DateTime.Now; if (StatusLabel != null) StatusLabel.Text = "Channel entry: " + LvDigits; if (LvDigits.Length >= 4) LvCommitDigits(); return; }
        if (key == "enter" && LvDigits.Length > 0) { LvCommitDigits(); return; }
        if (key == "channelup") { LvGuide = false; LvTune(LvCur + 1, "channelup"); return; }
        if (key == "channeldown") { LvGuide = false; LvTune(LvCur - 1, "channeldown"); return; }
        if (key == "guide") { LvGuide = true; LvHi = LvCur; return; }
        if (key == "menu" || key == "UI.WatchTV" || key == "back") { LvGuide = false; return; }
        if (LvGuide && key == "up") { LvHi = (LvHi - 1 + LvName.Length) % LvName.Length; return; }
        if (LvGuide && key == "down") { LvHi = (LvHi + 1) % LvName.Length; return; }
        if (LvGuide && key == "enter") { LvGuide = false; LvTune(LvHi, "guide enter"); return; }
    }
    static void LvCommitDigits()
    {
        int num; int.TryParse(LvDigits, out num); LvDigits = "";
        int i = LvFindNum(num);
        if (i < 0 && num >= 1 && num <= LvName.Length) i = num - 1;
        if (i >= 0) { LvGuide = false; LvTune(i, "digits " + num); } else Log("LIVE unknown channel " + num);
    }
'@
$p = (Resolve-Path src\MrDesktopLauncher.cs).Path
$t = [IO.File]::ReadAllText($p)
$anchor = 'static void SendRemote(string key)'
if (-not $t.Contains('static void LvTune')) { $t = $t.Replace($anchor, $code + [Environment]::NewLine + '    ' + $anchor) }
$t = $t.Replace('if (key == "UI.WatchTV") DispatchEventName("UI.WatchTV"); else DispatchRemoteKey(key);', 'if (key == "UI.WatchTV") DispatchEventName("UI.WatchTV"); else DispatchRemoteKey(key); try { LvKey(key); } catch (Exception lex) { Log("LIVE key error " + lex.Message); }')
$t = $t.Replace('ViewForm.Shown += delegate(object s, EventArgs e) { ViewPanel.Focus(); Log("INTERACTIVE window shown"); };', 'ViewForm.Shown += delegate(object s, EventArgs e) { ViewPanel.Focus(); Log("INTERACTIVE window shown"); LvLoad(); LvTune(0, "startup"); };')
$t = $t.Replace('ViewForm.FormClosed += delegate(object s, FormClosedEventArgs e) { Log("INTERACTIVE form closed"); };', 'ViewForm.FormClosed += delegate(object s, FormClosedEventArgs e) { LvStop(); Log("INTERACTIVE form closed"); };')
[IO.File]::WriteAllText($p, $t)
Select-String -Path $p -Pattern 'LvKey\(key\)|LvLoad\(\); LvTune|LvStop\(\); Log|static void LvTune' | % { $_.LineNumber }
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /r:System.Windows.Forms.dll /r:System.Drawing.dll /out:MrDesktopLauncher.new.exe src\MrDesktopLauncher.cs 2>&1
if ($LASTEXITCODE -eq 0) { Copy-Item MrDesktopLauncher.new.exe MrDesktopLauncher.exe -Force; 'launcher built' }
