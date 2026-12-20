
using System;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Text;
using System.Threading;

class MrMockServer {
  static string Root, LogPath, Mode;
  static int Count = 0;
  static object L = new object();
  static TcpListener Listener;
  static volatile bool Stop = false;
  static string Base = "http://127.0.0.1:18080";
  static void Log(string s) { lock (L) { File.AppendAllText(LogPath, s + "\r\n"); } }

  static string Envelope(string body) {
    return "<?xml version=\"1.0\" encoding=\"utf-8\"?>" +
      "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\">" +
      "<soap:Body>" + body + "</soap:Body></soap:Envelope>";
  }
  static string Svc(string name, string path) { return "<service name=\"" + name + "\" uri=\"" + Base + path + "\" />"; }
  static string LoginExOk() {
    string svcs = Svc("sms", "/sms/sms.asmx") + Svc("smsPublic", "/sms/sms.asmx") + Svc("mdWS", "/mds/MediaDiscovery.asmx") +
      Svc("ListingsClientDataVirtualDirectory", "/listings/") + Svc("userstorePublicWS", "/userstore/userstore.asmx") +
      Svc("notificationWS", "/notification/notification.asmx") + Svc("upgrade", "/upgrade/") + Svc("clientLoggerWS", "/logger/logger.asmx") +
      Svc("ntp", "/ntp") + Svc("bootstrapWS", "/bootstrap/Bootstrap.asmx") + Svc("epgWS", "/epg/epg.asmx");
    string ci = "<clientInfo accountId=\"11111111-2222-3333-4444-555555555555\" bps=\"100000000\" error=\"0\" avPort=\"0\" HDStreams=\"2\" SDStreams=\"2\" DVREnabled=\"true\" MaxBitrate=\"20000000\" softwareVersion=\"2.6.31312.0\">" +
      "<serviceList>" + svcs + "</serviceList></clientInfo>";
    return Envelope("<LoginExResponse xmlns=\"http://tv2.microsoft.com/bootstrap\">" + ci + "</LoginExResponse>");
  }
  static string Hex(byte[] b, int off, int n) { var sb = new StringBuilder(); for (int i = 0; i < n; i++) sb.Append(b[off + i].ToString("x2")); return sb.ToString(); }
  static string Printable(byte[] b, int off, int n) { var sb = new StringBuilder(); for (int i = 0; i < n; i++) { byte x = b[off + i]; sb.Append(x >= 32 && x < 127 ? (char)x : (x == 10 || x == 13 ? (char)x : '.')); } return sb.ToString(); }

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
      int clen = -1; bool chunked = false; string expect = null;
      for (int i = 1; i < lines.Length; i++) {
        string l = lines[i]; int k = l.IndexOf(':'); if (k < 0) continue;
        string name = l.Substring(0, k).Trim().ToLower(); string val = l.Substring(k + 1).Trim();
        if (name == "content-length") clen = int.Parse(val);
        if (name == "transfer-encoding" && val.ToLower().Contains("chunked")) chunked = true;
        if (name == "expect") expect = val;
      }
      if (expect != null && expect.ToLower().Contains("100-continue")) {
        byte[] cont = Encoding.ASCII.GetBytes("HTTP/1.1 100 Continue\r\n\r\n"); ns.Write(cont, 0, cont.Length);
      }
      int bodyStart = he + 4;
      if (chunked) {
        // read until terminating 0 chunk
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
      sb.Append("==== #" + n + " " + DateTime.Now.ToString("HH:mm:ss.fff") + " from " + c.Client.RemoteEndPoint + "\r\n");
      sb.Append(head + "\r\n");
      sb.Append("  --- body raw bytes: " + blen + " chunked=" + chunked + " content-length=" + clen + " ---\r\n");
      sb.Append(Printable(allb, bodyStart, blen) + "\r\n");
      if (blen > 0) sb.Append("  --- body hex ---\r\n" + Hex(allb, bodyStart, Math.Min(blen, 4096)) + "\r\n");
      string bodyText = Encoding.UTF8.GetString(allb, bodyStart, blen);
      string resp; int status = 200; string reason = "OK"; string extra = "";
      if (Mode == "log") {
        status = 500; reason = "Internal Server Error";
        resp = Envelope("<soap:Fault><faultcode>soap:Server</faultcode><faultstring>mock: logging only</faultstring></soap:Fault>");
      } else {
        if (lines[0].Contains("/bootstrap/")) resp = LoginExOk();
        else { status = 500; reason = "Internal Server Error"; resp = Envelope("<soap:Fault><faultcode>soap:Server</faultcode><faultstring>mock: unhandled path</faultstring></soap:Fault>"); }
      }
      byte[] rb = Encoding.UTF8.GetBytes(resp);
      string hdr = "HTTP/1.1 " + status + " " + reason + "\r\nContent-Type: text/xml; charset=utf-8\r\nContent-Length: " + rb.Length + "\r\nConnection: close\r\n" + extra + "\r\n";
      byte[] hb = Encoding.ASCII.GetBytes(hdr);
      ns.Write(hb, 0, hb.Length); ns.Write(rb, 0, rb.Length); ns.Flush();
      sb.Append("  --- response status " + status + " ---\r\n" + resp + "\r\n");
      Log(sb.ToString());
      Thread.Sleep(200);
    } catch (Exception ex) { Log("CLIENT ERROR " + ex.GetType().Name + ": " + ex.Message); }
    finally { try { c.Close(); } catch { } }
  }

  static void Main(string[] args) {
    Root = AppDomain.CurrentDomain.BaseDirectory;
    LogPath = Path.Combine(Root, "mock-server.log");
    Mode = args.Length > 0 ? args[0] : "log";
    int port = args.Length > 1 ? int.Parse(args[1]) : 18080;
    File.WriteAllText(LogPath, "");
    Listener = new TcpListener(IPAddress.Loopback, port);
    Listener.Start();
    Log("=== mock server (raw tcp) started " + DateTime.Now.ToString("HH:mm:ss") + " port=" + port + " mode=" + Mode + " ===");
    string stop = Path.Combine(Root, "mock-stop.flag");
    Thread t = new Thread(() => {
      while (!Stop) {
        TcpClient c;
        try { c = Listener.AcceptTcpClient(); } catch { break; }
        ThreadPool.QueueUserWorkItem(Client, c);
      }
    });
    t.IsBackground = true; t.Start();
    while (!File.Exists(stop)) Thread.Sleep(200);
    Stop = true; Listener.Stop();
    Thread.Sleep(300);
    Log("=== mock server stopped " + DateTime.Now.ToString("HH:mm:ss") + " requests=" + Count + " ===");
  }
}

