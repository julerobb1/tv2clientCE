$ErrorActionPreference = 'Stop'
$root = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = Join-Path $root 'src\MrDesktopLauncher.cs'
$s = [IO.File]::ReadAllText($p)
$nl = [string][char]10
# replace TCP event block with in-process dispatch
$start = $s.IndexOf('            string res = "ok";')
$end = $s.IndexOf('            KeyNext++;', $start)
if ($start -lt 0 -or $end -lt 0) { throw 'block not found' }
$new = '            DispatchRemoteKey(parts[1]);' + $nl
$s = $s.Substring(0, $start) + $new + $s.Substring($end)
$fn = @'
    static Assembly CoreAsm()
    {
        foreach (Assembly a in AppDomain.CurrentDomain.GetAssemblies())
            if (string.Equals(a.GetName().Name, "TV2ClientCoreCE", StringComparison.OrdinalIgnoreCase)) return a;
        return null;
    }
    static IntPtr FindClientWnd()
    {
        IntPtr found = IntPtr.Zero;
        uint me = (uint)Process.GetCurrentProcess().Id;
        EnumWindows(delegate(IntPtr h, IntPtr l)
        {
            uint pid; GetWindowThreadProcessId(h, out pid);
            if (pid != me) return true;
            StringBuilder sb = new StringBuilder(256); GetWindowText(h, sb, 256);
            if (sb.ToString() == "TV2Client") { found = h; return false; }
            return true;
        }, IntPtr.Zero);
        return found;
    }
    static string WakeState()
    {
        try
        {
            Assembly core = CoreAsm(); if (core == null) return "core not loaded";
            Type d5 = core.GetType("d5"); if (d5 == null) return "d5 not found";
            FieldInfo f = d5.GetField("i", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static);
            if (f == null) return "d5.i not found";
            return "d5.i=" + f.GetValue(null);
        }
        catch (Exception ex) { return "wake read err " + ex.Message; }
    }
    static void DispatchRemoteKey(string key)
    {
        string res;
        try
        {
            Assembly core = CoreAsm();
            if (core == null) throw new Exception("TV2ClientCoreCE not loaded");
            Type qtT = core.GetType("qt"); Type ac1T = core.GetType("ac1");
            ConstructorInfo ctor = qtT.GetConstructor(new Type[] { typeof(string), typeof(string[]) });
            MethodInfo k = ac1T.GetMethod("k", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static, null, new Type[] { qtT }, null);
            if (ctor == null || k == null) throw new Exception("qt ctor or ac1.k not found");
            MethodInvoker call = delegate()
            {
                object ev = ctor.Invoke(new object[] { "keydown", new string[] { "key", key, "__source__", "remote" } });
                k.Invoke(null, new object[] { ev });
            };
            IntPtr h = FindClientWnd();
            if (h != IntPtr.Zero)
            {
                System.Windows.Forms.Control c = System.Windows.Forms.Control.FromHandle(h);
                if (c != null && c.InvokeRequired) c.Invoke(call); else call();
                res = "ok (UI thread via TV2Client window)";
            }
            else { call(); res = "ok (direct, no window)"; }
        }
        catch (Exception ex)
        {
            Exception e2 = ex is TargetInvocationException && ex.InnerException != null ? ex.InnerException : ex;
            res = "ERR " + e2.GetType().Name + " " + e2.Message;
        }
        Log("INPROCDISPATCH t+" + (DateTime.Now - Started).TotalSeconds.ToString("F1") + "s keydown key=" + key + " " + res + " " + WakeState());
    }

'@
$fn = $fn.Replace([string][char]13 + [char]10, $nl)
$a2 = '    static void LogModules()'
$i2 = $s.IndexOf($a2); if ($i2 -lt 0) { throw 'logmodules missing' }
$s = $s.Substring(0, $i2) + $fn + $s.Substring($i2)
[IO.File]::WriteAllText($p, $s)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll src\MrDesktopLauncher.cs
'exit ' + $LASTEXITCODE
