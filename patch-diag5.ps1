$ErrorActionPreference = 'Stop'
$p = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\src\MrDesktopLauncher.cs'
$t = [IO.File]::ReadAllText($p)
$anchor = '            Type n9t = core2.GetType("n9");'
$diag = @'
            Type ay0t = core2.GetType("ay0");
            if (ay0t != null)
            {
                foreach (FieldInfo yf in ay0t.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static | BindingFlags.DeclaredOnly))
                {
                    if (yf.FieldType == typeof(bool) || yf.FieldType.Name.StartsWith("Action"))
                    {
                        object yv = null; try { yv = yf.GetValue(null); } catch { }
                        subs += " {ay0." + yf.Name + "=" + (yv == null ? "null" : yv.ToString()) + "}";
                    }
                }
            }
            try
            {
                Type au4t = core2.GetType("au4");
                object au4i = au4t.GetMethod("Instance", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static).Invoke(null, null);
                foreach (MethodInfo am in au4t.GetMethods(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance | BindingFlags.DeclaredOnly))
                    if (am.Name == "ak" && am.GetParameters().Length == 0) subs += " {au4.ak=" + am.Invoke(au4i, null) + "}";
                Type bett = core2.GetType("bet");
                foreach (MethodInfo bm in bett.GetMethods(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static | BindingFlags.DeclaredOnly))
                    if (bm.Name == "o" && bm.GetParameters().Length == 0) subs += " {bet.o=" + bm.Invoke(null, null) + "}";
                Type fwt = core2.GetType("fw");
                foreach (MethodInfo fm in fwt.GetMethods(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static | BindingFlags.DeclaredOnly))
                    if (fm.Name == "k" && fm.GetParameters().Length == 0 && fm.ReturnType.Name == "Layer")
                    {
                        object lay = fm.Invoke(null, null);
                        subs += " {layer=" + (lay == null ? "null" : lay.ToString()) + "}";
                        if (lay != null)
                        {
                            Type lt = lay.GetType();
                            foreach (PropertyInfo lp in lt.GetProperties(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance))
                            {
                                if (lp.Name == "CanFocus" || lp.Name == "Content")
                                {
                                    object lv = null; try { lv = lp.GetValue(lay, null); } catch (Exception e2) { lv = "err " + e2.Message; }
                                    subs += " {layer." + lp.Name + "=" + (lv == null ? "null" : lv.GetType().Name) + "}";
                                    if (lp.Name == "Content" && lv != null)
                                        foreach (PropertyInfo cp in lv.GetType().GetProperties(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance))
                                            if (cp.Name == "Interruptible" || cp.Name == "SuppressNavigationButtons")
                                            { object cv = null; try { cv = cp.GetValue(lv, null); } catch { } subs += " {content." + cp.Name + "=" + cv + "}"; }
                                }
                            }
                        }
                    }
            }
            catch (Exception ex2) { subs += " {gate err " + ex2.Message + "}"; }

'@
$diag = $diag.Replace([string][char]13 + [char]10, [string][char]10)
$i = $t.IndexOf($anchor); if ($i -lt 0) { throw 'anchor' }
$t = $t.Substring(0, $i) + $diag + $t.Substring($i)
[IO.File]::WriteAllText($p, $t)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll $p
'exit ' + $LASTEXITCODE
