$ErrorActionPreference = 'Stop'
$p = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\src\MrDesktopLauncher.cs'
$t = [IO.File]::ReadAllText($p)
$anchor = '            Log("DIAG " + subs);'
$diag = @'
            foreach (FieldInfo fx in ac1T2.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static))
            {
                object fv = null; try { fv = fx.GetValue(null); } catch { }
                string desc = fx.Name + ":" + fx.FieldType.Name + "=" + (fv == null ? "null" : fv.ToString());
                if (fv is System.Collections.ICollection) desc += "(n=" + ((System.Collections.ICollection)fv).Count + ")";
                subs += " {" + desc + "}";
                if (fv is System.Collections.IList && !(fv is System.Collections.Hashtable))
                {
                    foreach (object q in (System.Collections.IList)fv)
                    {
                        if (q == null) continue;
                        string qd = " <" + q.GetType().Name;
                        foreach (FieldInfo qf in q.GetType().GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance))
                        {
                            object qv = null; try { qv = qf.GetValue(q); } catch { }
                            qd += " " + qf.Name + "=" + (qv == null ? "null" : (qv is string ? (string)qv : qv.GetType().Name));
                            if (qv is System.Collections.Queue) qd += "(n=" + ((System.Collections.Queue)qv).Count + ")";
                        }
                        subs += qd + ">";
                    }
                }
            }

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
