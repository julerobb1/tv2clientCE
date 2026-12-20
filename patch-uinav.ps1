$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
Copy-Item $p "$d\src\MrDesktopLauncher.pre-uinav.cs"
Copy-Item "$d\MrDesktopLauncher.exe" "$d\MrDesktopLauncher.pre-uinav.exe"
$t = [IO.File]::ReadAllText($p)
$old = 'object rr = nav.Invoke(null, new object[] { null, key == "navmenu" ? "remote" : null });'
$new = @'
MethodInfo navc = nav; object[] navargs = new object[] { null, key == "navmenu" ? "remote" : null };
                    Action job = delegate() { try { object rr2 = navc.Invoke(null, navargs); Log("DIRECTNAV-UI " + navc.Name + " -> " + (rr2 == null ? "null" : rr2.GetType().Name)); } catch (Exception ne) { Exception ni = ne.InnerException ?? ne; Log("DIRECTNAV-UI ERR " + ni.GetType().Name + " " + ni.Message); } };
                    Type af3t = core.GetType("af3");
                    MethodInfo zm = af3t.GetMethod("z", BindingFlags.Public | BindingFlags.Static, null, new Type[] { typeof(Action), typeof(string) }, null);
                    zm.Invoke(null, new object[] { job, "mrnav" });
                    object rr = "queued on UIFramework";
'@
$new = $new.Replace([string][char]13 + [char]10, [string][char]10)
if (-not $t.Contains($old)) { throw 'old' }
$t = $t.Replace($old, $new)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
