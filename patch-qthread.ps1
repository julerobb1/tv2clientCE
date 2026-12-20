$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
$t = [IO.File]::ReadAllText($p)
$anchor = '            Type n9t = core2.GetType("n9");'
$diag = @'
            try
            {
                object holder = core2.GetType("ac1").GetField("k", BindingFlags.NonPublic | BindingFlags.Static).GetValue(null);
                string td = " QTHREAD";
                if (holder != null) foreach (FieldInfo hf in AllFields(holder.GetType()))
                {
                    object hv = hf.GetValue(holder);
                    td += " " + hf.Name + "=" + (hv == null ? "null" : hv.GetType().Name);
                    if (hv != null && hv.GetType().Name == "aqw") foreach (FieldInfo wf in AllFields(hv.GetType()))
                    {
                        object wv = wf.GetValue(hv);
                        td += " [aqw." + wf.Name + "=" + (wv == null ? "null" : wv is string ? (string)wv : wv.GetType().Name) + "]";
                        if (wv is System.Threading.Thread) { System.Threading.Thread tt = (System.Threading.Thread)wv; td += "{name=" + tt.Name + " id=" + tt.ManagedThreadId + " state=" + tt.ThreadState + " alive=" + tt.IsAlive + "}"; }
                    }
                }
                subs += td;
            }
            catch (Exception te) { subs += " {qthread err " + te.Message + "}"; }

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
