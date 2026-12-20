$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
$t = [IO.File]::ReadAllText($p)
$LF = [string][char]10
if (-not $t.Contains('using System.Windows.Forms;')) { $t = $t.Replace('using System.Threading;', 'using System.Threading;' + $LF + 'using System.Windows.Forms;' + $LF + 'using System.Drawing;') }
$anchor = '        Started = DateTime.Now;'
$ins = @'
        if (Environment.GetEnvironmentVariable("MR_INTERACTIVE") == "1" || tag == "interactive")
        {
            InteractiveMode = true;
        }
'@
$ins = $ins.Replace([string][char]13 + [char]10, $LF)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor1' }
$t = $t.Substring(0, $i) + $ins + $t.Substring($i)
$anchor2 = '        DateTime end = DateTime.Now.AddSeconds(seconds);'
$ins2 = @'
        if (InteractiveMode)
        {
            Thread vt = new Thread(delegate() { RunInteractive(t); });
            vt.SetApartmentState(ApartmentState.STA);
            vt.Start();
            vt.Join();
            Log("INTERACTIVE window closed");
            try { File.WriteAllText(Path.Combine(Root, "mock-stop.flag"), ""); } catch { }
            Environment.Exit(0);
        }
'@
$ins2 = $ins2.Replace([string][char]13 + [char]10, $LF)
$i = $t.IndexOf($anchor2); if ($i -lt 0) { throw 'anchor2' }
$t = $t.Substring(0, $i) + $ins2 + $t.Substring($i)
$code = [IO.File]::ReadAllText("$d\interactive-part.cs.txt")
$code = $code.Replace('    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);' + [string][char]13 + [char]10, '').Replace('    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);' + $LF, '')
$t = $t.TrimEnd()
if (-not $t.EndsWith('}')) { throw 'end' }
$t = $t.Substring(0, $t.Length - 1) + $code + $LF + '}' + $LF
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll /r:System.Drawing.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
