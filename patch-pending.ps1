$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
$t = [IO.File]::ReadAllText($p)
$anchor = '            Type n9t = core2.GetType("n9");'
$diag = @'
            try
            {
                FieldInfo ml2 = core2.GetType("ac1").GetField("m", BindingFlags.NonPublic | BindingFlags.Static);
                object lst2 = ml2.GetValue(null);
                foreach (object q in (System.Collections.IList)lst2)
                {
                    if (q == null) continue;
                    string qname = null; System.Collections.Queue qq = null;
                    foreach (FieldInfo qf in AllFields(q.GetType())) { object qv = qf.GetValue(q); if (qv is string && qname == null) qname = (string)qv; if (qv is System.Collections.Queue) qq = (System.Collections.Queue)qv; }
                    if (qq != null && qq.Count > 0)
                    {
                        string items = " PENDING[" + qname + "]";
                        foreach (object ev in qq.ToArray()) { try { items += " " + (string)ev.GetType().GetMethod("u", BindingFlags.Public | BindingFlags.Instance).Invoke(ev, null) + ":" + ev.GetType().Name; } catch { items += " ?"; } }
                        subs += items;
                    }
                }
                foreach (System.Threading.Thread th2 in ListThreads()) { }
                subs += " threads:";
                foreach (System.Diagnostics.ProcessThread pt in System.Diagnostics.Process.GetCurrentProcess().Threads) subs += " " + pt.Id + "/" + pt.ThreadState + (pt.ThreadState == System.Diagnostics.ThreadState.Wait ? "/" + pt.WaitReason : "");
            }
            catch (Exception pe) { subs += " {pending err " + pe.Message + "}"; }

'@
$diag = $diag.Replace('foreach (System.Threading.Thread th2 in ListThreads()) { }' + [char]13 + [char]10, '').Replace('foreach (System.Threading.Thread th2 in ListThreads()) { }' + [char]10, '')
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
