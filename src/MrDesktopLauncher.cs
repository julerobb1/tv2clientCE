using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Runtime.ExceptionServices;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows.Forms;
using System.Drawing;

internal static class MrDesktopLauncher
{
    static string Root, Bin, LogPath, NativeLog;
    static readonly object L = new object();
    static readonly Dictionary<string, int> Seen = new Dictionary<string, int>();
    static Dictionary<string, long> NativePos = new Dictionary<string, long>();

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    static extern bool SetDllDirectory(string lpPathName);
    delegate bool EnumProc(IntPtr h, IntPtr l);
    [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc cb, IntPtr l);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder sb, int n);
    [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
    [StructLayout(LayoutKind.Sequential)] struct RECT { public int L, T, R, B; }
    [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, uint msg, IntPtr w, IntPtr l);
    static DateTime Started; static List<string> KeyPlan = new List<string>(); static int KeyNext = 0; static IntPtr ClientWnd = IntPtr.Zero;

    static void Log(string m)
    {
        string line = DateTime.Now.ToString("HH:mm:ss.fff") + "  " + m;
        lock (L)
        {
            try { Console.WriteLine(line); } catch { }
            try { File.AppendAllText(LogPath, line + Environment.NewLine); } catch { }
        }
    }

    static void LogEx(string p, Exception ex)
    {
        int d = 0;
        for (Exception e = ex; e != null; e = e.InnerException, d++)
        {
            Log(p + " [" + d + "] " + e.GetType().FullName + ": " + e.Message);
            if (e.StackTrace != null)
                foreach (string s in e.StackTrace.Split(new char[] { '\r', '\n' }, StringSplitOptions.RemoveEmptyEntries))
                    Log(p + " [" + d + "]    " + s.Trim());
            ReflectionTypeLoadException rt = e as ReflectionTypeLoadException;
            if (rt != null && rt.LoaderExceptions != null)
                foreach (Exception le in rt.LoaderExceptions)
                    if (le != null) Log(p + " [" + d + "]    LoaderEx: " + le.GetType().Name + ": " + le.Message);
        }
    }

    static bool IsFx(string n)
    {
        string[] fx = { "mscorlib", "System", "System.Core", "System.Xml", "System.Data", "System.Drawing", "System.Windows.Forms", "System.Web.Services", "System.SR", "System.Net", "System.Configuration", "Accessibility" };
        foreach (string f in fx) if (string.Equals(f, n, StringComparison.OrdinalIgnoreCase)) return true;
        return false;
    }

    static Assembly OnResolve(object sender, ResolveEventArgs args)
    {
        AssemblyName an;
        try { an = new AssemblyName(args.Name); } catch { return null; }
        foreach (Assembly a in AppDomain.CurrentDomain.GetAssemblies())
            if (string.Equals(a.GetName().Name, an.Name, StringComparison.OrdinalIgnoreCase)) return a;
        if (IsFx(an.Name))
        {
            try { Assembly fx = Assembly.Load(an.Name); Log("RESOLVE desktop FX " + fx.FullName); return fx; }
            catch (Exception ex) { Log("RESOLVE desktop FX failed " + an.Name + ": " + ex.GetType().Name); return null; }
        }
        string cand = Path.Combine(Bin, an.Name + ".dll");
        if (!File.Exists(cand)) cand = Path.Combine(Bin, an.Name + ".exe");
        if (File.Exists(cand))
        {
            try { Assembly a = Assembly.LoadFrom(cand); Log("RESOLVE LoadFrom OK " + a.FullName); return a; }
            catch (Exception ex) { LogEx("RESOLVE LoadFrom FAIL " + cand, ex); }
        }
        else Log("RESOLVE MISS " + args.Name);
        return null;
    }

    static void OnLoad(object sender, AssemblyLoadEventArgs e)
    {
        try { Log("LOADED " + e.LoadedAssembly.FullName + " loc=" + e.LoadedAssembly.Location); } catch { }
    }

    static void OnFirstChance(object sender, FirstChanceExceptionEventArgs e)
    {
        Exception ex = e.Exception;
        if (ex == null) return;
        string key = ex.GetType().FullName + ": " + ex.Message;
        int c;
        lock (L) { Seen.TryGetValue(key, out c); Seen[key] = c + 1; }
        if (c >= 3) return;
        string st = "";
        try
        {
            StackTrace t = new StackTrace(ex, false);
            int n = Math.Min(8, t.FrameCount);
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < n; i++)
            {
                MethodBase mb = t.GetFrame(i).GetMethod();
                if (mb == null) continue;
                sb.Append(i == 0 ? " @ " : " <- ");
                sb.Append(mb.DeclaringType != null ? mb.DeclaringType.FullName + "." : "");
                sb.Append(mb.Name);
            }
            st = sb.ToString();
        }
        catch { }
        Log("FIRSTCHANCE " + key + (c > 0 ? " (repeat " + (c + 1) + ")" : "") + st);
    }

    static void DrainNative()
    {
        try
        {
            foreach (string f in Directory.GetFiles(Root, "*-calls.log"))
            {
                long pos; NativePos.TryGetValue(f, out pos);
                using (FileStream fs = new FileStream(f, FileMode.Open, FileAccess.Read, FileShare.ReadWrite))
                {
                    if (fs.Length <= pos) continue;
                    fs.Position = pos;
                    using (StreamReader sr = new StreamReader(fs))
                    {
                        string s;
                        while ((s = sr.ReadLine()) != null) Log("NATIVE " + s);
                    }
                    NativePos[f] = fs.Length;
                }
            }
        }
        catch { }
    }

    static void LogWindows(string when)
    {
        uint me = (uint)Process.GetCurrentProcess().Id;
        int count = 0;
        EnumWindows(delegate(IntPtr h, IntPtr l)
        {
            uint pid; GetWindowThreadProcessId(h, out pid);
            if (pid != me) return true;
            StringBuilder sb = new StringBuilder(256); GetWindowText(h, sb, 256);
            RECT r; GetWindowRect(h, out r);
            count++;
            Log("WINDOW(" + when + ") 0x" + h.ToInt64().ToString("X") + " visible=" + IsWindowVisible(h) + " title=\"" + sb + "\" rect=" + r.L + "," + r.T + "," + r.R + "," + r.B);
            return true;
        }, IntPtr.Zero);
        Log("WINDOW(" + when + ") count=" + count);
    }

    static void InjectKeys()
    {
        if (KeyNext >= KeyPlan.Count) return;
        string[] parts = KeyPlan[KeyNext].Split(':');
        double at = double.Parse(parts[0], System.Globalization.CultureInfo.InvariantCulture);
        if ((DateTime.Now - Started).TotalSeconds < at) return;
        if (ClientWnd == IntPtr.Zero)
        {
            uint me = (uint)Process.GetCurrentProcess().Id;
            EnumWindows(delegate(IntPtr h, IntPtr l)
            {
                uint pid; GetWindowThreadProcessId(h, out pid);
                if (pid != me) return true;
                StringBuilder sb = new StringBuilder(256); GetWindowText(h, sb, 256);
                if (sb.ToString() == "TV2Client") { ClientWnd = h; return false; }
                return true;
            }, IntPtr.Zero);
        }
        int vk = 0;
        if (!int.TryParse(parts[1], System.Globalization.NumberStyles.HexNumber, System.Globalization.CultureInfo.InvariantCulture, out vk))
        {
            if (parts[1] == "record") { try { RecToggle(); } catch (Exception rex) { Log("REC error " + rex.Message); } } else DispatchRemoteKey(parts[1]);
            KeyNext++;
            return;
        }

        bool ok1 = ClientWnd != IntPtr.Zero && PostMessage(ClientWnd, 0x0100, (IntPtr)vk, (IntPtr)1);
        bool ok2 = ClientWnd != IntPtr.Zero && PostMessage(ClientWnd, 0x0101, (IntPtr)vk, (IntPtr)unchecked((int)0xC0000001));
        Log("KEYINJECT t+" + (DateTime.Now - Started).TotalSeconds.ToString("F1") + "s plan=" + KeyPlan[KeyNext] + " hwnd=0x" + ClientWnd.ToInt64().ToString("X") + " vk=0x" + vk.ToString("X") + " down=" + ok1 + " up=" + ok2);
        KeyNext++;
    }
    static List<FieldInfo> AllFields(Type t) { List<FieldInfo> r = new List<FieldInfo>(); for (Type c = t; c != null && c != typeof(object); c = c.BaseType) r.AddRange(c.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance | BindingFlags.DeclaredOnly)); return r; }
    static Assembly CoreAsm()
    {
        foreach (Assembly a in AppDomain.CurrentDomain.GetAssemblies())
            if (string.Equals(a.GetName().Name, "TV2ClientCoreCE", StringComparison.OrdinalIgnoreCase)) return a;
        return null;
    }
    static IntPtr FindClientWnd()
    {
        IntPtr found = IntPtr.Zero;
        uint me = (uint)Process.GetCurrentProcess().Id;
        EnumWindows(delegate(IntPtr h, IntPtr l)
        {
            uint pid; GetWindowThreadProcessId(h, out pid);
            if (pid != me) return true;
            StringBuilder sb = new StringBuilder(256); GetWindowText(h, sb, 256);
            if (sb.ToString() == "TV2Client") { found = h; return false; }
            return true;
        }, IntPtr.Zero);
        return found;
    }
    static string WakeState()
    {
        try
        {
            Assembly core = CoreAsm(); if (core == null) return "core not loaded";
            Type d5 = core.GetType("d5"); if (d5 == null) return "d5 not found";
            FieldInfo f = d5.GetField("i", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static);
            if (f == null) return "d5.i not found";
            return "d5.i=" + f.GetValue(null);
        }
        catch (Exception ex) { return "wake read err " + ex.Message; }
    }
    static void DispatchRemoteKey(string key)
    {
        string res;
        try
        {
            Assembly core = CoreAsm();
            if (core == null) throw new Exception("TV2ClientCoreCE not loaded");
            Type qtT = core.GetType("qt"); Type ac1T = core.GetType("ac1"); Type kT = core.GetType("k"); MethodInfo kaf = kT == null ? null : kT.GetMethod("af", BindingFlags.Public | BindingFlags.Static, null, new Type[] { typeof(string), typeof(string) }, null);
            ConstructorInfo ctor = qtT.GetConstructor(new Type[] { typeof(string), typeof(string[]) });
            MethodInfo k = ac1T.GetMethod("k", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static, null, new Type[] { qtT }, null);
            if (ctor == null || k == null) throw new Exception("qt ctor or ac1.k not found");
            Action call = delegate()
            {
                object ev;
                if (key.StartsWith("nav"))
                {
                    Type a87 = core.GetType("a87");
                    string mn = key == "navguide" ? "b0" : "bu";
                    MethodInfo nav = null;
                    foreach (MethodInfo nm in a87.GetMethods(BindingFlags.Public | BindingFlags.Static)) if (nm.Name == mn && nm.GetParameters().Length == 2) nav = nm;
                    MethodInfo navc = nav; object[] navargs = new object[] { null, key == "navmenu" ? "remote" : null };
                    Action job = delegate() { try { object rr2 = navc.Invoke(null, navargs); Log("DIRECTNAV-UI " + navc.Name + " -> " + (rr2 == null ? "null" : rr2.GetType().Name)); } catch (Exception ne) { Exception ni = ne.InnerException ?? ne; Log("DIRECTNAV-UI ERR " + ni.GetType().Name + " " + ni.Message); } };
                    Type af3t = core.GetType("af3");
                    MethodInfo zm = af3t.GetMethod("z", BindingFlags.Public | BindingFlags.Static, null, new Type[] { typeof(Action), typeof(string) }, null);
                    zm.Invoke(null, new object[] { job, "mrnav" });
                    object rr = "queued on UIFramework";
                    Log("DIRECTNAV " + mn + " -> " + (rr == null ? "null" : rr.GetType().Name));
                    return;
                }
                int dg;
                MethodInfo kae = kT == null ? null : kT.GetMethod("ae", BindingFlags.Public | BindingFlags.Static, null, new Type[] { typeof(string), typeof(string) }, null);
                if (key.Length == 1 && int.TryParse(key, out dg))
                {
                    // Digits must arrive as keypress "raw" (ch=<digit>); a keydown named "1" is ignored by channel entry.
                    if (kae != null) ev = kae.Invoke(null, new object[] { key, "remote" });
                    else ev = ctor.Invoke(new object[] { "keypress", new string[] { "key", "raw", "ch", key, "__source__", "remote" } });
                    Log("DIGIT keypress raw ch=" + key);
                }
                else if (kaf != null) ev = kaf.Invoke(null, new object[] { key, "remote" });
                else ev = ctor.Invoke(new object[] { "keydown", new string[] { "key", key, "__source__", "remote" } });
                Log("EVTTYPE " + ev.GetType().FullName);
                k.Invoke(null, new object[] { ev });
            };
            IntPtr h = FindClientWnd();
            if (h != IntPtr.Zero)
            {
                System.Windows.Forms.Control c = System.Windows.Forms.Control.FromHandle(h);
                if (c != null && c.InvokeRequired) { if (Environment.GetEnvironmentVariable("MR_SYNC_KEYS") != null) c.Invoke(call); else c.BeginInvoke(call); } else call();
                res = "ok (UI thread via TV2Client window)";
            }
            else { call(); res = "ok (direct, no window)"; }
        }
        catch (Exception ex)
        {
            Exception e2 = ex is TargetInvocationException && ex.InnerException != null ? ex.InnerException : ex;
            res = "ERR " + e2.GetType().Name + " " + e2.Message;
        }
        if (Environment.GetEnvironmentVariable("MR_DIAG") != null)
        try
        {
            Assembly core2 = CoreAsm();
            Type ac1T2 = core2.GetType("ac1");
            FieldInfo jf = ac1T2.GetField("j", BindingFlags.NonPublic | BindingFlags.Static);
            System.Collections.Hashtable ht = jf == null ? null : jf.GetValue(null) as System.Collections.Hashtable;
            string subs = "j field " + (jf == null ? "missing" : "ok");
            if (ht != null)
            {
                subs += " events=" + ht.Count + " keydown=";
                object d = ht.ContainsKey("keydown") ? ht["keydown"] : null;
                if (d is Delegate) { foreach (Delegate dd in ((Delegate)d).GetInvocationList()) subs += dd.Method.DeclaringType.FullName + "." + dd.Method.Name + ";"; }
                else subs += (d == null ? "none" : d.GetType().FullName);
            }
            Type ay0 = core2.GetType("ay0");
            if (ay0 != null) { foreach (FieldInfo fi in ay0.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static)) if (fi.Name == "m_t" || fi.Name == "m_f" || fi.Name == "ac") { object v = fi.GetValue(null); subs += " ay0." + fi.Name + "=" + (v == null ? "null" : v.ToString()); } }
            subs += " ac1fields="; foreach (FieldInfo fx in ac1T2.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static | BindingFlags.Instance)) subs += fx.Name + "/";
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
                        foreach (FieldInfo qf in typeof(object).Assembly.GetType("x") == null ? AllFields(q.GetType()) : null)
                        {
                            object qv = null; try { qv = qf.GetValue(q); } catch { }
                            qd += " " + qf.Name + "=" + (qv == null ? "null" : (qv is string ? (string)qv : qv.GetType().Name));
                            if (qv is System.Collections.Queue) qd += "(n=" + ((System.Collections.Queue)qv).Count + ")";
                        }
                        subs += qd + ">";
                    }
                }
            }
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
            try
            {
                foreach (FieldInfo af in core2.GetType("af3").GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static | BindingFlags.DeclaredOnly))
                {
                    object av = null; try { av = af.GetValue(null); } catch { }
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
                    foreach (FieldInfo qf in typeof(object).Assembly.GetType("x") == null ? AllFields(q.GetType()) : null)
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
                                subs += " threads:";
                foreach (System.Diagnostics.ProcessThread pt in System.Diagnostics.Process.GetCurrentProcess().Threads) subs += " " + pt.Id + "/" + pt.ThreadState + (pt.ThreadState == System.Diagnostics.ThreadState.Wait ? "/" + pt.WaitReason : "");
            }
            catch (Exception pe) { subs += " {pending err " + pe.Message + "}"; }
            try
            {
                object holder = core2.GetType("ac1").GetField("k", BindingFlags.NonPublic | BindingFlags.Static).GetValue(null);
                string td = " QTHREAD";
                if (holder != null)
                {
                    object cur = null; foreach (FieldInfo hf2 in AllFields(holder.GetType())) if (hf2.Name == "b") cur = hf2.GetValue(holder);
                    if (cur != null)
                    {
                        td += " CUREVENT=" + cur.GetType().Name;
                        foreach (FieldInfo cf in AllFields(cur.GetType()))
                        {
                            object cv = null; try { cv = cf.GetValue(cur); } catch { }
                            if (cv is Delegate) { Delegate dl = (Delegate)cv; td += " delegate=" + dl.Method.DeclaringType.FullName + "." + dl.Method.Name + " target=" + (dl.Target == null ? "null" : dl.Target.GetType().FullName); }
                            if (cv != null && cv.GetType().BaseType == typeof(MulticastDelegate)) { Delegate dl3 = (Delegate)cv; td += " MULTICAST fld." + cf.Name + "=" + dl3.Method.DeclaringType.FullName + "." + dl3.Method.Name + " target=" + (dl3.Target == null ? "null" : dl3.Target.GetType().FullName); } if (cv is Delegate) { } else if (cv != null && !(cv is string) && !(cv is System.Collections.Hashtable)) { td += " fld." + cf.Name + "=" + cv.GetType().FullName; if (cv is Delegate) {} Delegate dl2 = cv as Delegate; if (dl2 != null) td += "->" + dl2.Method.DeclaringType.FullName + "." + dl2.Method.Name; } if (cv is System.Collections.Hashtable) foreach (object kk2 in ((System.Collections.Hashtable)cv).Keys) { object vv2 = ((System.Collections.Hashtable)cv)[kk2]; td += " " + kk2 + "=" + (vv2 == null ? "null" : vv2 is Delegate ? "delegate " + ((Delegate)vv2).Method.DeclaringType.FullName + "." + ((Delegate)vv2).Method.Name : vv2.ToString()); }
                        }
                    }
                }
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
            Type n9t = core2.GetType("n9");
            if (n9t != null)
            {
                foreach (FieldInfo nf in n9t.GetFields(BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static))
                {
                    object nv = null; try { nv = nf.GetValue(null); } catch { }
                    subs += " {n9." + nf.Name + ":" + nf.FieldType.Name + "=" + (nv == null ? "null" : nv.ToString()) + (nv is DateTime ? " ticks=" + ((DateTime)nv).Ticks + " max=" + DateTime.MaxValue.Ticks : "") + "}";
                }
            }
            Log("DIAG " + subs);
        }
        catch (Exception dex) { Log("DIAG err " + dex.GetType().Name + " " + dex.Message); }
        Log("INPROCDISPATCH t+" + (DateTime.Now - Started).TotalSeconds.ToString("F1") + "s keydown key=" + key + " " + res + " " + WakeState());
    }
    static void LogModules()
    {
        Log("--- modules of interest ---");
        foreach (ProcessModule m in Process.GetCurrentProcess().Modules)
        {
            string n = m.ModuleName.ToLowerInvariant();
            if (n.Contains("tv2") || n.Contains("coredll") || n.Contains("xdrm") || n.Contains("managed") || n.Contains("broadcast") || n.Contains("zlib") || n.Contains("forms"))
                Log("  MOD " + m.ModuleName + " " + m.FileName);
        }
    }


    // ---- zero-drive-letter path redirector (MrPathRedirect.dll); falls back to an auto-picked DefineDosDevice letter ----
    [DllImport("MrPathRedirect.dll", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Unicode)] static extern int mr_pathredir_init(string driveDir);
    [DllImport("MrPathRedirect.dll", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr mr_pathredir_status();
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)] static extern bool DefineDosDeviceW(uint flags, string device, string target);
    [DllImport("kernel32.dll")] static extern uint GetLogicalDrives();
    static string FallbackLetter = null;
    static void ReleaseFallbackDrive()
    {
        if (FallbackLetter == null) return;
        try { DefineDosDeviceW(0x2 | 0x4, FallbackLetter + ":", Path.Combine(Root, "drive")); } catch { }
        FallbackLetter = null;
    }
    static void InitPathRedirect()
    {
        string driveDir = Path.Combine(Root, "drive");
        try
        {
            if (mr_pathredir_init(driveDir) != 0) { Log("PATHREDIR " + Marshal.PtrToStringAnsi(mr_pathredir_status())); return; }
            Log("PATHREDIR init returned 0: " + Marshal.PtrToStringAnsi(mr_pathredir_status()));
        }
        catch (Exception ex) { Log("PATHREDIR unavailable: " + ex.GetType().Name + " " + ex.Message); }
        try
        {
            uint mask = GetLogicalDrives();
            for (int i = 25; i >= 3; i--)
            {
                if ((mask & (1u << i)) != 0) continue;
                string L1 = ((char)('A' + i)).ToString();
                if (DefineDosDeviceW(0, L1 + ":", @"\??\" + driveDir))
                {
                    FallbackLetter = L1;
                    Environment.SetEnvironmentVariable("MR_WORKDIR", L1 + @":\");
                    AppDomain.CurrentDomain.ProcessExit += delegate { ReleaseFallbackDrive(); };
                    Log("PATHREDIR fallback: auto drive " + L1 + ": -> " + driveDir + " (released on exit)");
                    return;
                }
            }
            Log("PATHREDIR fallback failed: no free drive letter");
        }
        catch (Exception ex) { Log("PATHREDIR fallback error " + ex.GetType().Name + " " + ex.Message); }
    }

    [STAThread]
    static int Main(string[] args)
    {
        Root = Path.GetDirectoryName(Assembly.GetExecutingAssembly().Location);
        Bin = Path.Combine(Root, "bin");
        string tag = args.Length > 0 ? args[0] : "run";
        int seconds = args.Length > 1 ? int.Parse(args[1]) : 20;
        LogPath = Path.Combine(Root, "launcher-" + tag + ".log");
        File.WriteAllText(LogPath, "");
        foreach (string f in Directory.GetFiles(Root, "*-calls.log")) { try { File.Delete(f); } catch { } }
        Log("=== Mediaroom desktop stand-in experiment launcher ===");
        Log("CLR=" + Environment.Version + " procBits=" + (IntPtr.Size * 8) + " host=" + Environment.MachineName);
        Log("root=" + Root + " cwd=" + Environment.CurrentDirectory);
        StringBuilder ca = new StringBuilder();
        for (int i = 2; i < args.Length; i++) ca.Append(args[i] + " ");
        Log("client args: " + ca);
        SetDllDirectory(Root);
        InitPathRedirect();
        string wd = Environment.GetEnvironmentVariable("MR_WORKDIR"); Directory.SetCurrentDirectory(string.IsNullOrEmpty(wd) ? Root : wd);

        AppDomain.CurrentDomain.AssemblyResolve += OnResolve;
        AppDomain.CurrentDomain.AssemblyLoad += OnLoad;
        AppDomain.CurrentDomain.FirstChanceException += OnFirstChance;
        AppDomain.CurrentDomain.UnhandledException += delegate(object s, UnhandledExceptionEventArgs e) { LogEx("UNHANDLED(terminating=" + e.IsTerminating + ")", e.ExceptionObject as Exception); };
        System.Windows.Forms.Application.ThreadException += delegate(object s, ThreadExceptionEventArgs e) { LogEx("WINFORMS-THREAD-EXCEPTION", e.Exception); };

        string exe = Path.Combine(Bin, "tv2clientce.exe");
        Assembly stub;
        try { stub = Assembly.LoadFrom(exe); Log("LoadFrom OK " + stub.FullName); }
        catch (Exception ex) { LogEx("LoadFrom FAIL", ex); return 2; }
        MethodInfo ep = stub.EntryPoint;
        Log("EntryPoint: " + (ep == null ? "(null)" : ep.DeclaringType.FullName + "." + ep.Name));
        if (ep == null) return 3;

        List<string> cargs = new List<string>();
        for (int i = 2; i < args.Length; i++) cargs.Add(args[i]);
        Exception caught = null; bool finished = false;
        Thread t = new Thread(delegate()
        {
            try
            {
                object[] a = ep.GetParameters().Length == 1 ? new object[] { cargs.ToArray() } : null;
                Log("INVOKE calling entry");
                object rr = ep.Invoke(null, a);
                finished = true;
                Log("INVOKE returned " + (rr ?? "(null)"));
            }
            catch (Exception ex) { caught = ex; LogEx("INVOKE exception", ex); }
        });
        t.SetApartmentState(ApartmentState.STA);
        t.IsBackground = true;
        t.Start();
        if (Environment.GetEnvironmentVariable("MR_INTERACTIVE") == "1" || tag == "interactive")
        {
            InteractiveMode = true;
        }        Started = DateTime.Now;
        string kp = Environment.GetEnvironmentVariable("MR_KEYS");
        if (!string.IsNullOrEmpty(kp)) KeyPlan.AddRange(kp.Split(new char[] { ',' }, StringSplitOptions.RemoveEmptyEntries));
        Log("key plan: " + (kp ?? "(none)"));
        if (InteractiveMode)
        {
            Thread vt = new Thread(delegate() { RunInteractive(t); });
            vt.SetApartmentState(ApartmentState.STA);
            vt.Start();
            vt.Join();
            Log("INTERACTIVE window closed");
            try { File.WriteAllText(Path.Combine(Root, "mock-stop.flag"), ""); } catch { }
            Environment.Exit(0);
        }        DateTime end = DateTime.Now.AddSeconds(seconds);
        int tick = 0;
        while (DateTime.Now < end && t.IsAlive)
        {
            Thread.Sleep(500);
            if (Environment.GetEnvironmentVariable("MR_NATIVE_LOG") != null) DrainNative();
            InjectKeys();
            tick++;
            if (tick % 10 == 0) LogWindows("t+" + (tick / 2) + "s");
        }
        DrainNative();
        Log("END alive=" + t.IsAlive + " finished=" + finished + " caught=" + (caught != null));
        LogWindows("end");
        LogModules();
        lock (L)
        {
            Log("--- first-chance exception summary ---");
            foreach (KeyValuePair<string, int> kv in Seen) Log("  x" + kv.Value + "  " + kv.Key);
        }
        Environment.Exit(0);
        return 0;
    }

    static bool InteractiveMode = false;
    static Form ViewForm; static ViewCanvas ViewPanel; static Label StatusLabel; static Button PlayPauseButton;
    class MrForm : Form
    {
        protected override bool ProcessCmdKey(ref Message msg, Keys keyData)
        {
            Keys k = keyData & Keys.KeyCode;
            bool ctrl = (keyData & Keys.Control) == Keys.Control;
            string key = null;
            if (ctrl && k == Keys.Left) key = "mr-rew";
            else if (ctrl && k == Keys.Right) key = "mr-ff";
            else if (!ctrl && (k == Keys.Space || k == Keys.P || k == Keys.MediaPlayPause || k == Keys.Play || k == Keys.Pause)) key = "mr-pause";
            else if (!ctrl && (k == Keys.Oemcomma)) key = "mr-rew";
            else if (!ctrl && (k == Keys.OemPeriod)) key = "mr-ff";
            if (key != null) { MrControl(key); return true; }
            return base.ProcessCmdKey(ref msg, keyData);
        }
    }
    [DllImport("TV2Engine.dll")] static extern void MrPresentNow();
    class ViewCanvas : Panel
    {
        const int WM_ERASEBKGND = 0x0014;
        public ViewCanvas() { SetStyle(ControlStyles.Opaque | ControlStyles.AllPaintingInWmPaint | ControlStyles.UserPaint | ControlStyles.OptimizedDoubleBuffer, true); DoubleBuffered = true; }
        // D3D9 owns this HWND: turn off WinForms double-buffering so GDI+ never fights the swap chain on click/focus.
        public void UseD3DSurface()
        {
            DoubleBuffered = false;
            SetStyle(ControlStyles.OptimizedDoubleBuffer, false);
            SetStyle(ControlStyles.Opaque | ControlStyles.AllPaintingInWmPaint | ControlStyles.UserPaint, true);
        }
        protected override void WndProc(ref Message m)
        {
            if (m.Msg == WM_ERASEBKGND && MrVideo.UseD3D) { m.Result = (IntPtr)1; return; }
            base.WndProc(ref m);
        }
        protected override void OnPaintBackground(PaintEventArgs e) { }
        protected override void OnPaint(PaintEventArgs e)
        {
            // The D3D9 presenter has its own render thread; do not present/upload from the UI paint path.
            if (MrVideo.UseD3D) return;
            try { MrVideo.Paint(e.Graphics, ClientRectangle); } catch { try { MrPresentNow(); } catch { } }
        }
    }

    [DllImport("user32.dll")] static extern bool ShowWindow(IntPtr h, int cmd);

        // ---- live TV playback (Samsung TV Plus HLS via ffplay, synced to remote keys) ----
    static string[] LvName = new string[0], LvUrl = new string[0], LvProgs = new string[0]; static int[] LvNum = new int[0];
    static int LvCur = 0, LvHi = 0; static bool LvGuide = false; static string LvDigits = ""; static DateTime LvDigitAt = DateTime.MinValue;
    static Process LvProc = null; static string LvFfplay = null;
    static void LvLoad()
    {
        try
        {
            string lp = Path.Combine(Root, "feeds\\lineup.txt");
            if (!File.Exists(lp)) { Log("LIVE no feeds\\lineup.txt"); return; }
            var n = new List<string>(); var u = new List<string>(); var p = new List<string>(); var nums = new List<int>();
            foreach (string line in File.ReadAllLines(lp, Encoding.UTF8))
            {
                string[] f = line.Split('|');
                if (f.Length < 5 || f[0] == "pos") continue;
                int num; if (!int.TryParse(f[1], out num)) num = n.Count + 1;
                n.Add(f[2]); nums.Add(num); u.Add(f[4]); p.Add(f.Length > 5 ? f[5] : "");
            }
            LvName = n.ToArray(); LvUrl = u.ToArray(); LvProgs = p.ToArray(); LvNum = nums.ToArray();
            LvFfplay = FindTool("ffplay.exe"); LvFfmpeg = FindTool("ffmpeg.exe");
            Log("LIVE lineup channels=" + LvName.Length + " ffplay=" + (LvFfplay ?? "none") + " ffmpeg=" + (LvFfmpeg ?? "none"));
        }
        catch (Exception ex) { Log("LIVE load failed: " + ex.Message); }
    }
    static string LvNowNext(int i)
    {
        try
        {
            DateTime now = DateTime.UtcNow; string cur = null, next = null;
            foreach (string s in LvProgs[i].Split(';'))
            {
                string[] f = s.Split('~'); if (f.Length < 3) continue;
                DateTime st = DateTime.ParseExact(f[0].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
                DateTime en = DateTime.ParseExact(f[1].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
                if (st <= now && now < en) cur = f[2];
                else if (st > now && next == null) next = f[2];
            }
            return (cur ?? "No info") + (next != null ? "  |  Next: " + next : "");
        }
        catch { return ""; }
    }
    static void LvStop()
    {
        try { if (LvProc != null && !LvProc.HasExited) { LvProc.CloseMainWindow(); if (!LvProc.WaitForExit(1500)) LvProc.Kill(); } } catch { }
        LvProc = null;
    }
    static void LvTune(int i, string why)
    {
        if (LvName.Length == 0) return;
        if (i < 0) i = LvName.Length - 1; if (i >= LvName.Length) i = 0;
        LvCur = i; LvHi = i;
        Log("LIVE key-tracked ch " + LvNum[i] + " " + LvName[i] + " (" + why + ")");
    }
    static int LvTuned = -1;
    static int LvPlaying() { return (LvTuned >= 0 && LvTuned < LvName.Length) ? LvTuned : LvCur; }
    static int LvUrlIndex(string url)
    {
        if (string.IsNullOrEmpty(url)) return -1;
        for (int k = 0; k < LvUrl.Length; k++) if (string.Equals(LvUrl[k], url, StringComparison.OrdinalIgnoreCase)) return k;
        for (int k = 0; k < LvUrl.Length; k++) if (LvUrl[k].Length > 8 && (url.StartsWith(LvUrl[k], StringComparison.OrdinalIgnoreCase) || LvUrl[k].StartsWith(url, StringComparison.OrdinalIgnoreCase))) return k;
        return -1;
    }
    static void LvClientTuned(int idx)
    {
        LvTuned = idx;
        if (idx >= 0) { LvCur = idx; Log("LIVE client tuned ch " + LvNum[idx] + " " + LvName[idx] + " now: " + LvNowNext(idx)); }
        else Log("LIVE client tuned unknown url " + MrVideo.TunedUrl);
        try { if (ViewForm != null && ViewForm.IsHandleCreated) ViewForm.BeginInvoke((Action)delegate { if (StatusLabel != null && idx >= 0) StatusLabel.Text = (RecProc != null ? "[REC] " : "") + "Ch " + LvNum[idx] + "  " + LvName[idx] + "   " + LvNowNext(idx); if (RecProc != null && idx >= 0 && ViewForm != null) ViewForm.Text = "[REC] Mediaroom Desktop - " + LvNum[RecChan] + " " + LvName[RecChan]; }); } catch { }
    }
    static int LvFindNum(int num) { for (int i = 0; i < LvNum.Length; i++) if (LvNum[i] == num) return i; return -1; }
    static void LvKey(string key)
    {
        if (LvName.Length == 0) return;
        bool wasGuide = LvGuide;
        if (LvDigits.Length > 0 && (DateTime.Now - LvDigitAt).TotalSeconds > 4) LvDigits = "";
        int d;
        if (key.Length == 1 && int.TryParse(key, out d)) { LvDigits += key; LvDigitAt = DateTime.Now; if (StatusLabel != null) StatusLabel.Text = "Channel entry: " + LvDigits; if (LvDigits.Length >= 4) LvCommitDigits(); return; }
        if (key == "enter" && LvDigits.Length > 0) { LvCommitDigits(); return; }
        if (key == "channelup") { LvGuide = false; LvTune(LvCur + 1, "channelup"); return; }
        if (key == "channeldown") { LvGuide = false; LvTune(LvCur - 1, "channeldown"); return; }
        if (key == "guide") { LvGuide = true; LvHi = LvCur; return; }
        if (key == "menu" || key == "UI.WatchTV" || key == "back") { LvGuide = false; return; }
        if (LvGuide && key == "up") { LvHi = (LvHi - 1 + LvName.Length) % LvName.Length; return; }
        if (LvGuide && key == "down") { LvHi = (LvHi + 1) % LvName.Length; return; }
        if (LvGuide && key == "enter") { LvGuide = false; LvTune(LvHi, "guide enter"); return; }
    }
    static void LvCommitDigits()
    {
        int num; int.TryParse(LvDigits, out num); LvDigits = "";
        int i = LvFindNum(num);
        if (i < 0 && num >= 1 && num <= LvName.Length) i = num - 1;
        if (i >= 0) { LvGuide = false; LvTune(i, "digits " + num); } else Log("LIVE unknown channel " + num);
    }
    static void SyncGuide(bool wasGuide, string key)
    {
        if (!wasGuide && LvGuide) { MrVideo.SetGuideOpen(true, key); return; }
        if (wasGuide && !LvGuide) { MrVideo.SetGuideOpen(false, key); return; }
        // Guide may also be opened from inside the client (Menu > Guide); fall back to the tracked flag for OK/Back.
        if (!wasGuide && MrVideo.GuideOpen && (key == "enter" || key == "back" || key == "menu" || key == "UI.WatchTV" || key == "channelup" || key == "channeldown"))
            MrVideo.SetGuideOpen(false, key);
    }
    static void SendRemote(string key)
    {
        bool wasGuide = LvGuide;
        MrVideo.NoteGuideKey(key);
        if (key == "UI.WatchTV") DispatchEventName("UI.WatchTV"); else DispatchRemoteKey(key); try { LvKey(key); SyncGuide(wasGuide, key); } catch (Exception lex) { Log("LIVE key error " + lex.Message); }
        if (StatusLabel != null && key != "record" && key != "recordings") StatusLabel.Text = (RecProc != null ? "[REC] " : "") + "Sent: " + key + "   " + DateTime.Now.ToString("h:mm:ss tt");
        if (ViewPanel != null) ViewPanel.Focus();
    }

    static string MapKey(Keys k)
    {
        switch (k)
        {
            case Keys.G: case Keys.F1: return "guide";
            case Keys.M: case Keys.Home: return "menu";
            case Keys.Up: return "up";
            case Keys.Down: return "down";
            case Keys.Left: return "left";
            case Keys.Right: return "right";
            case Keys.Enter: return "enter";
            case Keys.Back: case Keys.Escape: return "back";
            case Keys.I: return "info";
            case Keys.PageUp: return "channelup";
            case Keys.PageDown: return "channeldown";
            case Keys.O: return "options";
        case Keys.R: return "record";
        case Keys.D: return "recordings";
            case Keys.E: return "UI.WatchTV";
            case Keys.P: case Keys.Space: case Keys.MediaPlayPause: case Keys.Play: case Keys.Pause: return "mr-pause";
            case Keys.Oemcomma: return "mr-rew";
            case Keys.OemPeriod: return "mr-ff";
            case Keys.F9: case Keys.Add: case Keys.Oemplus: return "mr-volup";
            case Keys.F8: case Keys.Subtract: case Keys.OemMinus: return "mr-voldown";
            case Keys.F10: return "mr-mute";
        }
        if (k >= Keys.D0 && k <= Keys.D9) return ((int)(k - Keys.D0)).ToString();
        if (k >= Keys.NumPad0 && k <= Keys.NumPad9) return ((int)(k - Keys.NumPad0)).ToString();
        return null;
    }

    static Button MkButton(string text, string key, int x, ref int y)
    {
        Button b = new Button();
        b.Text = text; b.Tag = key;
        b.SetBounds(x, y, 118, 34);
        b.FlatStyle = FlatStyle.System;
        b.TabStop = false;
        b.Click += delegate(object s, EventArgs e) { string bk = (string)((Button)s).Tag; if (bk == "record") RecToggle(); else if (bk == "recordings") SendRemote("recordedtv"); else if (bk.StartsWith("mr-")) MrControl(bk); else SendRemote(bk); if (ViewPanel != null) ViewPanel.Focus(); };
        y += 40;
        return b;
    }

    static void RunInteractive(Thread client)
    {
        Application.EnableVisualStyles();
        ViewForm = new MrForm();
        ViewForm.Text = "Mediaroom Desktop";
        Rectangle wa = Screen.PrimaryScreen.WorkingArea; int vw = Math.Min(1280, wa.Width - 150); int vh = Math.Min(720, wa.Height - 40); if (vw * 720 > vh * 1280) vw = vh * 1280 / 720; else vh = vw * 720 / 1280; ViewForm.ClientSize = new Size(vw + 140, vh);
        ViewForm.StartPosition = FormStartPosition.CenterScreen;
        ViewForm.KeyPreview = true;
        ViewForm.BackColor = Color.Black;

        ViewPanel = new ViewCanvas(); ViewPanel.Text = "MediaroomCanvas";
        ViewPanel.SetBounds(0, 0, vw, vh);
        ViewPanel.BackColor = Color.Black;
        ViewPanel.TabStop = true;
        ViewForm.Controls.Add(ViewPanel);

        Panel bar = new Panel();
        bar.SetBounds(vw, 0, 140, vh);
        bar.BackColor = Color.FromArgb(32, 32, 32);
        ViewForm.Controls.Add(bar);
        int y = 10;
        string[,] btns = new string[,] { { "Guide (G)", "guide" }, { "Menu (M)", "menu" }, { "Up", "up" }, { "Down", "down" }, { "Left", "left" }, { "Right", "right" }, { "OK (Enter)", "enter" }, { "Back (Esc)", "back" }, { "Info (I)", "info" }, { "Ch + (PgUp)", "channelup" }, { "Ch - (PgDn)", "channeldown" }, { "Record (R)", "record" }, { "Recordings (D)", "recordings" }, { "Exit to TV", "UI.WatchTV" } };
        int step = vh < 660 ? 32 : 40;
        for (int i = 0; i < btns.GetLength(0); i++)
        {
            Button rb = MkButton(btns[i, 0], btns[i, 1], 11, ref y);
            if (step != 40) { rb.Height = 28; y -= (40 - step); }
            bar.Controls.Add(rb);
        }
        // transport row: <<  ||/>  >>   (, / Ctrl+Left = rewind 10s, Space / P = pause, . / Ctrl+Right = forward 10s)
        string[] tk = { "mr-rew", "mr-pause", "mr-ff" }; string[] tt = { "<<", "||", ">>" };
        for (int i = 0; i < 3; i++)
        {
            Button tb = new Button();
            tb.Text = tt[i]; tb.Tag = tk[i];
            tb.SetBounds(11 + i * 40, y, 38, 30);
            tb.FlatStyle = FlatStyle.System;
            tb.TabStop = false;
            tb.Font = new Font(tb.Font, FontStyle.Bold);
            tb.Click += delegate(object s, EventArgs e) { MrControl((string)((Button)s).Tag); if (ViewPanel != null) ViewPanel.Focus(); };
            bar.Controls.Add(tb);
            if (tk[i] == "mr-pause") PlayPauseButton = tb;
        }
        y += 36;

        StatusLabel = new Label();
        StatusLabel.SetBounds(6, y + 6, 130, 80);
        StatusLabel.ForeColor = Color.Gainsboro;
        StatusLabel.Text = "Keys: G guide, M menu, arrows, Enter OK, Esc back, Space/P pause, , rewind, . fwd";
        bar.Controls.Add(StatusLabel);

        ContextMenuStrip cm = new ContextMenuStrip();
        string[,] ctx = new string[,] { { "Guide", "guide" }, { "Menu", "menu" }, { "OK", "enter" }, { "Back", "back" }, { "Info", "info" }, { "Channel +", "channelup" }, { "Channel -", "channeldown" }, { "Exit to TV", "UI.WatchTV" }, { "Recorded TV", "recordedtv" }, { "Local recordings folder (launcher DVR files)", "mr-reclist" } };
        for (int i = 0; i < ctx.GetLength(0); i++)
        {
            ToolStripMenuItem mi = new ToolStripMenuItem(ctx[i, 0]);
            mi.Tag = ctx[i, 1];
            mi.Click += delegate(object s, EventArgs e) { string ck = (string)((ToolStripMenuItem)s).Tag; if (ck == "mr-reclist") RecShowList(); else SendRemote(ck); };
            cm.Items.Add(mi);
        }
        ViewPanel.ContextMenuStrip = cm;

        ViewForm.KeyDown += delegate(object s, KeyEventArgs e)
        {
            string key = MapKey(e.KeyCode);
            if (key == "record") { RecToggle(); e.Handled = true; e.SuppressKeyPress = true; }
            else if (key != null && (key == "mr-pause" || key == "mr-rew" || key == "mr-ff")) { e.Handled = true; e.SuppressKeyPress = true; }
            else if (key != null && key.StartsWith("mr-")) { MrControl(key); e.Handled = true; e.SuppressKeyPress = true; }
            else if (key == "recordings") { SendRemote("recordedtv"); Log("RECORDINGS key D -> native Recorded TV (recordedtv)"); e.Handled = true; e.SuppressKeyPress = true; }
            else if (key != null) { SendRemote(key); e.Handled = true; e.SuppressKeyPress = true; }
        };
        ViewPanel.MouseDown += delegate(object s, MouseEventArgs e) { ViewPanel.Focus(); };
        ViewPanel.MouseWheel += delegate(object s, MouseEventArgs e) { SendRemote(e.Delta > 0 ? "up" : "down"); };
        ViewPanel.MouseEnter += delegate(object s, EventArgs e) { ViewPanel.Focus(); };

        System.Windows.Forms.Timer tmr = new System.Windows.Forms.Timer();
        tmr.Interval = 500;
        tmr.Tick += delegate(object s, EventArgs e)
        {
            if (Environment.GetEnvironmentVariable("MR_NATIVE_LOG") != null) DrainNative();
            InjectKeys();
            IntPtr h = FindClientWnd();
            if (h != IntPtr.Zero && IsWindowVisible(h)) ShowWindow(h, 0);
            if (!client.IsAlive) { Log("INTERACTIVE client thread ended"); ViewForm.Close(); }
        };
        tmr.Start();
        ViewForm.Shown += delegate(object s, EventArgs e) { ViewPanel.Focus(); Log("INTERACTIVE window shown"); LvLoad(); MrVideo.Logger = delegate(string m) { Log(m); }; MrVideo.FfmpegPath = LvFfmpeg; MrVideo.UrlToIndex = LvUrlIndex; MrVideo.OnTuned = LvClientTuned; MrVideo.InitD3D(ViewPanel); if (MrVideo.UseD3D) { ViewPanel.UseD3DSurface(); Log("INTERACTIVE D3D9 surface: WinForms double-buffer off, OnPaint no-op (presenter thread draws)"); } MrVideo.Start(ViewPanel); };
        ViewForm.FormClosed += delegate(object s, FormClosedEventArgs e) { RecStop("window closed"); MrVideo.StopAll(); MrVideo.ShutdownD3D(); Log("INTERACTIVE form closed"); };
        Application.Run(ViewForm);
    }

    static void DispatchEventName(string name)
    {
        try
        {
            Assembly core = CoreAsm();
            Type qtT = core.GetType("qt"); Type ac1T = core.GetType("ac1");
            ConstructorInfo ctor = qtT.GetConstructor(new Type[] { typeof(string) });
            MethodInfo k = ac1T.GetMethod("k", BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static, null, new Type[] { qtT }, null);
            object ev = ctor.Invoke(new object[] { name });
            k.Invoke(null, new object[] { ev });
            Log("INPROCDISPATCH event " + name + " ok");
        }
        catch (Exception ex) { Log("INPROCDISPATCH event " + name + " ERR " + ex.Message); }
    }


    // ---- DVR recording (ffmpeg -c copy of the tuned channel's HLS stream) ----
    static string LvFfmpeg = null; static Process RecProc = null; static string RecFile = null; static DateTime RecStart; static int RecChan = 0;
    static string FindTool(string exe)
    {
        var c = new List<string>();
        string path = Environment.GetEnvironmentVariable("PATH") ?? "";
        foreach (string d in path.Split(';')) if (d.Trim().Length > 0) c.Add(Path.Combine(d.Trim().Trim('"'), exe));
        string up = Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
        string la = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
        c.Add(Path.Combine(Root, "ffmpeg\\" + exe)); c.Add(Path.Combine(Root, exe));
        c.Add(Path.Combine(up, @"Desktop\kmttg_v2.9.5-l\ffmpeg\" + exe));
        c.Add(Path.Combine(up, @"Documents\GitHub\FeedFetcher\bin\" + exe));
        c.Add(Path.Combine(la, @"Microsoft\WinGet\Links\" + exe));
        c.Add(@"C:\ffmpeg\bin\" + exe); c.Add(@"C:\Program Files\ffmpeg\bin\" + exe);
        try { foreach (string d in Directory.GetDirectories(Path.Combine(up, @"Desktop\New folder (2)\Root\Program Files"), "net.downloadhelper*", SearchOption.AllDirectories)) c.Add(Path.Combine(d, @"converter\build\win\64\" + exe)); } catch { }
        foreach (string f in c) { try { if (File.Exists(f)) return f; } catch { } }
        return null;
    }
    static string SafeName(string s) { var sb = new StringBuilder(); foreach (char ch in s ?? "") sb.Append(char.IsLetterOrDigit(ch) ? ch : '_'); string r = sb.ToString().Trim('_'); return r.Length > 60 ? r.Substring(0, 60) : (r.Length == 0 ? "untitled" : r); }
    static string RecNowTitle(int i)
    {
        try { DateTime now = DateTime.UtcNow; foreach (string s in LvProgs[i].Split(';')) { string[] f = s.Split('~'); if (f.Length < 3) continue;
            DateTime st = DateTime.ParseExact(f[0].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
            DateTime en = DateTime.ParseExact(f[1].Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
            if (st <= now && now < en) return f[2]; } } catch { }
        return LvName.Length > i ? LvName[i] : "recording";
    }
    static void RecStatus(string s) { if (StatusLabel != null) StatusLabel.Text = s; }
    static void MrControl(string key)
    {
        string m;
        try
        {
            m = key == "mr-pause" ? MrVideo.TogglePause() : key == "mr-rew" ? MrVideo.Rewind() : key == "mr-ff" ? MrVideo.FastForward() : key == "mr-mute" ? MrVideo.ToggleMute() : MrVideo.ChangeVolume(key == "mr-volup" ? 10 : -10);
        }
        catch (Exception cex) { m = "control error"; Log("VIDEO control " + key + " error " + cex.Message); }
        Log("CONTROL " + key + " -> " + m);
        if (PlayPauseButton != null) PlayPauseButton.Text = MrVideo.Paused ? ">" : "||";
        if (StatusLabel != null) StatusLabel.Text = m;
    }
    static void RecToggle()
    {
        if (RecProc != null && !RecProc.HasExited) { RecStop("record pressed again"); return; }
        if (RecProc != null) RecStop("previous ffmpeg exited");
        if (LvFfmpeg == null) LvFfmpeg = FindTool("ffmpeg.exe");
        if (LvFfmpeg == null) { RecStatus("Record: ffmpeg.exe not found"); Log("REC ffmpeg.exe not found"); return; }
        if (LvName.Length == 0) { RecStatus("Record: no channels loaded"); return; }
        int i = LvPlaying(); RecChan = i;
        string dir = Path.Combine(Root, "recordings"); Directory.CreateDirectory(dir);
        RecStart = DateTime.Now;
        RecFile = Path.Combine(dir, LvNum[i] + "_" + SafeName(RecNowTitle(i)) + "_" + RecStart.ToString("yyyyMMdd-HHmmss") + ".ts");
        var psi = new ProcessStartInfo(LvFfmpeg, "-hide_banner -loglevel warning -re -y -extension_picky 0 -i \"" + LvUrl[i] + "\" -c copy -f mpegts \"" + RecFile + "\"");
        psi.UseShellExecute = false; psi.RedirectStandardInput = true; psi.RedirectStandardError = true; psi.CreateNoWindow = true;
        psi.WorkingDirectory = dir;
        RecProc = Process.Start(psi);
        RecProc.ErrorDataReceived += delegate(object s, DataReceivedEventArgs e) { if (e.Data != null) Log("REC ffmpeg: " + e.Data); };
        RecProc.BeginErrorReadLine();
        Log("REC start ch " + LvNum[i] + " " + LvName[i] + " -> " + RecFile);
        if (ViewForm != null) ViewForm.Text = "[REC] Mediaroom Desktop - " + LvNum[i] + " " + LvName[i];
        RecStatus("[REC] " + LvNum[i] + " " + RecNowTitle(i) + "  (R to stop)");
    }
    static void RecStop(string why)
    {
        if (RecProc == null) return;
        Process p = RecProc; RecProc = null;
        if (why != "window closed") { string f0 = RecFile; DateTime st0 = RecStart; ThreadPool.QueueUserWorkItem(delegate { RecFinish(p, why, f0, st0); }); return; }
        RecFinish(p, why, RecFile, RecStart);
    }
    static void RecFinish(Process p, string why, string RecFile, DateTime RecStart)
    {
        try {
            if (!p.HasExited) {
                try { p.StandardInput.Write('q'); p.StandardInput.Flush(); p.StandardInput.Close(); } catch { }
                if (!p.WaitForExit(8000)) { Log("REC ffmpeg did not exit after q; closing"); p.Kill(); p.WaitForExit(2000); }
            }
        } catch (Exception ex) { Log("REC stop error " + ex.Message); }
        long len = 0; try { if (RecFile != null && File.Exists(RecFile)) len = new FileInfo(RecFile).Length; } catch { }
        Log("REC stop (" + why + ") " + RecFile + " bytes=" + len + " seconds=" + (int)(DateTime.Now - RecStart).TotalSeconds);
        if (ViewForm != null) ViewForm.Text = "Mediaroom Desktop";
        RecStatus("Saved recording (" + (len / 1024) + " KB): " + Path.GetFileName(RecFile ?? ""));
    }
    static void RecShowList()
    {
        string dir = Path.Combine(Root, "recordings"); Directory.CreateDirectory(dir);
        var files = new List<string>(Directory.GetFiles(dir, "*.ts"));
        files.Sort((a, b) => File.GetLastWriteTime(b).CompareTo(File.GetLastWriteTime(a)));
        var f = new Form(); f.Text = "Recordings - " + dir; f.Size = new Size(720, 420); f.StartPosition = FormStartPosition.CenterParent;
        var lb = new ListBox(); lb.Dock = DockStyle.Fill; lb.Font = new Font("Segoe UI", 10);
        foreach (string x in files) lb.Items.Add(Path.GetFileName(x) + "   (" + (new FileInfo(x).Length / 1024) + " KB, " + File.GetLastWriteTime(x).ToString("g") + ")");
        if (files.Count == 0) lb.Items.Add("(no recordings yet - press R to record the current channel)");
        Action play = delegate {
            if (lb.SelectedIndex < 0 || lb.SelectedIndex >= files.Count) return;
            string fp = files[lb.SelectedIndex];
            if (LvFfplay == null) LvFfplay = FindTool("ffplay.exe");
            if (LvFfplay == null) { System.Diagnostics.Process.Start("explorer.exe", "/select,\"" + fp + "\""); return; }
            var psi = new ProcessStartInfo(LvFfplay, "-hide_banner -loglevel error -window_title \"Recording - " + Path.GetFileName(fp) + "\" -x 854 -y 480 \"" + fp + "\"");
            Process.Start(psi); Log("REC play " + fp);
        };
        lb.DoubleClick += delegate(object s, EventArgs e) { play(); };
        var bp = new Button(); bp.Text = "Play"; bp.Dock = DockStyle.Bottom; bp.Height = 32; bp.Click += delegate(object s, EventArgs e) { play(); };
        var bo = new Button(); bo.Text = "Open recordings folder"; bo.Dock = DockStyle.Bottom; bo.Height = 32; bo.Click += delegate(object s, EventArgs e) { System.Diagnostics.Process.Start("explorer.exe", "\"" + dir + "\""); };
        f.Controls.Add(lb); f.Controls.Add(bp); f.Controls.Add(bo);
        f.KeyPreview = true; f.KeyDown += delegate(object s, KeyEventArgs e) { if (e.KeyCode == Keys.Escape) f.Close(); if (e.KeyCode == Keys.Enter) play(); };
        Log("REC list " + files.Count + " recordings");
        f.Show(ViewForm);
    }

}

