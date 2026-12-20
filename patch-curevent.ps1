$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
$t = [IO.File]::ReadAllText($p)
$old = 'string td = " QTHREAD";'
$add = @'
string td = " QTHREAD";
                if (holder != null)
                {
                    object cur = holder.GetType().GetField("b", BindingFlags.NonPublic | BindingFlags.Instance).GetValue(holder);
                    if (cur != null)
                    {
                        td += " CUREVENT=" + cur.GetType().Name;
                        foreach (FieldInfo cf in AllFields(cur.GetType()))
                        {
                            object cv = null; try { cv = cf.GetValue(cur); } catch { }
                            if (cv is Delegate) { Delegate dl = (Delegate)cv; td += " delegate=" + dl.Method.DeclaringType.FullName + "." + dl.Method.Name + " target=" + (dl.Target == null ? "null" : dl.Target.GetType().FullName); }
                            if (cv is System.Collections.Hashtable) foreach (object kk2 in ((System.Collections.Hashtable)cv).Keys) { object vv2 = ((System.Collections.Hashtable)cv)[kk2]; td += " " + kk2 + "=" + (vv2 == null ? "null" : vv2 is Delegate ? "delegate " + ((Delegate)vv2).Method.DeclaringType.FullName + "." + ((Delegate)vv2).Method.Name : vv2.ToString()); }
                        }
                    }
                }
'@
$add = $add.Replace([string][char]13 + [char]10, [string][char]10).TrimEnd([char]10)
if (-not $t.Contains($old)) { throw 'nf' }
$t = $t.Replace($old, $add)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
