$ErrorActionPreference = 'Stop'
$p = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\src\MrDesktopLauncher.cs'
$t = [IO.File]::ReadAllText($p)
$anchor = '            Log("DIAG " + subs);'
$diag = @'
            FieldInfo mf = ac1T2.GetField("m_m", BindingFlags.NonPublic | BindingFlags.Static);
            System.Collections.IList ql = mf == null ? null : mf.GetValue(null) as System.Collections.IList;
            if (ql != null)
            {
                subs += " queues=" + ql.Count;
                foreach (object q in ql)
                {
                    Type qt2 = q.GetType();
                    FieldInfo ef = qt2.GetField("m_e", BindingFlags.NonPublic | BindingFlags.Instance);
                    FieldInfo df = qt2.GetField("m_d", BindingFlags.NonPublic | BindingFlags.Instance);
                    FieldInfo cf = qt2.GetField("m_c", BindingFlags.NonPublic | BindingFlags.Instance);
                    object qn = ef == null ? "?" : ef.GetValue(q);
                    object dq = df == null ? null : df.GetValue(q);
                    int cnt = dq is System.Collections.Queue ? ((System.Collections.Queue)dq).Count : -1;
                    string srcs = "";
                    System.Collections.Hashtable ch = cf == null ? null : cf.GetValue(q) as System.Collections.Hashtable;
                    if (ch != null) foreach (object kk in ch.Keys) srcs += kk + ",";
                    subs += " [" + qn + " pending=" + cnt + " srcs=" + srcs + "]";
                }
            }
            FieldInfo kf = ac1T2.GetField("m_k", BindingFlags.NonPublic | BindingFlags.Static);
            object th = kf == null ? null : kf.GetValue(null);
            subs += " queueThread=" + (th == null ? "null" : th.GetType().Name);
            FieldInfo of = ac1T2.GetField("m_o", BindingFlags.NonPublic | BindingFlags.Static);
            if (of != null) subs += " m_o=" + of.GetValue(null);

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
