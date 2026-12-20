$ErrorActionPreference = 'Stop'
$p = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\src\MrDesktopLauncher.cs'
$t = [IO.File]::ReadAllText($p)
$anchor = '        Log("INPROCDISPATCH t+"'
$diag = @'
        try
        {
            Assembly core2 = CoreAsm();
            Type ac1T2 = core2.GetType("ac1");
            FieldInfo jf = ac1T2.GetField("j", BindingFlags.NonPublic | BindingFlags.Static);
            System.Collections.Hashtable ht = jf == null ? null : jf.GetValue(null) as System.Collections.Hashtable;
            string subs = "j field " + (jf == null ? "missing" : "ok");
            if (ht != null)
            {
                subs += " events=" + ht.Count + " keydown=";
                object d = ht.ContainsKey("keydown") ? ht["keydown"] : null;
                if (d is Delegate) { foreach (Delegate dd in ((Delegate)d).GetInvocationList()) subs += dd.Method.DeclaringType.FullName + "." + dd.Method.Name + ";"; }
                else subs += (d == null ? "none" : d.GetType().FullName);
            }
            Type ay0 = core2.GetType("ay0");
            if (ay0 != null) { foreach (FieldInfo fi in ay0.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static)) if (fi.Name == "m_t" || fi.Name == "m_f" || fi.Name == "ac") { object v = fi.GetValue(null); subs += " ay0." + fi.Name + "=" + (v == null ? "null" : v.ToString()); } }
            Log("DIAG " + subs);
        }
        catch (Exception dex) { Log("DIAG err " + dex.GetType().Name + " " + dex.Message); }

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
