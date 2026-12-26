
using System;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Security.Cryptography;
using System.Collections.Generic;

partial class MrMockServer {
  static string Root, LogPath, Mode;
  static int Count = 0;
  static object L = new object();
  static TcpListener Listener;
  static volatile bool Stop = false;
  static string Base = "http://127.0.0.1:18080";
  static RSACryptoServiceProvider ClientPub, ServerPriv;
  static byte[] ServerCert;
  static Dictionary<string, byte[]> Tickets = new Dictionary<string, byte[]>();
  static void Log(string s) { lock (L) { File.AppendAllText(LogPath, s + "\r\n"); } }

  static RSACryptoServiceProvider LoadBlob(string path, bool priv) {
    byte[] b = File.ReadAllBytes(path);
    int cbExp = BitConverter.ToInt32(b, 8), cbMod = BitConverter.ToInt32(b, 12), cbP1 = BitConverter.ToInt32(b, 16), cbP2 = BitConverter.ToInt32(b, 20);
    RSAParameters p = new RSAParameters(); int o = 24;
    p.Exponent = Sub(b, o, cbExp); o += cbExp;
    p.Modulus = Sub(b, o, cbMod); o += cbMod;
    if (priv) { p.P = Sub(b, o, cbP1); o += cbP1; p.Q = Sub(b, o, cbP2); o += cbP2;
      // derive remaining CRT params
      var rsa = new RSACryptoServiceProvider();
      BigInteger P = new BigInteger(Rev(p.P)), Q = new BigInteger(Rev(p.Q)), E = new BigInteger(Rev(p.Exponent));
      BigInteger D = E.modInverse((P - 1) * (Q - 1));
      BigInteger DP = D % (P - 1), DQ = D % (Q - 1), IQ = Q.modInverse(P);
      int half = p.P.Length;
      p.D = Fix(D, p.Modulus.Length); p.DP = Fix(DP, half); p.DQ = Fix(DQ, half); p.InverseQ = Fix(IQ, half);
    }
    var r = new RSACryptoServiceProvider(); r.ImportParameters(p); return r;
  }
  static byte[] Sub(byte[] b, int o, int n) { byte[] r = new byte[n]; Buffer.BlockCopy(b, o, r, 0, n); return r; }
  static byte[] Rev(byte[] b) { byte[] r = (byte[])b.Clone(); Array.Reverse(r); byte[] t = new byte[r.Length + 1]; Buffer.BlockCopy(r, 0, t, 0, r.Length); return t; }
  static byte[] Fix(BigInteger v, int len) { byte[] le = v.getBytes(); byte[] be = new byte[len]; for (int i = 0; i < le.Length && i < len; i++) be[len - 1 - i] = le[i]; return be; }

  static string Envelope(string body) {
    return "<?xml version=\"1.0\" encoding=\"utf-8\"?>" +
      "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\">" +
      "<soap:Body>" + body + "</soap:Body></soap:Envelope>";
  }
  static string Svc(string name, string path) { return "<service name=\"" + name + "\" uri=\"" + Base + path + "\" />"; }
  static string LoginExOk() {
    string svcs = Svc("sms", "/sms") + Svc("smsPublic", "/sms") + Svc("mdWS", "/mds") +
      Svc("ListingsClientDataVirtualDirectory", "/listings") + Svc("userstorePublicWS", "/userstore") +
      Svc("notificationWS", "/notification") + Svc("upgrade", "/upgrade") + Svc("clientLoggerWS", "/logger") +
      Svc("ntp", "/ntp") + Svc("bootstrapWS", "/bootstrap/Bootstrap.asmx") + Svc("epgWS", "/epg");
    string ci = "<clientInfo accountId=\"11111111-2222-3333-4444-555555555555\" bps=\"100000000\" error=\"0\" avPort=\"0\" HDStreams=\"2\" SDStreams=\"2\" DVREnabled=\"true\" MaxBitrate=\"20000000\" softwareVersion=\"2.6.31312.0\">" +
      "<serviceList>" + svcs + "</serviceList></clientInfo>";
    return Envelope("<LoginExResponse xmlns=\"http://tv2.microsoft.com/bootstrap\">" + ci + "</LoginExResponse>");
  }
  // Minimal schema-valid follow-on responses (shapes from the TV2SoapProxyGenerator readers).
  // ---- packed bouquet table (Microsoft.TV2.Common.Listings packed tables) ----
  static void PTHeader(List<byte> o, int kind, int id, int count, int sizeField, bool sizeIsOne) {
    o.Add(0x11);
    int f = kind | 0x08 | (sizeIsOne ? 0x20 : 0);
    o.Add((byte)f);
    o.Add((byte)id);
    if (count < 128) o.Add((byte)count); else { o.Add((byte)(0x80 | (count & 0x7f))); o.Add((byte)(count >> 7)); }
    if (!sizeIsOne) o.Add((byte)sizeField);
  }  static byte[] PTVar(int id, List<byte[]> items) {
    var o = new List<byte>(); PTHeader(o, 2, id, items.Count, 2, false);
    int off = 0; foreach (var it in items) { o.Add((byte)(off & 0xff)); o.Add((byte)(off >> 8)); off += it.Length; } o.Add((byte)(off & 0xff)); o.Add((byte)(off >> 8));
    foreach (var it in items) o.AddRange(it);
    return o.ToArray();
  }
  static byte[] PTFixed(int id, int itemSize, List<byte[]> items) {
    var o = new List<byte>(); PTHeader(o, 0, id, items.Count, itemSize, itemSize == 1);
    foreach (var it in items) o.AddRange(it);
    return o.ToArray();
  }
  static byte[] PTHier(int id, List<byte[]> children) {
    var o = new List<byte>(); PTHeader(o, 3, id, children.Count, 2, false);
    int off = 0; foreach (var c in children) { o.Add((byte)(off & 0xff)); o.Add((byte)(off >> 8)); off += c.Length; } o.Add((byte)(off & 0xff)); o.Add((byte)(off >> 8));
    foreach (var c in children) o.AddRange(c);
    return o.ToArray();
  }
  static byte[] U16(int v) { return new byte[] { (byte)(v & 0xff), (byte)(v >> 8) }; }
  static byte[] Bouquet() {
    var kids = new List<byte[]>();
    kids.Add(PTVar(2, new List<byte[]> { Encoding.UTF8.GetBytes("1"), Encoding.UTF8.GetBytes("1") }));
    var guids = new List<byte[]>();
    guids.Add(new Guid("b0000000-0000-0000-0000-000000000000").ToByteArray());
    for (int i = 0; i < Channels.Length; i++) guids.Add(ChanGuid(i).ToByteArray());
    kids.Add(PTFixed(3, 16, guids));
    kids.Add(PTVar(4, new List<byte[]> { Encoding.UTF8.GetBytes("en") }));
    int n = Channels.Length;
    var ids = new List<byte[]>(); var parents = new List<byte[]>(); var types = new List<byte[]>(); var children = new List<byte[]>(); var sorted = new List<byte[]>();
    ids.Add(U16(0)); parents.Add(new byte[] { 255 }); types.Add(new byte[] { 0 });
    var rootKids = new List<byte>(); for (int i = 0; i < n; i++) rootKids.AddRange(U16(i + 1));
    children.Add(rootKids.ToArray()); sorted.Add(rootKids.ToArray());
    for (int i = 0; i < n; i++) { ids.Add(U16(i + 1)); parents.Add(new byte[] { 0 }); types.Add(new byte[] { 1 }); children.Add(new byte[0]); sorted.Add(new byte[0]); }
    kids.Add(PTFixed(10, 2, ids));
    kids.Add(PTFixed(11, 1, parents));
    kids.Add(PTFixed(12, 1, types));
    kids.Add(PTVar(13, children));
    kids.Add(PTVar(14, sorted));
    var names = new List<byte[]>(); names.Add(Encoding.UTF8.GetBytes("All Channels"));
    for (int i = 0; i < n; i++) names.Add(Encoding.UTF8.GetBytes(Channels[i]));
    kids.Add(PTVar(100, names));
    kids.Sort((x, y) => PTId(x).CompareTo(PTId(y)));
    return PTHier(1, kids);
  }
  static int PTId(byte[] t) { return t[2]; }
  // channels: names taken from the cached U-verse listings root.bin on the Drive E dump (tvpass.org was unreachable)
  static string[] ChannelsDefault = { "ESPN", "USA Network", "TNT", "BET", "HBO", "CNN", "TBS", "AMC", "Bravo", "Discovery Channel", "Travel Channel", "History", "Comedy Central", "Animal Planet", "Food Network", "HGTV", "Cartoon Network", "Nickelodeon", "Disney Channel", "Fox News", "MSNBC", "CNBC", "FX", "A&E", "Lifetime", "TLC", "Syfy", "Spike", "MTV", "VH1" };
  static string[] Channels = ChannelsDefault;
  static int[] ChanNums = null;
  static string[] ChanUrls = null;
  static int ChanNum(int i) { return (ChanNums != null && i < ChanNums.Length) ? ChanNums[i] : i + 1; }
  static void LoadLineup() {
    try {
      string lp = Path.Combine(Root, "feeds\\lineup.txt");
      if (!File.Exists(lp)) return;
      var names = new List<string>(); var nums = new List<int>(); var urls = new List<string>();
      foreach (string line in File.ReadAllLines(lp, Encoding.UTF8)) {
        string[] f = line.Split('|');
        if (f.Length < 5 || f[0] == "pos") continue;
        int n; if (!int.TryParse(f[1], out n)) n = names.Count + 1;
        names.Add(f[2]); nums.Add(n); urls.Add(f[4]);
      }
      if (names.Count > 0) { Channels = names.ToArray(); ChanNums = nums.ToArray(); ChanUrls = urls.ToArray(); }
      File.AppendAllText(Path.Combine(Root, "mock-server.log"), "lineup: " + Channels.Length + " channels from feeds\\lineup.txt" + Environment.NewLine);
    } catch (Exception ex) { File.AppendAllText(Path.Combine(Root, "mock-server.log"), "lineup load failed: " + ex.Message + Environment.NewLine); }
  }  static Guid ChanGuid(int i) { return new Guid(i + 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); } // matches listings slab station ids
  static Guid SvcGuid(int i) { return new Guid(string.Format("eeeeeeee-0000-0000-0000-{0:x12}", i + 1)); }
  static string ChannelMapXml() {
    var sb = new StringBuilder("<channelmap name=\"MockMap\">");
    for (int i = 0; i < Channels.Length; i++) sb.Append("<channel tunerPosition=\"" + ChanNum(i) + "\" mdID=\"" + ChanGuid(i) + "\" />");
    return sb.Append("</channelmap>").ToString();
  }
  static string SvcUrl(int i) { return (ChanUrls != null && i < ChanUrls.Length && !string.IsNullOrEmpty(ChanUrls[i])) ? ChanUrls[i] : ("http://127.0.0.1:18080/stream/" + ChanNum(i) + ".m3u8"); }
  static string MediaDescXml() {
    var sb = new StringBuilder("<MediaDescriptions>");
    for (int i = 0; i < Channels.Length; i++) {
      sb.Append("<MediaDescription name=\"" + ChanGuid(i) + "\"><Channel id=\"" + ChanGuid(i) + "\" c=\"" + ChanNum(i) + "\" />");
      sb.Append("<ServiceCollection id=\"" + new Guid(string.Format("dddddddd-0000-0000-0000-{0:x12}", i + 1)) + "\" name=\"" + System.Security.SecurityElement.Escape(Channels[i]) + "\" isHD=\"false\"><ServiceCollectionService serviceId=\"" + SvcGuid(i) + "\" serviceOrder=\"0\" intent=\"FULLSCREEN_PRIMARY\" /><ServiceCollectionService serviceId=\"" + SvcGuid(i) + "\" serviceOrder=\"1\" intent=\"PIP_PRIMARY\" /></ServiceCollection>");
      sb.Append("<Service id=\"" + SvcGuid(i) + "\" name=\"" + System.Security.SecurityElement.Escape(Channels[i]) + "\" deliveryProfile=\"\" subSystem=\"RAW_UDP\"><data>" + System.Security.SecurityElement.Escape(SvcUrl(i)) + "</data></Service>");
      sb.Append("</MediaDescription>");
    }
    return sb.Append("</MediaDescriptions>").ToString();
  }
  // GetRights v1: version(4)=1, flags(7)=0 (no error, VLC rights field), skip 5, ushort result 0, ushort count,
  // per entry: Guid, VLC rights (7 = Play|Pause|Record), uint32 start secs, uint32 end secs since 2000-01-01 UTC
  static byte[] RightsBlob() {
    var ms = new MemoryStream();
    ms.WriteByte(0x10); ms.WriteByte(0x00);
    ms.WriteByte(0x00); ms.WriteByte(0x00);
    int rc = Channels.Length * 2; ms.WriteByte((byte)(rc >> 8)); ms.WriteByte((byte)(rc & 0xff));
    uint start = 0;
    uint end = (uint)(new DateTime(2036, 1, 1, 0, 0, 0, DateTimeKind.Utc) - new DateTime(2000, 1, 1, 0, 0, 0, DateTimeKind.Utc)).TotalSeconds;
    for (int i = 0; i < Channels.Length; i++) {
      foreach (Guid rg in new Guid[] { ChanGuid(i), SvcGuid(i) }) {
        ms.Write(rg.ToByteArray(), 0, 16);
        ms.WriteByte(0x1f);
        { byte[] d_ = BitConverter.GetBytes(start); Array.Reverse(d_); ms.Write(d_, 0, 4); }
        { byte[] d_ = BitConverter.GetBytes(end); Array.Reverse(d_); ms.Write(d_, 0, 4); }
      }
    }
    return ms.ToArray();
  }
  // Device values: point Main Menu > Search (navigation target "search") at the local MPF app.
  static string DeviceValuesXml() {
    string map = "<mappings><target name=\"search\" location=\"page:http://127.0.0.1:18080/apps/hello.xml\"/></mappings>";
    return "<DeviceValue Key=\"NavigationTargetMappingFile\" Value=\"" + System.Security.SecurityElement.Escape(map) + "\" />";
  }
  // Serve local MPF app pages from the apps\ folder next to the server.
  static void ServeApp(NetworkStream ns, string path) {
    string rel = path.Substring("/apps/".Length);
    int q = rel.IndexOf('?'); if (q >= 0) rel = rel.Substring(0, q);
    rel = Uri.UnescapeDataString(rel).Replace('/', '\\');
    string dir = Path.GetFullPath(Path.Combine(Root, "apps"));
    string file = Path.GetFullPath(Path.Combine(dir, rel));
    int status = 200; string ctype = "application/vnd.microsoft-tvui+xml"; byte[] body;
    if (rel.Contains("..") || !file.StartsWith(dir, StringComparison.OrdinalIgnoreCase) || !File.Exists(file)) {
      status = 404; ctype = "text/plain"; body = Encoding.ASCII.GetBytes("app not found");
    } else {
      body = File.ReadAllBytes(file);
      if (file.EndsWith(".js", StringComparison.OrdinalIgnoreCase)) ctype = "application/javascript";
    }
    byte[] h = Encoding.ASCII.GetBytes("HTTP/1.1 " + status + (status == 200 ? " OK" : " Not Found") + "\r\nContent-Type: " + ctype + "\r\nContent-Length: " + body.Length + "\r\nConnection: close\r\n\r\n");
    ns.Write(h, 0, h.Length); ns.Write(body, 0, body.Length); ns.Flush();
    Log("APP " + status + " " + path + " -> " + file + " (" + body.Length + " bytes, " + ctype + ")");
  }
  static string SoapResp(string path, string soapAction, out byte[] bin) {
    bin = null;
    string a = soapAction ?? "";
    string SMS = "http://www.microsoft.com/tv2/server/sms";
    if (path.IndexOf("GetGroupGrantedKeys.ashx", StringComparison.OrdinalIgnoreCase) >= 0) {
      // version(4 bits)=1, 5 flag bits=0 (no error), 7 pad bits, ushort 0, ulong 0, uint 0, VLC count 0, VLC count 0
      bin = new byte[18]; bin[0] = 0x10;
      return "[binary GetGroupGrantedKeys v1 response, 18 bytes, no groups]";
    }
    if (path.IndexOf("SiChannelMap.ashx", StringComparison.OrdinalIgnoreCase) >= 0) {
      bin = new byte[14]; bin[0] = 1;
      return "[binary SiChannelMap response, empty slab]";
    }
    if (path.IndexOf("GetRights.ashx", StringComparison.OrdinalIgnoreCase) >= 0) {
      bin = RightsBlob();
      return "[binary GetRights v1 response, " + bin.Length + " bytes, Play rights for " + Channels.Length + " mock channels]";
    }
    if (a.Contains("GetChannelMap")) {
      string cm = ChannelMapXml();
      return Envelope("<GetChannelMapResponse xmlns=\"http://www.microsoft.com/tv2/userstore\"><GetChannelMapResult>" + System.Security.SecurityElement.Escape(cm) + "</GetChannelMapResult></GetChannelMapResponse>");
    }
    if (a.Contains("GetBouquetDefinition"))
      return Envelope("<GetBouquetDefinitionResponse xmlns=\"Microsoft.TV2.MD\"><GetBouquetDefinitionResult>" + Convert.ToBase64String(Bouquet()) + "</GetBouquetDefinitionResult></GetBouquetDefinitionResponse>");
    if (a.Contains("SetDeviceValue"))
      return Envelope("<SetDeviceValueResponse xmlns=\"http://www.microsoft.com/tv2/userstore\"><SetDeviceValueResult>true</SetDeviceValueResult></SetDeviceValueResponse>");
    if (a.Contains("GetMediaDescriptionsType")) {
      string md = MediaDescXml();
      return Envelope("<GetMediaDescriptionsTypeResponse xmlns=\"Microsoft.TV2.MD\"><GetMediaDescriptionsTypeResult>" + System.Security.SecurityElement.Escape(md) + "</GetMediaDescriptionsTypeResult></GetMediaDescriptionsTypeResponse>");
    }
    if (a.Contains("GetListingsInBackground"))
      return Envelope("<GetListingsInBackgroundResponse xmlns=\"Microsoft.TV2.MD\">" + ListingsCatalog() + "</GetListingsInBackgroundResponse>");
    if (a.Contains("GetHeaderXML")) {
      string hp = Path.Combine(Root, "feeds\\Header.xml");
      string hx = File.Exists(hp) ? File.ReadAllText(hp) : "";
      return Envelope("<GetHeaderXML_x0028_Versioned_x0029_Response xmlns=\"Microsoft.TV2.MD\"><GetHeaderXML_x0028_Versioned_x0029_Result>" + hx + "</GetHeaderXML_x0028_Versioned_x0029_Result></GetHeaderXML_x0028_Versioned_x0029_Response>");
    }
    if (a.Contains("GetAllDeviceValues"))
      return Envelope("<GetAllDeviceValuesResponse xmlns=\"http://www.microsoft.com/tv2/userstore\"><GetAllDeviceValuesResult>" + DeviceValuesXml() + "</GetAllDeviceValuesResult></GetAllDeviceValuesResponse>");
    if (a.Contains("GetDeviceValues"))
      return Envelope("<GetDeviceValuesResponse xmlns=\"http://www.microsoft.com/tv2/userstore\"><GetDeviceValuesResult>" + DeviceValuesXml() + "</GetDeviceValuesResult></GetDeviceValuesResponse>");
    if (a.Contains("GetSubSystemMap"))
      return Envelope("<GetSubSystemMap_x0028_Versioned_x0029_Response xmlns=\"Microsoft.TV2.MD\"><GetSubSystemMap_x0028_Versioned_x0029_Result>" +
        "<SubSystem name=\"channelmap\"><SubSystemData xsi:type=\"GenericSubSystemData\"><data>&lt;channelmap version=\"1\"&gt;&lt;/channelmap&gt;</data></SubSystemData></SubSystem>" +
        "</GetSubSystemMap_x0028_Versioned_x0029_Result></GetSubSystemMap_x0028_Versioned_x0029_Response>");
    if (a.Contains("RefreshAVTicket"))
      return Envelope("<RefreshAVTicketResponse xmlns=\"" + SMS + "\"><RefreshAVTicketResult>" +
        "<ID>aaaaaaaa-0000-0000-0000-000000000001</ID><DeviceID>bbbbbbbb-0000-0000-0000-000000000002</DeviceID><AccountID>11111111-2222-3333-4444-555555555555</AccountID>" +
        "<endTime>2030-01-01T00:00:00Z</endTime><clientAVSessionKeyBytes /><serverAVTicketBytes /><signature /><certChain /><grcMembershipTokenBytes />" +
        "</RefreshAVTicketResult><msTillRefresh>3600000</msTillRefresh></RefreshAVTicketResponse>");
    if (a.Contains("RefreshAccountSessionKeys"))
      return Envelope("<RefreshAccountSessionKeysResponse xmlns=\"" + SMS + "\"><RefreshAccountSessionKeysResult /></RefreshAccountSessionKeysResponse>");
    if (a.Contains("GetNotificationDeliveryServices"))
      return Envelope("<GetNotificationDeliveryServicesResponse xmlns=\"Microsoft.IPTV.ClientNotification\"><GetNotificationDeliveryServicesResult />" +
        "<msecPingInterval>60000</msecPingInterval><forgetArray /><holdForgetArrayTime>0</holdForgetArrayTime><broadcastEnabled>false</broadcastEnabled>" +
        "<broadcastAddress>0</broadcastAddress><broadcastPort>0</broadcastPort><broadcastCert /></GetNotificationDeliveryServicesResponse>");
    if (a.Contains("RaiseEvents"))
      return Envelope("<RaiseEventsResponse xmlns=\"http://www.microsoft.com/tv2/server/logging/clientlogger\" />");
    // generic fallback: echo the request's SOAP action as an empty <Action>Response so the reader finds its element
    string act = a.Trim().Trim('"');
    int sl = act.LastIndexOf('/');
    string op = sl >= 0 ? act.Substring(sl + 1) : act;
    string ns = sl >= 0 ? act.Substring(0, sl) : "";
    if (op.Length == 0) return Envelope("");
    op = op.Replace("(", "_x0028_").Replace(")", "_x0029_");
    return Envelope("<" + op + "Response xmlns=\"" + ns + "\" />");
  }
  static string Hex(byte[] b, int off, int n) { var sb = new StringBuilder(); for (int i = 0; i < n; i++) sb.Append(b[off + i].ToString("x2")); return sb.ToString(); }
  static string Printable(byte[] b, int off, int n) { var sb = new StringBuilder(); for (int i = 0; i < n; i++) { byte x = b[off + i]; sb.Append(x >= 32 && x < 127 ? (char)x : (x == 10 || x == 13 ? (char)x : '.')); } return sb.ToString(); }
  static void BE64(byte[] b, int o, ulong v) { for (int i = 7; i >= 0; i--) { b[o + i] = (byte)(v & 0xff); v >>= 8; } }
  static ulong RB64(byte[] b, int o) { ulong v = 0; for (int i = 0; i < 8; i++) v = (v << 8) | b[o + i]; return v; }

  // ---- protected body format (pages) ----
  static byte[] Protect(byte[] plain, byte[] key) {
    MemoryStream outp = new MemoryStream();
    byte[] iv = new byte[16]; new RNGCryptoServiceProvider().GetBytes(iv);
    int pos = 0; int page = 0;
    while (true) {
      int hdr = page == 0 ? 25 : 1;
      int chunk = Math.Min(4096, plain.Length - pos);
      int pad = (16 - chunk % 16) % 16;
      byte[] pg = new byte[hdr + chunk + pad + 16];
      pg[0] = (byte)(0x10 | pad);
      if (page == 0) { Buffer.BlockCopy(iv, 0, pg, 1, 16); BE64(pg, 17, (ulong)DateTime.UtcNow.Ticks); }
      Buffer.BlockCopy(plain, pos, pg, hdr, chunk);
      if (chunk + pad > 0) {
        using (Aes a = Aes.Create()) { a.Mode = CipherMode.CBC; a.Padding = PaddingMode.None; a.Key = key; a.IV = iv;
          using (var e = a.CreateEncryptor()) { byte[] ct = e.TransformFinalBlock(pg, hdr, chunk + pad); Buffer.BlockCopy(ct, 0, pg, hdr, chunk + pad); Buffer.BlockCopy(ct, ct.Length - 16, iv, 0, 16); } }
      }
      byte[] mac = Cmac(key, pg, pg.Length - 16);
      Buffer.BlockCopy(mac, 0, pg, pg.Length - 16, 16);
      outp.Write(pg, 0, pg.Length);
      pos += chunk; page++;
      if (pos >= plain.Length) break;
    }
    return outp.ToArray();
  }
  static byte[] Unprotect(byte[] data, byte[] key, StringBuilder sb) {
    MemoryStream outp = new MemoryStream(); int pos = 0; int page = 0; byte[] iv = new byte[16];
    while (pos < data.Length) {
      int want = page == 0 ? 4137 : 4113;
      int n = Math.Min(want, data.Length - pos);
      int hdr = page == 0 ? 25 : 1;
      byte[] mac = Cmac(key, Sub(data, pos, n - 16), n - 16);
      bool ok = true; for (int i = 0; i < 16; i++) if (mac[i] != data[pos + n - 16 + i]) ok = false;
      int pad = data[pos] & 0xF;
      int plen = n - hdr - 16;
      sb.Append("  [unprotect page " + page + " len=" + n + " ver=" + (data[pos] >> 4) + " pad=" + pad + " mac=" + (ok ? "ok" : "BAD") + "]\r\n");
      if (page == 0) Buffer.BlockCopy(data, pos + 1, iv, 0, 16);
      if (plen > 0) {
        byte[] ct = Sub(data, pos, hdr + plen); byte[] last = Sub(data, pos + hdr + plen - 16, 16);
        using (Aes a = Aes.Create()) { a.Mode = CipherMode.CBC; a.Padding = PaddingMode.None; a.Key = key; a.IV = iv;
          using (var d = a.CreateDecryptor()) { byte[] pt = d.TransformFinalBlock(data, pos + hdr, plen); outp.Write(pt, 0, pt.Length - pad); } }
        iv = last;
      }
      pos += n; page++;
    }
    return outp.ToArray();
  }
  static byte[] Cmac(byte[] key, byte[] m, int n) {
    byte[] L, zero = new byte[16];
    using (Aes a = Aes.Create()) { a.Mode = CipherMode.ECB; a.Padding = PaddingMode.None; a.Key = key; using (var e = a.CreateEncryptor()) L = e.TransformFinalBlock(zero, 0, 16); }
    byte[] K1 = Shift(L), K2 = Shift(K1);
    int blocks = (n + 15) / 16; bool complete = n != 0 && n % 16 == 0; if (blocks == 0) { blocks = 1; complete = false; }
    byte[] X = new byte[16];
    using (Aes a = Aes.Create()) { a.Mode = CipherMode.ECB; a.Padding = PaddingMode.None; a.Key = key;
      using (var e = a.CreateEncryptor()) {
        for (int i = 0; i < blocks - 1; i++) { byte[] Y = new byte[16]; for (int j = 0; j < 16; j++) Y[j] = (byte)(X[j] ^ m[i * 16 + j]); X = e.TransformFinalBlock(Y, 0, 16); }
        int off = (blocks - 1) * 16; byte[] last = new byte[16];
        if (complete) { for (int j = 0; j < 16; j++) last[j] = (byte)(m[off + j] ^ K1[j]); }
        else { int rem = n - off; for (int j = 0; j < rem; j++) last[j] = m[off + j]; last[rem] = 0x80; for (int j = 0; j < 16; j++) last[j] ^= K2[j]; }
        for (int j = 0; j < 16; j++) last[j] ^= X[j];
        return e.TransformFinalBlock(last, 0, 16);
      } }
  }
  static byte[] Shift(byte[] b) { byte[] r = new byte[16]; int carry = b[0] >> 7; for (int i = 0; i < 15; i++) r[i] = (byte)((b[i] << 1) | (b[i + 1] >> 7)); r[15] = (byte)(b[15] << 1); if (carry != 0) r[15] ^= 0x87; return r; }

  static string IssueTicket(string treq, StringBuilder sb, out byte[] aes) {
    aes = null;
    byte[] req = Convert.FromBase64String(treq);
    ulong nonce = RB64(req, 1);
    int certLen = (req[25] << 8) | req[26], sigLen = (req[27] << 8) | req[28];
    sb.Append("  [ticketReq ver=" + req[0] + " nonce=" + nonce + " certLen=" + certLen + " sigLen=" + sigLen + " total=" + req.Length + "]\r\n");
    byte[] plain = new byte[40];
    BE64(plain, 0, nonce);
    BE64(plain, 8, (ulong)DateTime.UtcNow.AddDays(7).Ticks);
    BE64(plain, 16, (ulong)DateTime.UtcNow.AddDays(1).Ticks);
    aes = new byte[16]; new RNGCryptoServiceProvider().GetBytes(aes);
    Buffer.BlockCopy(aes, 0, plain, 24, 16);
    byte[] enc = ClientPub.Encrypt(plain, false);
    byte[] blob = new byte[1 + enc.Length + 128];
    blob[0] = 1; Buffer.BlockCopy(enc, 0, blob, 1, enc.Length);
    byte[] sig = ServerPriv.SignData(blob, 0, 1 + enc.Length, "SHA1");
    Buffer.BlockCopy(sig, 0, blob, 1 + enc.Length, 128);
    byte[] ticket = new byte[32]; new RNGCryptoServiceProvider().GetBytes(ticket);
    lock (Tickets) Tickets[Convert.ToBase64String(ticket)] = aes;
    sb.Append("  [issued ticket: keyblob=" + blob.Length + " bytes, enc=" + enc.Length + ", sig=" + sig.Length + ", aes=" + Hex(aes, 0, 16) + "]\r\n");
    return Convert.ToBase64String(ServerCert) + " " + Convert.ToBase64String(blob) + " " + Convert.ToBase64String(ticket);
  }

  static int FindHeaderEnd(MemoryStream ms) {
    byte[] b = ms.GetBuffer(); int n = (int)ms.Length;
    for (int i = 0; i + 3 < n; i++) if (b[i] == 13 && b[i+1] == 10 && b[i+2] == 13 && b[i+3] == 10) return i;
    return -1;
  }

  static void Client(object o) {
    TcpClient c = (TcpClient)o;
    try {
      NetworkStream ns = c.GetStream();
      ns.ReadTimeout = 15000;
      MemoryStream ms = new MemoryStream();
      byte[] buf = new byte[65536];
      int he = -1;
      while (he < 0) { int r = ns.Read(buf, 0, buf.Length); if (r <= 0) break; ms.Write(buf, 0, r); he = FindHeaderEnd(ms); }
      if (he < 0) { c.Close(); return; }
      string head = Encoding.ASCII.GetString(ms.GetBuffer(), 0, he);
      string[] lines = head.Split(new string[] { "\r\n" }, StringSplitOptions.None);
      int clen = -1; bool chunked = false; string expect = null; string treq = null, ticket = null;
      for (int i = 1; i < lines.Length; i++) {
        string l = lines[i]; int k = l.IndexOf(':'); if (k < 0) continue;
        string name = l.Substring(0, k).Trim().ToLower(); string val = l.Substring(k + 1).Trim();
        if (name == "content-length") clen = int.Parse(val);
        if (name == "transfer-encoding" && val.ToLower().Contains("chunked")) chunked = true;
        if (name == "expect") expect = val;
        if (name == "x-tv2-auth-ticketreq") treq = val;
        if (name == "x-tv2-auth-ticket") ticket = val;
      }
      if (expect != null && expect.ToLower().Contains("100-continue")) {
        byte[] cont = Encoding.ASCII.GetBytes("HTTP/1.1 100 Continue\r\n\r\n"); ns.Write(cont, 0, cont.Length);
      }
      int bodyStart = he + 4;
      if (chunked) {
        while (true) {
          string all = Encoding.ASCII.GetString(ms.GetBuffer(), bodyStart, (int)ms.Length - bodyStart);
          if (all.Contains("\r\n0\r\n\r\n") || all.StartsWith("0\r\n\r\n")) break;
          int r = ns.Read(buf, 0, buf.Length); if (r <= 0) break; ms.Write(buf, 0, r);
        }
      } else if (clen > 0) {
        while ((int)ms.Length - bodyStart < clen) { int r = ns.Read(buf, 0, buf.Length); if (r <= 0) break; ms.Write(buf, 0, r); }
      }
      byte[] allb = ms.GetBuffer(); int total = (int)ms.Length; int blen = total - bodyStart;
      int n = Interlocked.Increment(ref Count);
      var sb = new StringBuilder();
      sb.Append("==== #" + n + " " + DateTime.Now.ToString("HH:mm:ss.fff") + " " + lines[0] + "\r\n");
      foreach (string l in lines) if (!l.StartsWith("x-tv2-auth-ticketreq")) sb.Append("  " + l + "\r\n"); else sb.Append("  x-tv2-auth-ticketReq: (present, " + l.Length + " chars)\r\n");
      sb.Append("  --- body raw bytes: " + blen + " ---\r\n");
      byte[] body = Sub(allb, bodyStart, blen);
      byte[] aes = null;
      if (ticket != null) lock (Tickets) Tickets.TryGetValue(ticket, out aes);
      string plainText = null;
      if (blen > 0 && aes != null) {
        try { byte[] pt = Unprotect(body, aes, sb); plainText = Encoding.UTF8.GetString(pt); sb.Append("  --- decrypted request body (" + pt.Length + " bytes) ---\r\n" + plainText + "\r\n"); }
        catch (Exception ex) { sb.Append("  [unprotect failed: " + ex.Message + "]\r\n  hex: " + Hex(body, 0, Math.Min(blen, 512)) + "\r\n"); }
      } else if (blen > 0) { sb.Append(Printable(body, 0, blen) + "\r\n  hex: " + Hex(body, 0, Math.Min(blen, 1024)) + "\r\n"); }

      string respText; int status = 200; string reason = "OK"; string extra = ""; byte[] rb; byte[] binResp = null;
      string path = lines[0].Split(' ')[1];
      if (path.StartsWith("/listings/", StringComparison.OrdinalIgnoreCase)) { ServeListings(ns, path); return; }
      if (path.StartsWith("/apps/", StringComparison.OrdinalIgnoreCase)) { ServeApp(ns, path); return; }
      if (treq != null && Mode == "auth") {
        byte[] k2; string tr = IssueTicket(treq, sb, out k2);
        extra = "x-tv2-auth-ticketResp: " + tr + "\r\n";
        respText = ""; rb = new byte[0];
      } else {
        byte[] plain;
        string soapAct = null; foreach (string hl in lines) if (hl.ToLower().StartsWith("soapaction:")) soapAct = hl.Substring(11).Trim();
        if (path.Contains("/bootstrap/")) respText = LoginExOk();
        else { respText = SoapResp(path, soapAct, out binResp); }
        plain = binResp ?? Encoding.UTF8.GetBytes(respText);
        if (aes != null && Mode == "auth" && status == 200) { rb = Protect(plain, aes); extra = "x-tv2-auth-body-is-protected: 1\r\n"; }
        else rb = plain;
      }
      string ctype = binResp != null ? "application/octet-stream" : status == 200 && rb.Length > 0 && (plainText != null || path.Contains(".asmx")) ? "text/xml; charset=utf-8" : "text/plain";
      string hdr = "HTTP/1.1 " + status + " " + reason + "\r\nContent-Type: " + ctype + "\r\nContent-Length: " + rb.Length + "\r\nConnection: close\r\n" + extra + "\r\n";
      byte[] hb = Encoding.ASCII.GetBytes(hdr);
      ns.Write(hb, 0, hb.Length); ns.Write(rb, 0, rb.Length); ns.Flush();
      sb.Append("  --- response status " + status + " extra headers: " + extra.Replace("\r\n", " | ") + " body bytes=" + rb.Length + " ---\r\n" + (extra.Contains("body-is-protected") || rb.Length == 0 ? "" : respText + "\r\n"));
      if (extra.Contains("body-is-protected")) sb.Append(respText + "\r\n");
      Log(sb.ToString());
      Thread.Sleep(100);
    } catch (Exception ex) { Log("CLIENT ERROR " + ex.GetType().Name + ": " + ex.Message + " " + ex.StackTrace); }
    finally { try { c.Close(); } catch { } }
  }

  static void Main(string[] args) {
    Root = AppDomain.CurrentDomain.BaseDirectory; LoadLineup();
    LogPath = Path.Combine(Root, "mock-server.log");
    Mode = args.Length > 0 ? args[0] : "auth";
    int port = args.Length > 1 ? int.Parse(args[1]) : 18080;
    File.WriteAllText(LogPath, "");
    try {
      string ad = Path.Combine(Root, "auth");
      ClientPub = LoadBlob(Path.Combine(ad, "client_pub.blob"), false);
      ServerPriv = LoadBlob(Path.Combine(ad, "server_priv.blob"), true);
      ServerCert = File.ReadAllBytes(Path.Combine(ad, "server.cert"));
      // self-test sign/verify
      byte[] t = Encoding.ASCII.GetBytes("selftest"); byte[] s = ServerPriv.SignData(t, "SHA1");
      Log("keys loaded; server self-verify=" + ServerPriv.VerifyData(t, "SHA1", s) + " clientKeyBits=" + ClientPub.KeySize);
    } catch (Exception ex) { Log("KEY LOAD ERROR " + ex); }
    Listener = new TcpListener(IPAddress.Loopback, port);
    Listener.Start();
    Log("=== mock server (auth) started " + DateTime.Now.ToString("HH:mm:ss") + " port=" + port + " mode=" + Mode + " ===");
    string stop = Path.Combine(Root, "mock-stop.flag");
    Thread th = new Thread(() => {
      while (!Stop) { TcpClient c; try { c = Listener.AcceptTcpClient(); } catch { break; } ThreadPool.QueueUserWorkItem(Client, c); }
    });
    th.IsBackground = true; th.Start();
    while (!File.Exists(stop)) Thread.Sleep(200);
    Stop = true; Listener.Stop();
    Thread.Sleep(300);
    Log("=== mock server stopped " + DateTime.Now.ToString("HH:mm:ss") + " requests=" + Count + " ===");
  }
}

// Minimal big integer for CRT parameter derivation (non-negative).
class BigInteger {
  System.Numerics.BigInteger v;
  public BigInteger(byte[] leUnsigned) { byte[] t = new byte[leUnsigned.Length + 1]; Buffer.BlockCopy(leUnsigned, 0, t, 0, leUnsigned.Length); v = new System.Numerics.BigInteger(t); }
  BigInteger(System.Numerics.BigInteger x) { v = x; }
  public static BigInteger operator -(BigInteger a, int b) { return new BigInteger(a.v - b); }
  public static BigInteger operator *(BigInteger a, BigInteger b) { return new BigInteger(a.v * b.v); }
  public static BigInteger operator %(BigInteger a, BigInteger b) { return new BigInteger(a.v % b.v); }
  public BigInteger modInverse(BigInteger m) {
    System.Numerics.BigInteger t = 0, nt = 1, r = m.v, nr = v % m.v;
    while (nr != 0) { var q = r / nr; var tmp = nt; nt = t - q * nt; t = tmp; var tmp2 = nr; nr = r - q * nr; r = tmp2; }
    if (t < 0) t += m.v; return new BigInteger(t);
  }
  public byte[] getBytes() { byte[] b = v.ToByteArray(); int n = b.Length; while (n > 1 && b[n - 1] == 0) n--; byte[] r = new byte[n]; Buffer.BlockCopy(b, 0, r, 0, n); return r; }
}

