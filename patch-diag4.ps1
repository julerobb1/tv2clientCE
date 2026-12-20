$ErrorActionPreference = 'Stop'
$p = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\src\MrDesktopLauncher.cs'
$t = [IO.File]::ReadAllText($p)
$anchor = '            Log("DIAG " + subs);'
$diag = @'
            Type n9t = core2.GetType("n9");
            if (n9t != null)
            {
                foreach (FieldInfo nf in n9t.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static))
                {
                    object nv = null; try { nv = nf.GetValue(null); } catch { }
                    subs += " {n9." + nf.Name + ":" + nf.FieldType.Name + "=" + (nv == null ? "null" : nv.ToString()) + (nv is DateTime ? " ticks=" + ((DateTime)nv).Ticks + " max=" + DateTime.MaxValue.Ticks : "") + "}";
                }
            }

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
