
using System;
using System.IO;
using System.Net;
using System.Text;
using System.Threading;

class MrMockServer {
  static string Root, LogPath, Mode;
  static int Count = 0;
  static object L = new object();
  static void Log(string s) { lock (L) { File.AppendAllText(LogPath, s + "\r\n"); } }
  static string Base = "http://127.0.0.1:18080";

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
      Svc("ntp", "/ntp") + Svc("bootstrapWS", "/bootstrap/Bootstrap.asmx") + Svc("epgWS", "/epg/epg.asmx") + Svc("xmsWS", "/xms/xms.asmx") +
      Svc("vodCatalogWS", "/vod/vod.asmx") + Svc("searchWS", "/search/search.asmx");
    string ci = "<clientInfo accountId=\"11111111-2222-3333-4444-555555555555\" bps=\"100000000\" error=\"0\" avPort=\"0\" HDStreams=\"2\" SDStreams=\"2\" DVREnabled=\"true\" MaxBitrate=\"20000000\" softwareVersion=\"2.6.31312.0\">" +
      "<serviceList>" + svcs + "</serviceList></clientInfo>";
    return Envelope("<LoginExResponse xmlns=\"http://tv2.microsoft.com/bootstrap\">" + ci + "</LoginExResponse>");
  }

  static void Handle(HttpListenerContext ctx) {
    HttpListenerRequest req = ctx.Request;
    string body;
    using (var ms = new MemoryStream()) { req.InputStream.CopyTo(ms); body = Encoding.UTF8.GetString(ms.ToArray()); }
    int n = Interlocked.Increment(ref Count);
    var sb = new StringBuilder();
    sb.Append("==== #" + n + " " + DateTime.Now.ToString("HH:mm:ss.fff") + " " + req.HttpMethod + " " + req.Url + " from " + req.RemoteEndPoint + "\r\n");
    foreach (string k in req.Headers.AllKeys) sb.Append("  " + k + ": " + req.Headers[k] + "\r\n");
    sb.Append("  --- body (" + body.Length + " chars) ---\r\n" + body + "\r\n");
    string resp = null; int status = 200; string ctype = "text/xml; charset=utf-8";
    string soapAction = req.Headers["SOAPAction"] ?? "";
    if (Mode == "log") {
      status = 500;
      resp = Envelope("<soap:Fault><faultcode>soap:Server</faultcode><faultstring>mock: logging only</faultstring></soap:Fault>");
    } else {
      if (body.Contains("<LoginEx") || soapAction.Contains("LoginEx")) {
        if (body.Contains("LoginEx_PlayReady")) resp = Envelope("<LoginEx_PlayReadyResponse xmlns=\"http://tv2.microsoft.com/bootstrap\">" + LoginExOk().Split(new string[]{"<LoginExResponse xmlns=\"http://tv2.microsoft.com/bootstrap\">"}, StringSplitOptions.None)[1].Split('<')[0] + "</LoginEx_PlayReadyResponse>");
        resp = LoginExOk();
      } else {
        status = 500;
        resp = Envelope("<soap:Fault><faultcode>soap:Server</faultcode><faultstring>mock: unhandled request</faultstring></soap:Fault>");
      }
    }
    sb.Append("  --- response status " + status + " ---\r\n" + resp + "\r\n");
    Log(sb.ToString());
    byte[] rb = Encoding.UTF8.GetBytes(resp);
    ctx.Response.StatusCode = status;
    ctx.Response.ContentType = ctype;
    ctx.Response.ContentLength64 = rb.Length;
    ctx.Response.OutputStream.Write(rb, 0, rb.Length);
    ctx.Response.Close();
  }

  static void Main(string[] args) {
    Root = AppDomain.CurrentDomain.BaseDirectory;
    LogPath = Path.Combine(Root, "mock-server.log");
    Mode = args.Length > 0 ? args[0] : "log";
    string prefix = args.Length > 1 ? args[1] : Base + "/";
    Base = prefix.TrimEnd('/');
    File.WriteAllText(LogPath, "");
    HttpListener l = new HttpListener();
    l.Prefixes.Add(prefix);
    try { l.Start(); } catch (Exception ex) { Log("START FAILED " + ex.GetType().Name + ": " + ex.Message); return; }
    Log("=== mock server started " + DateTime.Now.ToString("HH:mm:ss") + " prefix=" + prefix + " mode=" + Mode + " ===");
    string stop = Path.Combine(Root, "mock-stop.flag");
    Thread t = new Thread(() => {
      while (l.IsListening) {
        HttpListenerContext c;
        try { c = l.GetContext(); } catch { break; }
        try { Handle(c); } catch (Exception ex) { Log("HANDLER ERROR " + ex); }
      }
    });
    t.IsBackground = true; t.Start();
    while (!File.Exists(stop)) Thread.Sleep(200);
    l.Stop();
    Log("=== mock server stopped " + DateTime.Now.ToString("HH:mm:ss") + " requests=" + Count + " ===");
  }
}

