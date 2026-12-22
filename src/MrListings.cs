using System.Net.Sockets;
// MrListings.cs - builds a Mediaroom "slab" (packed-table listings) from feeds\lineup.txt EPG
// and wraps it in the LISTINGS download container the TV2 client fetches from /listings/mrslab.bin.
// Packed-table V1 layout: 00, flags, kind|0x80, count:int32, size:int32, id:uint16, then offsets / data.
using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

partial class MrMockServer {
  // ---------- packed table writers (V1) ----------
  static void W16(List<byte> o, int v) { o.Add((byte)(v & 0xff)); o.Add((byte)((v >> 8) & 0xff)); }
  static void W32(List<byte> o, long v) { for (int i = 0; i < 4; i++) o.Add((byte)((v >> (8 * i)) & 0xff)); }
  static byte[] V1Header(int kind, int id, int count, int size) {
    var o = new List<byte>(); o.Add(0); o.Add(0); o.Add((byte)(id != 0 ? (kind | 0x80) : kind)); W32(o, count); W32(o, size); if (id != 0) W16(o, id); return o.ToArray();
  }
  static int OffWidth(long total) { return total < 256 ? 1 : total < 65536 ? 2 : total < 16777216 ? 3 : 4; }
  static void WOff(List<byte> o, long v, int w) { for (int i = 0; i < w; i++) o.Add((byte)((v >> (8 * i)) & 0xff)); }
  static byte[] LHier(int id, List<byte[]> children) {
    long total = 0; foreach (var c in children) total += c.Length;
    int w = OffWidth(total); var o = new List<byte>(V1Header(3, id, children.Count, w));
    long off = 0; foreach (var c in children) { WOff(o, off, w); off += c.Length; } WOff(o, off, w);
    foreach (var c in children) o.AddRange(c);
    return o.ToArray();
  }
  static byte[] LVar(int id, List<byte[]> items) {
    long total = 0; foreach (var c in items) total += c.Length;
    int w = OffWidth(total); var o = new List<byte>(V1Header(2, id, items.Count, w));
    long off = 0; foreach (var c in items) { WOff(o, off, w); off += c.Length; } WOff(o, off, w);
    foreach (var c in items) o.AddRange(c);
    return o.ToArray();
  }
  static byte[] LUtf8(int id, List<string> strs) { var items = new List<byte[]>(); foreach (string s in strs) items.Add(Encoding.UTF8.GetBytes(s ?? "")); return LVar(id, items); }
  static byte[] LStrs(int id, List<string> strs) {
    var items = new List<byte[]>();
    foreach (string s in strs) { var b = Encoding.UTF8.GetBytes(s ?? ""); var t = new byte[b.Length + 1]; Buffer.BlockCopy(b, 0, t, 0, b.Length); items.Add(t); }
    return LVar(id, items);
  }
  static byte[] LFixedBytes(int id, int size, List<long> vals) {
    var o = new List<byte>(V1Header(1, id, vals.Count, size));
    foreach (long v in vals) for (int i = 0; i < size; i++) o.Add((byte)((v >> (8 * i)) & 0xff));
    return o.ToArray();
  }
  static byte[] LBits(int id, int width, List<long> vals) {
    var o = new List<byte>(V1Header(0, id, vals.Count, width));
    long bitpos = 0; var data = new List<byte>();
    foreach (long v in vals) {
      for (int k = 0; k < width; k++) {
        int byteIdx = (int)(bitpos >> 3), bit = (int)(bitpos & 7);
        while (data.Count <= byteIdx) data.Add(0);
        if (((v >> k) & 1) != 0) data[byteIdx] |= (byte)(1 << bit);
        bitpos++;
      }
    }
    o.AddRange(data); return o.ToArray();
  }
  static int BitsNeeded(long max) { int n = 1; while ((1L << n) <= max) n++; return n; }

  // ---------- lineup EPG ----------
  class LProg { public DateTime S, E; public string T; public string D = ""; }
  static string[][] LineupRows() {
    var rows = new List<string[]>();
    string lp = Path.Combine(Root, "feeds\\lineup.txt");
    if (File.Exists(lp)) foreach (string line in File.ReadAllLines(lp, Encoding.UTF8)) { string[] f = line.Split('|'); if (f.Length >= 5 && f[0] != "pos") rows.Add(f); }
    return rows.ToArray();
  }
  static DateTime ParseProgTime(string s) {
    DateTime t = DateTime.ParseExact(s.Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
    int off = 0; s = s.Trim();
    if (s.Length >= 20 && (s[15] == '+' || s[15] == '-')) { off = int.Parse(s.Substring(16, 2)) * 60 + int.Parse(s.Substring(18, 2)); if (s[15] == '-') off = -off; }
    return DateTime.SpecifyKind(t.AddMinutes(-off), DateTimeKind.Utc);
  }
  static List<LProg> RowPrograms(string[] f) {
    var list = new List<LProg>();
    if (f.Length > 5) foreach (string s in f[5].Split(';')) {
      string[] p = s.Split('~'); if (p.Length < 3) continue;
      string dsc = p.Length > 3 ? p[3].Trim() : "";
      try { var q = new LProg(); q.S = ParseProgTime(p[0]); q.E = ParseProgTime(p[1]); q.T = p[2]; q.D = dsc; if (q.E > q.S) list.Add(q); } catch { }
    }
    list.Sort((a, b) => a.S.CompareTo(b.S));
    return list;
  }

  static byte[] ListingsFile = null; static string ListingsSig = null; static int ListingsVersion = 0;
  static readonly object ListingsLock = new object();

  static byte[] BuildListings() {
    lock (ListingsLock) {
      var rows = LineupRows();
      int n = rows.Length; if (n == 0) return null;
      DateTime now = DateTime.UtcNow;
      DateTime baseT = new DateTime(now.Year, now.Month, now.Day, 0, 0, 0, DateTimeKind.Utc).AddDays(-1);
      DateTime horizon = now.AddDays(3);
      // contiguous schedule per station
      var sched = new List<LProg>[n];
      var titles = new List<string>(); var titleIdx = new Dictionary<string, int>();
      for (int i = 0; i < n; i++) {
        var src = RowPrograms(rows[i]); var outp = new List<LProg>();
        DateTime cur = baseT;
        foreach (var p in src) {
          if (p.E <= baseT || p.S >= horizon) continue;
          DateTime s = p.S < baseT ? baseT : p.S;
          if (s > cur.AddSeconds(30)) { var gap = new LProg(); gap.S = cur; gap.E = s; gap.T = "No Info Available"; outp.Add(gap); }
          if (s < cur) s = cur;
          if (p.E <= s) continue;
          var q = new LProg(); q.S = s; q.E = p.E; q.T = p.T; q.D = p.D; outp.Add(q); cur = p.E;
        }
        if (cur < horizon) { var gap = new LProg(); gap.S = cur; gap.E = horizon; gap.T = outp.Count == 0 ? rows[i][2] : "No Info Available"; outp.Add(gap); }
        // snap to whole minutes
        foreach (var q in outp) { q.S = new DateTime(q.S.Ticks - q.S.Ticks % TimeSpan.TicksPerMinute, DateTimeKind.Utc); q.E = new DateTime(q.E.Ticks - q.E.Ticks % TimeSpan.TicksPerMinute, DateTimeKind.Utc); }
        outp.RemoveAll(q => q.E <= q.S);
        if (outp.Count == 0) { var q = new LProg(); q.S = baseT; q.E = horizon; q.T = rows[i][2]; outp.Add(q); }
        sched[i] = outp;
      }
      // programs table: one program record per schedule entry
      var progIndex = new List<int>[n]; int progCount = 0;
      var durations = new List<int>(); var durOf = new List<int>();
      var tIdx = new List<long>();
      var descFlags = new List<long>(); var descs = new List<string>();
      for (int i = 0; i < n; i++) {
        progIndex[i] = new List<int>();
        foreach (var q in sched[i]) {
          progIndex[i].Add(progCount++);
          string t = q.T; if (!titleIdx.ContainsKey(t)) { titleIdx[t] = titles.Count; titles.Add(t); }
          tIdx.Add(titleIdx[t]);
          string dd = q.D ?? ""; if (dd.Length > 0) { descFlags.Add(4); descs.Add(dd); } else descFlags.Add(0);
          int d = (int)Math.Round((q.E - q.S).TotalMinutes); if (d < 1) d = 1;
          int di = durations.IndexOf(d); if (di < 0) { durations.Add(d); di = durations.Count - 1; }
          durOf.Add(di);
        }
      }
      // ---- SLAB_HEADER (10) ----
      var identity = new byte[512]; for (int i = 0; i < 256; i++) identity[i] = (byte)i;
      var hdrItems = new List<byte[]>();
      hdrItems.Add(Encoding.ASCII.GetBytes("4d520000-0000-0000-0000-00000000e9c1"));
      hdrItems.Add(Encoding.ASCII.GetBytes("1"));
      hdrItems.Add(Encoding.ASCII.GetBytes("1"));
      hdrItems.Add(BitConverter.GetBytes(baseT.Ticks));
      hdrItems.Add(Encoding.ASCII.GetBytes("bpe"));
      hdrItems.Add(identity);
      hdrItems.Add(new byte[] { (byte)'1' }); // constants table 11 present => version string is header item 6; must be 1..3
      byte[] header = LVar(10, hdrItems);
      // ---- constants (11) ----
      byte[] consts = LHier(11, new List<byte[]> {
        LUtf8(0, new List<string> { "NO_EIT_EVENT_ID", "NO_PDC_PIL", "NO_PPV_CURRENCY", "NO_PPV_PRICE", "PRICE_DATA_SEPARATOR", "PRODUCTION_YEAR_BASE" }),
        LUtf8(0, new List<string> { "65536", "1048575", "!", "!", "|", "1900" }) });
      // ---- STATION (100) ----
      var st = new List<byte[]>();
      var sids = new List<long>(); var starts = new List<long>(); var ends = new List<long>(); var names = new List<string>();
      for (int i = 0; i < n; i++) {
        sids.Add(i + 1); names.Add(rows[i][2]);
        starts.Add((long)(sched[i][0].S - baseT).TotalSeconds);
        ends.Add((long)(sched[i][sched[i].Count - 1].E - baseT).TotalSeconds);
      }
      var empty = new List<string>(); for (int i = 0; i < n; i++) empty.Add("");
      st.Add(LFixedBytes(101, 4, sids));
      st.Add(LStrs(102, names));
      st.Add(LStrs(103, names));
      st.Add(LStrs(104, empty));
      st.Add(LStrs(106, new List<string> { "Type" }));
      st.Add(LStrs(107, new List<string> { "tv" }));
      var attr = new List<long>(); for (int i = 0; i < n; i++) attr.Add(0);
      st.Add(LHier(108, new List<byte[]> { LBits(0, 2, attr) }));
      st.Add(LFixedBytes(109, 4, starts));
      st.Add(LFixedBytes(110, 4, ends));
      st.Add(LStrs(111, new List<string> { "RECORD" }));
      var schedKids = new List<byte[]>();
      int pw = BitsNeeded(Math.Max(1, progCount - 1));
      for (int i = 0; i < n; i++) {
        var ps = new List<long>(); foreach (int p in progIndex[i]) ps.Add(p);
        var flags = new List<long>(); for (int k = 0; k < ps.Count; k++) flags.Add(0);
        schedKids.Add(LHier(i, new List<byte[]> { LBits(11201, pw, ps), LBits(11202, 7, flags), LBits(11203, 17, new List<long>()), LBits(11204, 20, new List<long>()) }));
      }
      st.Add(LHier(112, schedKids));
      st.Sort((x, y) => LidOf(x).CompareTo(LidOf(y)));
      byte[] stations = LHier(100, st);
      // ---- PROGRAM (200) ----
      var pr = new List<byte[]>();
      var fatKids = new List<byte[]>();
      var dkf = new List<long>(); int dseen = 0;
      for (int k0 = 0; k0 < progCount; k0 += 100) { dkf.Add(dseen); for (int k1 = k0; k1 < Math.Min(progCount, k0 + 100); k1++) if ((descFlags[k1] & 4) != 0) dseen++; }
      int dkw = BitsNeeded(Math.Max(1, descs.Count));
      for (int k = 1; k <= 11; k++) {
        if (k == 2) fatKids.Add(LHier(k, new List<byte[]> { LFixedBytes(0, 4, new List<long> { 100 }), LBits(0, dkw, dkf) }));
        else fatKids.Add(LHier(k, new List<byte[]> { LFixedBytes(0, 4, new List<long> { 100000 }), LBits(0, 13, new List<long> { 0 }) }));
      }
      pr.Add(LHier(3, fatKids));
      var dfat = new List<byte[]>();
      for (int i = 0; i < n; i++) dfat.Add(LHier(i + 1, new List<byte[]> { LFixedBytes(0, 4, new List<long> { 100000 }), LBits(0, 13, new List<long> { 0 }) }));
      pr.Add(LHier(4, dfat));
      var zeros = new List<long>(); for (int k = 0; k < progCount; k++) zeros.Add(0);
      pr.Add(LBits(201, 9, descFlags)); // bit 2 = program has a short description
      pr.Add(LStrs(202, new List<string> { "Dummy" }));
      pr.Add(LBits(203, 5, zeros));
      var dl = new List<long>(); foreach (int d in durOf) dl.Add(d);
      pr.Add(LBits(204, BitsNeeded(durations.Count), dl));
      var dv = new List<long>(); foreach (int d in durations) dv.Add(d);
      pr.Add(LBits(205, 16, dv)); // durations can exceed 255 min (leading gaps)
      pr.Add(LBits(206, 11, new List<long>()));
      pr.Add(LBits(207, BitsNeeded(Math.Max(1, titles.Count - 1)), tIdx));
      pr.Add(LStrs(208, titles));
      pr.Add(LStrs(209, new List<string> { "" }));
      pr.Add(LStrs(210, descs.Count > 0 ? descs : new List<string> { "" }));
      var pid = new List<long>(); for (int k = 0; k < progCount; k++) pid.Add(k + 1);
      pr.Add(LFixedBytes(211, 4, pid));
      pr.Add(LBits(215, 4, zeros));
      pr.Add(LBits(216, 8, zeros));
      pr.Add(LStrs(217, new List<string> { "" }));
      pr.Add(LFixedBytes(218, 3, new List<long> { 0 }));
      pr.Add(LStrs(219, new List<string> { "MPAA" }));
      pr.Add(LStrs(220, new List<string> { "" }));
      pr.Add(LStrs(221, new List<string> { "NR" }));
      pr.Add(LStrs(222, new List<string> { "ORIGINAL_TITLE" }));
      pr.Add(LFixedBytes(223, 4, new List<long>()));
      pr.Add(LStrs(224, new List<string>()));
      pr.Add(LBits(225, 8, new List<long>()));
      pr.Add(LStrs(226, new List<string>()));
      pr.Add(LBits(227, 1, new List<long>()));
      pr.Add(LStrs(228, new List<string>()));
      pr.Add(LStrs(229, new List<string>()));
      pr.Add(LStrs(230, new List<string>()));
      pr.Add(LBits(231, 13, new List<long>()));
      pr.Add(LStrs(232, new List<string> { "" }));
      pr.Add(LStrs(233, new List<string> { "" }));
      pr.Add(LBits(234, 9, zeros));
      pr.Add(LBits(256, 3, new List<long>()));
      pr.Add(LHier(257, new List<byte[]> { LBits(0, 2, new List<long>()), LBits(0, 12, new List<long>()), LBits(0, 9, new List<long>()), LBits(0, 12, new List<long>()) }));
      pr.Add(LStrs(258, new List<string> { "Actor" }));
      pr.Add(LStrs(259, new List<string> { "" }));
      pr.Add(LStrs(260, new List<string> { "" }));
      pr.Add(LStrs(261, new List<string> { "" }));
      pr.Sort((x, y) => LidOf(x).CompareTo(LidOf(y)));
      byte[] programs = LHier(200, pr);
      byte[] slab = LHier(1, new List<byte[]> { header, consts, stations, programs });
      // ---- download container: hierarchical id 1, entries of {header{group,key}, payload{bytes}} ----
      byte[] entry = LHier(1, new List<byte[]> { LUtf8(1, new List<string> { "all", "SLAB" }), LVar(3, new List<byte[]> { slab }) });
      byte[] file = LHier(1, new List<byte[]> { entry });
      byte[] sha = System.Security.Cryptography.SHA1.Create().ComputeHash(file);
      ListingsFile = file; ListingsSig = Convert.ToBase64String(sha);
      ListingsVersion = (int)(DateTime.UtcNow - new DateTime(2026, 1, 1)).TotalMinutes;
      try { File.WriteAllBytes(Path.Combine(Root, "feeds\\mrslab.bin"), file); } catch { }
      File.AppendAllText(Path.Combine(Root, "mock-server.log"), "listings: built slab for " + n + " stations, " + progCount + " programs, " + titles.Count + " titles, file " + file.Length + " bytes, version " + ListingsVersion + Environment.NewLine);
      return file;
    }
  }
  static int LidOf(byte[] t) { return (t[2] & 0x80) != 0 ? (t[11] | (t[12] << 8)) : 0; }

  static string ListingsCatalog() {
    if (BuildListings() == null)
      return "<catalog version=\"1\"><entries></entries></catalog>";
    return "<catalog version=\"" + ListingsVersion + "\"><entries><entry url=\"mrslab.bin\" signature=\"" + ListingsSig + "\"><groups>all</groups></entry></entries></catalog>";
  }
}

partial class MrMockServer {
  static void ServeListings(NetworkStream ns, string path) {
    try {
      byte[] f = ListingsFile ?? BuildListings();
      if (f == null) { byte[] e = Encoding.ASCII.GetBytes("HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"); ns.Write(e, 0, e.Length); return; }
      byte[] h = Encoding.ASCII.GetBytes("HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Length: " + f.Length + "\r\nConnection: close\r\n\r\n");
      ns.Write(h, 0, h.Length); ns.Write(f, 0, f.Length); ns.Flush();
      File.AppendAllText(Path.Combine(Root, "mock-server.log"), "listings: served " + path + " (" + f.Length + " bytes)" + Environment.NewLine);
    } catch (Exception ex) { try { File.AppendAllText(Path.Combine(Root, "mock-server.log"), "listings serve error " + ex.Message + Environment.NewLine); } catch { } }
  }
}
