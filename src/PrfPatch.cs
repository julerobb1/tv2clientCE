
using System;
using System.IO;
using System.Text;

class PrfPatch {
  static uint[] T = new uint[256];
  static void Init() { for (uint i = 0; i < 256; i++) { uint c = i; for (int k = 0; k < 8; k++) c = (c & 1) != 0 ? 0xEDB88320u ^ (c >> 1) : c >> 1; T[i] = c; } }
  static uint Crc(byte[] b, int n) { uint c = 0; for (int i = 0; i < n; i++) c = T[(c ^ b[i]) & 0xff] ^ (c >> 8); return c ^ 0xFFFFFFFFu; }
  static void Main(string[] a) {
    Init();
    string path = a[0]; string url = a[1]; bool write = a.Length > 2 && a[2] == "write";
    byte[] b = File.ReadAllBytes(path);
    uint stored = BitConverter.ToUInt32(b, b.Length - 4);
    uint calc = Crc(b, b.Length - 4);
    Console.WriteLine("stored crc {0:x8} calc {1:x8} match={2}", stored, calc, stored == calc);
    int i = 0, found = -1, oldLen = 0;
    while (i < b.Length - 8) {
      uint h = BitConverter.ToUInt32(b, i); if (h == 0) break;
      int len = (int)(h & 0xffffff), g = (int)(h >> 24);
      if (g == 125) { found = i; oldLen = len; Console.WriteLine("LastBootstrapUrl at {0:x} len {1}: {2}", i, len, Encoding.ASCII.GetString(b, i + 4, len)); }
      i += 4 + len;
    }
    int end = i;
    Console.WriteLine("records end {0:x}, padding to {1:x}", end, b.Length - 8);
    if (!write || found < 0) return;
    byte[] u = Encoding.ASCII.GetBytes(url);
    int delta = u.Length - oldLen;
    int newEnd = end + delta;
    int outLen = Math.Max(b.Length, newEnd + 8);
    MemoryStream ms = new MemoryStream();
    ms.Write(b, 0, found);
    uint nh = (uint)(u.Length | (125 << 24)); ms.Write(BitConverter.GetBytes(nh), 0, 4);
    ms.Write(u, 0, u.Length);
    ms.Write(b, found + 4 + oldLen, end - (found + 4 + oldLen));
    byte[] body = ms.ToArray();
    byte[] outb = new byte[outLen];
    Array.Copy(body, outb, body.Length);
    uint c2 = Crc(outb, outb.Length - 4);
    Array.Copy(BitConverter.GetBytes(c2), 0, outb, outb.Length - 4, 4);
    File.WriteAllBytes(path, outb);
    Console.WriteLine("written url {0}, new crc {1:x8}", url, c2);
  }
}

