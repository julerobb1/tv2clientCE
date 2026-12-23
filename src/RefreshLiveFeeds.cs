// RefreshLiveFeeds.exe - downloads Samsung TV Plus US + Pluto TV US lineups and EPG,
// writes feeds\lineup.txt (used by MrMockServer + MrDesktopLauncher) and feeds\epg.json.
// Build: csc.exe /nologo /optimize+ /r:System.Xml.dll /r:System.IO.Compression.dll src\RefreshLiveFeeds.cs
using System;
using System.Collections.Generic;
using System.IO;
using System.IO.Compression;
using System.Net;
using System.Text;
using System.Text.RegularExpressions;
using System.Xml;

static class RefreshLiveFeeds
{
    class Chan { public string Num, Name, Id, Url; }
    class Prog { public DateTime Start, Stop; public string Title; public string Desc = ""; }

    static string Root;
    static string Feeds { get { return Path.Combine(Root, "feeds"); } }

    static void Log(string s) { Console.WriteLine(s); try { File.AppendAllText(Path.Combine(Feeds, "refresh.log"), DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss") + " " + s + "\r\n"); } catch { } }

    static bool Download(string url, string dest)
    {
        try
        {
            ServicePointManager.SecurityProtocol = (SecurityProtocolType)3072 | (SecurityProtocolType)768 | SecurityProtocolType.Tls;
            var req = (HttpWebRequest)WebRequest.Create(url);
            req.UserAgent = "RefreshLiveFeeds/1.0"; req.Timeout = 60000; req.ReadWriteTimeout = 120000;
            using (var resp = req.GetResponse())
            using (var s = resp.GetResponseStream())
            using (var f = File.Create(dest + ".tmp"))
                s.CopyTo(f);
            File.Copy(dest + ".tmp", dest, true);
            File.Delete(dest + ".tmp");
            Log("downloaded " + url + " -> " + Path.GetFileName(dest) + " (" + new FileInfo(dest).Length + " bytes)");
            return true;
        }
        catch (Exception ex) { Log("download failed " + url + ": " + ex.Message + (File.Exists(dest) ? " (using cached copy)" : "")); return File.Exists(dest); }
    }

    static List<Chan> ReadM3u(string path)
    {
        var list = new List<Chan>();
        string[] lines = File.ReadAllLines(path, Encoding.UTF8);
        for (int i = 0; i < lines.Length; i++)
        {
            if (!lines[i].StartsWith("#EXTINF")) continue;
            var a = new Dictionary<string, string>();
            foreach (Match m in Regex.Matches(lines[i], "([\\w-]+)=\"([^\"]*)\"")) a[m.Groups[1].Value] = m.Groups[2].Value;
            string url = "";
            for (int j = i + 1; j < lines.Length; j++) { string t = lines[j].Trim(); if (t.Length > 0 && !t.StartsWith("#")) { url = t; break; } }
            var c = new Chan();
            c.Num = a.ContainsKey("tvg-chno") ? a["tvg-chno"] : "";
            c.Name = a.ContainsKey("tvg-name") ? a["tvg-name"] : "";
            c.Id = a.ContainsKey("tvg-id") ? a["tvg-id"] : (a.ContainsKey("channel-id") ? a["channel-id"] : "");
            c.Url = url;
            if (c.Name.Length > 0 && url.Length > 0) list.Add(c);
        }
        return list;
    }

    static DateTime ParseXmltv(string s)
    {
        s = s.Trim();
        DateTime t = DateTime.ParseExact(s.Substring(0, 14), "yyyyMMddHHmmss", System.Globalization.CultureInfo.InvariantCulture);
        int off = 0;
        if (s.Length >= 20 && (s[15] == '+' || s[15] == '-'))
        {
            off = int.Parse(s.Substring(16, 2)) * 60 + int.Parse(s.Substring(18, 2));
            if (s[15] == '-') off = -off;
        }
        return DateTime.SpecifyKind(t.AddMinutes(-off), DateTimeKind.Utc);
    }

    static Dictionary<string, List<Prog>> ReadEpg(string gz, HashSet<string> want)
    {
        var res = new Dictionary<string, List<Prog>>();
        var settings = new XmlReaderSettings(); settings.DtdProcessing = DtdProcessing.Ignore;
        using (var fs = File.OpenRead(gz))
        using (var gs = new GZipStream(fs, CompressionMode.Decompress))
        using (var xr = XmlReader.Create(gs, settings))
        {
            while (xr.Read())
            {
                if (xr.NodeType != XmlNodeType.Element || xr.Name != "programme") continue;
                string ch = xr.GetAttribute("channel");
                if (ch == null || !want.Contains(ch)) { xr.Skip(); continue; }
                var p = new Prog();
                try { p.Start = ParseXmltv(xr.GetAttribute("start")); p.Stop = ParseXmltv(xr.GetAttribute("stop")); } catch { xr.Skip(); continue; }
                p.Title = "";
                using (var sub = xr.ReadSubtree())
                {
                    while (sub.Read())
                        if (sub.NodeType == XmlNodeType.Element && sub.Name == "title" && p.Title.Length == 0) p.Title = sub.ReadElementContentAsString();
                        else if (sub.NodeType == XmlNodeType.Element && sub.Name == "desc" && p.Desc.Length == 0) p.Desc = sub.ReadElementContentAsString();
                }
                if (p.Title.Length == 0) p.Title = "No Info Available";
                if (!res.ContainsKey(ch)) res[ch] = new List<Prog>();
                res[ch].Add(p);
            }
        }
        foreach (var kv in res) kv.Value.Sort((x, y) => x.Start.CompareTo(y.Start));
        return res;
    }

    static List<Chan> Pick(List<Chan> all, string[] want, int target)
    {
        var picked = new List<Chan>();
        foreach (string w in want)
            foreach (var c in all) if (string.Equals(c.Name, w, StringComparison.OrdinalIgnoreCase) && !picked.Contains(c)) { picked.Add(c); break; }
        foreach (var c in all) { if (picked.Count >= target) break; if (!picked.Contains(c)) picked.Add(c); }
        if (picked.Count > target) picked.RemoveRange(target, picked.Count - target);
        return picked;
    }

    static string Clean(string s) { return (s ?? "").Replace('|', ' ').Replace('~', '-').Replace(';', ',').Replace('\r', ' ').Replace('\n', ' ').Trim(); }
    static string J(string s) { var sb = new StringBuilder("\""); foreach (char c in s ?? "") { if (c == '"' || c == '\\') sb.Append('\\').Append(c); else if (c < 32) sb.Append(' '); else sb.Append(c); } return sb.Append('"').ToString(); }
    static string X(DateTime t) { return t.ToString("yyyyMMddHHmmss") + " +0000"; }

    static int Main(string[] args)
    {
        Root = Path.GetDirectoryName(System.Reflection.Assembly.GetExecutingAssembly().Location);
        Directory.CreateDirectory(Feeds);
        var feeds = new[] {
            new { Prov = "Samsung TV Plus", Tag = "samsungtvplus_us", M3u = "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/samsungtvplus_us.m3u", Epg = "https://i.mjh.nz/SamsungTVPlus/us.xml.gz",
                  Want = new[] { "CBS News 24/7", "NBC News NOW", "ABC News Live", "FOX Weather", "Bloomberg TV+", "Scripps News", "CBC News", "Yahoo Finance", "Cheddar News", "USA Today", "Comedy Dynamics", "The Bob Ross Channel", "FailArmy", "Forensic Files", "Kitchen Nightmares", "Hell's Kitchen", "Top Gear", "This Old House", "Tastemade", "Family Feud" } },
            new { Prov = "Pluto TV", Tag = "plutotv_us", M3u = "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_us.m3u", Epg = "https://i.mjh.nz/PlutoTV/us.xml.gz",
                  Want = new[] { "Pluto TV Movies", "Pluto TV Comedy", "Pluto TV Action", "Pluto TV Drama", "CBS News 24/7", "NBC News NOW", "CNN Headlines", "NewsNation", "Bloomberg TV+", "Forensic Files", "48 Hours", "60 Minutes", "Law & Order", "CSI", "Hell's Kitchen", "Top Gear", "Star Trek", "Classic TV Comedy", "I Love Lucy", "Family Feud Classic" } }
        };
        var lineup = new List<string> { "pos|number|name|tvgid|url|programs|provider" };
        var json = new StringBuilder(); json.Append("{\r\n  \"generated\": " + J(DateTime.UtcNow.ToString("s") + "Z") + ",\r\n  \"channels\": [\r\n");
        int pos = 0, total = 0, first = 1; var usedNums = new HashSet<int>();
        foreach (var f in feeds)
        {
            string m3u = Path.Combine(Feeds, f.Tag + ".m3u"), gz = Path.Combine(Feeds, f.Tag + ".xml.gz");
            bool ok1 = Download(f.M3u, m3u), ok2 = Download(f.Epg, gz);
            if (!ok1) { Log("no playlist for " + f.Prov + ", skipped"); continue; }
            var all = ReadM3u(m3u);
            var pick = Pick(all, f.Want, 20);
            var ids = new HashSet<string>(); foreach (var c in pick) ids.Add(c.Id);
            Dictionary<string, List<Prog>> epg = ok2 ? ReadEpg(gz, ids) : new Dictionary<string, List<Prog>>();
            int n = 0;
            foreach (var c in pick)
            {
                int num; if (!int.TryParse(c.Num, out num) || num <= 0) num = 9000 + pos;
                while (usedNums.Contains(num)) num++;
                usedNums.Add(num);
                pos++; n++;
                List<Prog> ps = epg.ContainsKey(c.Id) ? epg[c.Id] : new List<Prog>();
                var parts = new List<string>();
                foreach (var p in ps) parts.Add(X(p.Start) + "~" + X(p.Stop) + "~" + Clean(p.Title) + "~" + Clean(p.Desc));
                lineup.Add(pos + "|" + num + "|" + Clean(c.Name) + "|" + c.Id + "|" + c.Url + "|" + string.Join(";", parts.ToArray()) + "|" + f.Prov);
                if (first == 0) json.Append(",\r\n"); first = 0;
                json.Append("    { \"pos\": " + pos + ", \"number\": " + num + ", \"name\": " + J(c.Name) + ", \"provider\": " + J(f.Prov) + ", \"tvgId\": " + J(c.Id) + ", \"url\": " + J(c.Url) + ",\r\n      \"programs\": [");
                for (int k = 0; k < ps.Count; k++) json.Append((k > 0 ? "," : "") + "\r\n        { \"start\": " + J(ps[k].Start.ToString("s") + "Z") + ", \"stop\": " + J(ps[k].Stop.ToString("s") + "Z") + ", \"title\": " + J(ps[k].Title) + " }");
                json.Append(ps.Count > 0 ? "\r\n      ] }" : "] }");
            }
            Log(f.Prov + ": " + n + " channels, playlist has " + all.Count);
            total += n;
        }
        json.Append("\r\n  ]\r\n}\r\n");
        if (total == 0) { Log("nothing refreshed; lineup.txt left unchanged"); return 1; }
        string lp = Path.Combine(Feeds, "lineup.txt");
        if (File.Exists(lp)) File.Copy(lp, lp + ".prev", true);
        File.WriteAllLines(lp, lineup.ToArray(), new UTF8Encoding(false));
        File.WriteAllText(Path.Combine(Feeds, "epg.json"), json.ToString(), new UTF8Encoding(false));
        Log("wrote feeds\\lineup.txt and feeds\\epg.json: " + total + " channels");
        return 0;
    }
}
