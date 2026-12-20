using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography.X509Certificates;
public class SerCert {
  [DllImport("crypt32.dll", SetLastError=true)]
  static extern bool CertSerializeCertificateStoreElement(IntPtr ctx, uint flags, byte[] elem, ref uint len);
  public static void Main(string[] a) {
    var cert = new X509Certificate2(a[0]);
    uint len = 0;
    CertSerializeCertificateStoreElement(cert.Handle, 0, null, ref len);
    byte[] b = new byte[len];
    if (!CertSerializeCertificateStoreElement(cert.Handle, 0, b, ref len)) throw new Exception("serialize failed " + Marshal.GetLastWin32Error());
    File.WriteAllBytes(a[1], b);
    Console.WriteLine("serialized " + len + " bytes, der=" + cert.RawData.Length + " subject=" + cert.Subject);
    // verify it loads back
    var c2 = new X509Certificate2(b);
    Console.WriteLine("reload ok: " + c2.Subject);
  }
}
