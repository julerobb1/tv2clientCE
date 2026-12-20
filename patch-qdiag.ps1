$ErrorActionPreference = 'Stop'
$d = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = "$d\src\MrDesktopLauncher.cs"
Copy-Item $p "$d\src\MrDesktopLauncher.pre-qdiag.cs"
$t = [IO.File]::ReadAllText($p)
$anchor = '            Type n9t = core2.GetType("n9");'
$diag = @'
            try
            {
                foreach (FieldInfo af in core2.GetType("af3").GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static | BindingFlags.DeclaredOnly))
                {
                    object av = null; try { av = af.GetValue(null); } catch { }
                    if (av is ac1dummy) { }
                    if (av != null && (av.GetType().Name == "n9" || av.GetType().Name == "ac1"))
                    {
                        string qd = " {af3." + af.Name + "=" + av.GetType().Name;
                        foreach (FieldInfo qf in av.GetType().GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance))
                        {
                            object qv = null; try { qv = qf.GetValue(av); } catch { }
                            qd += " " + qf.Name + "=" + (qv == null ? "null" : (qv is string ? (string)qv : qv is bool ? qv.ToString() : qv.GetType().Name));
                            if (qv is System.Collections.Queue) qd += "(n=" + ((System.Collections.Queue)qv).Count + ")";
                            if (qv is System.Collections.Hashtable) { qd += "["; foreach (object hk in ((System.Collections.Hashtable)qv).Keys) qd += hk + ","; qd += "]"; }
                        }
                        subs += qd + "}";
                    }
                }
                Type ac1T3 = core2.GetType("ac1");
                FieldInfo ml = ac1T3.GetField("m", BindingFlags.NonPublic | BindingFlags.Static);
                object lst = ml == null ? null : ml.GetValue(null);
                if (lst is System.Collections.IList) foreach (object q in (System.Collections.IList)lst) if (q != null && q.GetType().Name == "n9")
                {
                    string qd = " {n9queue";
                    foreach (FieldInfo qf in q.GetType().GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance))
                    {
                        object qv = null; try { qv = qf.GetValue(q); } catch { }
                        qd += " " + qf.Name + "=" + (qv == null ? "null" : (qv is string ? (string)qv : qv is bool ? qv.ToString() : qv.GetType().Name));
                        if (qv is System.Collections.Queue) qd += "(n=" + ((System.Collections.Queue)qv).Count + ")";
                        if (qv is System.Collections.Hashtable) { qd += "["; foreach (object hk in ((System.Collections.Hashtable)qv).Keys) qd += hk + ","; qd += "]"; }
                    }
                    subs += qd + "}";
                }
            }
            catch (Exception qe) { subs += " {qdiag err " + qe.Message + "}"; }

'@
$diag = $diag.Replace('if (av is ac1dummy) { }' + [char]13 + [char]10, '').Replace('if (av is ac1dummy) { }' + [char]10, '')
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
Push-Location $d
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
Pop-Location
