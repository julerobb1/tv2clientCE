$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
Copy-Item $p "$d\src\MrDesktopLauncher.pre-kevt.cs"
Copy-Item "$d\MrDesktopLauncher.exe" "$d\MrDesktopLauncher.pre-kevt.exe"
$t = [IO.File]::ReadAllText($p)
$old1 = 'Type qtT = core.GetType("qt"); Type ac1T = core.GetType("ac1");'
$new1 = 'Type qtT = core.GetType("k") ?? core.GetType("qt"); Type ac1T = core.GetType("ac1"); Type kT = core.GetType("k"); MethodInfo kaf = kT == null ? null : kT.GetMethod("af", BindingFlags.Public | BindingFlags.Static, null, new Type[] { typeof(string), typeof(string) }, null);'
$old2 = 'object ev = ctor.Invoke(new object[] { "keydown", new string[] { "key", key, "__source__", "remote" } });'
$new2 = @'
object ev;
                if (key.StartsWith("nav"))
                {
                    Type a87 = core.GetType("a87");
                    string mn = key == "navguide" ? "b0" : "bu";
                    MethodInfo nav = null;
                    foreach (MethodInfo nm in a87.GetMethods(BindingFlags.Public | BindingFlags.Static)) if (nm.Name == mn && nm.GetParameters().Length == 2) nav = nm;
                    object rr = nav.Invoke(null, new object[] { null, key == "navmenu" ? "remote" : null });
                    Log("DIRECTNAV " + mn + " -> " + (rr == null ? "null" : rr.GetType().Name));
                    return;
                }
                if (kaf != null) ev = kaf.Invoke(null, new object[] { key, "remote" });
                else ev = ctor.Invoke(new object[] { "keydown", new string[] { "key", key, "__source__", "remote" } });
                Log("EVTTYPE " + ev.GetType().FullName);
'@
$new2 = $new2.Replace([string][char]13 + [char]10, [string][char]10)
if (-not $t.Contains($old1)) { throw 'old1' }
if (-not $t.Contains($old2)) { throw 'old2' }
$t = $t.Replace($old1, $new1).Replace($old2, $new2)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
