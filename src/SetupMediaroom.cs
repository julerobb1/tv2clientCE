// SetupMediaroom.exe - Self-setup and local RSA key/certificate generator for tv2clientCE.
// Pure .NET Framework 4.x + Win32 crypt32.dll (no OpenSSL, no PowerShell required).
// Build: csc.exe /nologo /optimize+ /out:SetupMediaroom.exe src\SetupMediaroom.cs
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Text;

static class SetupMediaroom
{
    [DllImport("crypt32.dll", SetLastError = true)]
    static extern bool CertSerializeCertificateStoreElement(IntPtr pCertContext, uint dwFlags, byte[] pbElement, ref uint pcbElement);

    static readonly string[] RequiredAuthFiles = {
        "client_priv.blob",
        "client_pub.blob",
        "client.cert",
        "client_x509.der",
        "client_serialized.cert",
        "server_priv.blob",
        "server_pub.blob",
        "server.cert"
    };

    static int Main(string[] args)
    {
        bool force = false;
        bool keysOnly = false;
        bool noFeeds = false;

        foreach (string a in args)
        {
            string l = a.ToLowerInvariant();
            if (l == "--force" || l == "-f") force = true;
            else if (l == "--keys-only") keysOnly = true;
            else if (l == "--no-feeds") noFeeds = true;
            else if (l == "--help" || l == "-h" || l == "/?")
            {
                Console.WriteLine("Usage: SetupMediaroom.exe [--force] [--keys-only] [--no-feeds]");
                Console.WriteLine("  --force      Regenerate local RSA keys/certs even if auth\\ already exists");
                Console.WriteLine("  --keys-only  Only generate missing auth\\ keys/certs and exit");
                Console.WriteLine("  --no-feeds   Skip refreshing live channel lineup and EPG");
                return 0;
            }
        }

        string root = AppDomain.CurrentDomain.BaseDirectory.TrimEnd('\\', '/');
        string authDir = Path.Combine(root, "auth");

        Console.WriteLine("=== Mediaroom Desktop Setup ===");
        Console.WriteLine("Root: " + root);

        // 1. Generate local RSA keys & certificates in auth\
        try
        {
            bool needKeys = force || !AllAuthFilesPresent(authDir);
            if (needKeys)
            {
                Console.WriteLine("[1/4] Generating local 1024-bit RSA keypairs and certificates in auth\\ ...");
                GenerateAllKeys(authDir);
                Console.WriteLine("[OK]  Generated and verified 8 auth files in " + authDir);
            }
            else
            {
                Console.WriteLine("[1/4] Local auth\\ keys already present (use --force to regenerate).");
            }
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine("[FAIL] Key generation failed: " + ex.Message);
            return 1;
        }

        if (keysOnly)
            return 0;

        // 2. Verify required runtime files
        Console.WriteLine("[2/4] Checking runtime files ...");
        string[] requiredFiles = {
            "MrMockServer.exe",
            "MrDesktopLauncher.exe",
            "TV2Engine.dll",
            "coredll.dll",
            "uspce.dll",
            "xdrm.dll",
            "MSCOREE3_5.dll",
            @"bin\tv2clientce.exe",
            @"bin\tv2clientcorece.dll",
            @"drive\Hard Disk\BOOT.PRF",
            @"feeds\Header.xml"
        };
        int missing = 0;
        foreach (string rel in requiredFiles)
        {
            string full = Path.Combine(root, rel);
            if (!File.Exists(full))
            {
                Console.WriteLine("  [MISSING] " + rel);
                missing++;
            }
        }
        if (missing == 0)
            Console.WriteLine("[OK]  All required runtime binaries and assets present.");
        else
            Console.WriteLine("[WARN] " + missing + " runtime file(s) missing.");

        // 3. Check ffmpeg / ffplay
        Console.WriteLine("[3/4] Checking ffmpeg.exe (needed for live video & DVR) ...");
        string ffmpeg = FindTool(root, "ffmpeg.exe");
        string ffplay = FindTool(root, "ffplay.exe");
        if (ffmpeg != null)
            Console.WriteLine("[OK]  ffmpeg.exe: " + ffmpeg);
        else
            Console.WriteLine("[WARN] ffmpeg.exe not found. Live video & DVR require ffmpeg. Install with: winget install Gyan.FFmpeg");
        if (ffplay != null)
            Console.WriteLine("[OK]  ffplay.exe: " + ffplay);

        // 4. Refresh live feeds
        if (!noFeeds)
        {
            string refresher = Path.Combine(root, "RefreshLiveFeeds.exe");
            if (File.Exists(refresher))
            {
                Console.WriteLine("[4/4] Refreshing live feeds (Samsung TV Plus + Pluto TV) ...");
                var psi = new ProcessStartInfo(refresher)
                {
                    WorkingDirectory = root,
                    UseShellExecute = false
                };
                try
                {
                    using (var p = Process.Start(psi))
                    {
                        p.WaitForExit(120000);
                        if (p.ExitCode == 0)
                            Console.WriteLine("[OK]  Live feeds refreshed.");
                        else
                            Console.WriteLine("[WARN] RefreshLiveFeeds.exe exited with code " + p.ExitCode);
                    }
                }
                catch (Exception ex)
                {
                    Console.WriteLine("[WARN] Could not run RefreshLiveFeeds.exe: " + ex.Message);
                }
            }
            else
            {
                Console.WriteLine("[4/4] RefreshLiveFeeds.exe not found; skipping feed refresh.");
            }
        }
        else
        {
            Console.WriteLine("[4/4] Skipping feed refresh (--no-feeds).");
        }

        Console.WriteLine();
        Console.WriteLine("Setup complete. Run Start-Mediaroom-Interactive.bat to launch.");
        return missing == 0 ? 0 : 2;
    }

    static bool AllAuthFilesPresent(string authDir)
    {
        if (!Directory.Exists(authDir)) return false;
        foreach (string f in RequiredAuthFiles)
        {
            string p = Path.Combine(authDir, f);
            if (!File.Exists(p) || new FileInfo(p).Length == 0) return false;
        }
        return true;
    }

    static void GenerateAllKeys(string authDir)
    {
        Directory.CreateDirectory(authDir);

        using (var clientRsa = new RSACryptoServiceProvider(1024))
        using (var serverRsa = new RSACryptoServiceProvider(1024))
        {
            clientRsa.PersistKeyInCsp = false;
            serverRsa.PersistKeyInCsp = false;

            RSAParameters cp = clientRsa.ExportParameters(true);
            RSAParameters sp = serverRsa.ExportParameters(true);

            // Ensure standard 128-byte modulus, 64-byte primes, 3-byte exponent (65537)
            VerifyKeySizes("client", cp);
            VerifyKeySizes("server", sp);

            // Write BCrypt RSA blobs (expected by MrMockServer.exe and TV2Engine.dll)
            File.WriteAllBytes(Path.Combine(authDir, "client_pub.blob"), BuildBCryptRsaBlob(cp, false));
            File.WriteAllBytes(Path.Combine(authDir, "client_priv.blob"), BuildBCryptRsaBlob(cp, true));
            File.WriteAllBytes(Path.Combine(authDir, "server_pub.blob"), BuildBCryptRsaBlob(sp, false));
            File.WriteAllBytes(Path.Combine(authDir, "server_priv.blob"), BuildBCryptRsaBlob(sp, true));

            // Write MRPK 135-byte certs ("MRPK" + 128B modulus + 3B exponent)
            File.WriteAllBytes(Path.Combine(authDir, "client.cert"), BuildMrpkCert(cp));
            File.WriteAllBytes(Path.Combine(authDir, "server.cert"), BuildMrpkCert(sp));

            // Build self-signed DER X.509 v3 client cert and Win32 serialized store element
            byte[] der = BuildSelfSignedX509Der(clientRsa, cp, "Mediaroom Local Client");
            File.WriteAllBytes(Path.Combine(authDir, "client_x509.der"), der);

            byte[] serialized = SerializeCertElement(der);
            File.WriteAllBytes(Path.Combine(authDir, "client_serialized.cert"), serialized);

            // Self-verify: reload serialized cert and test RSA sign/verify + encrypt/decrypt
            var reloaded = new X509Certificate2(serialized);
            if (reloaded.RawData == null || reloaded.RawData.Length != der.Length)
                throw new Exception("Serialized certificate reload mismatch");

            byte[] testMsg = Encoding.UTF8.GetBytes("mediaroom-auth-self-test");
            byte[] sig = clientRsa.SignData(testMsg, new SHA1CryptoServiceProvider());
            if (!clientRsa.VerifyData(testMsg, new SHA1CryptoServiceProvider(), sig))
                throw new Exception("Client RSA-SHA1 sign/verify self-test failed");

            byte[] enc = serverRsa.Encrypt(testMsg, false);
            byte[] dec = serverRsa.Decrypt(enc, false);
            if (Encoding.UTF8.GetString(dec) != "mediaroom-auth-self-test")
                throw new Exception("Server RSA encrypt/decrypt self-test failed");
        }
    }

    static void VerifyKeySizes(string label, RSAParameters p)
    {
        if (p.Modulus == null || p.Modulus.Length != 128)
            throw new Exception(label + " modulus length unexpected: " + (p.Modulus == null ? 0 : p.Modulus.Length));
        if (p.Exponent == null || p.Exponent.Length != 3)
            throw new Exception(label + " exponent length unexpected: " + (p.Exponent == null ? 0 : p.Exponent.Length));
        if (p.P == null || p.P.Length != 64 || p.Q == null || p.Q.Length != 64)
            throw new Exception(label + " prime lengths unexpected");
    }

    // BCRYPT_RSAKEY_BLOB: Magic(4), BitLength(4), cbPublicExp(4), cbModulus(4), cbPrime1(4), cbPrime2(4)
    // followed by big-endian PublicExp, Modulus [, Prime1, Prime2]
    static byte[] BuildBCryptRsaBlob(RSAParameters p, bool includePrivate)
    {
        uint magic = includePrivate ? 0x32415352u : 0x31415352u; // "RSA2" or "RSA1"
        int cbExp = p.Exponent.Length;
        int cbMod = p.Modulus.Length;
        int cbP = includePrivate ? p.P.Length : 0;
        int cbQ = includePrivate ? p.Q.Length : 0;

        byte[] blob = new byte[24 + cbExp + cbMod + cbP + cbQ];
        WriteU32LE(blob, 0, magic);
        WriteU32LE(blob, 4, (uint)(cbMod * 8));
        WriteU32LE(blob, 8, (uint)cbExp);
        WriteU32LE(blob, 12, (uint)cbMod);
        WriteU32LE(blob, 16, (uint)cbP);
        WriteU32LE(blob, 20, (uint)cbQ);

        int o = 24;
        Buffer.BlockCopy(p.Exponent, 0, blob, o, cbExp); o += cbExp;
        Buffer.BlockCopy(p.Modulus, 0, blob, o, cbMod); o += cbMod;
        if (includePrivate)
        {
            Buffer.BlockCopy(p.P, 0, blob, o, cbP); o += cbP;
            Buffer.BlockCopy(p.Q, 0, blob, o, cbQ);
        }
        return blob;
    }

    static byte[] BuildMrpkCert(RSAParameters p)
    {
        byte[] cert = new byte[4 + p.Modulus.Length + p.Exponent.Length];
        cert[0] = (byte)'M'; cert[1] = (byte)'R'; cert[2] = (byte)'P'; cert[3] = (byte)'K';
        Buffer.BlockCopy(p.Modulus, 0, cert, 4, p.Modulus.Length);
        Buffer.BlockCopy(p.Exponent, 0, cert, 4 + p.Modulus.Length, p.Exponent.Length);
        return cert;
    }

    static byte[] SerializeCertElement(byte[] derCert)
    {
        var cert = new X509Certificate2(derCert);
        uint len = 0;
        CertSerializeCertificateStoreElement(cert.Handle, 0, null, ref len);
        if (len == 0)
            throw new Exception("CertSerializeCertificateStoreElement size query failed: " + Marshal.GetLastWin32Error());
        byte[] buf = new byte[len];
        if (!CertSerializeCertificateStoreElement(cert.Handle, 0, buf, ref len))
            throw new Exception("CertSerializeCertificateStoreElement failed: " + Marshal.GetLastWin32Error());
        return buf;
    }

    static void WriteU32LE(byte[] b, int o, uint v)
    {
        b[o] = (byte)(v & 0xFF);
        b[o + 1] = (byte)((v >> 8) & 0xFF);
        b[o + 2] = (byte)((v >> 16) & 0xFF);
        b[o + 3] = (byte)((v >> 24) & 0xFF);
    }

    // ---- Minimal ASN.1 DER encoder for self-signed X.509 v3 certificate ----
    static byte[] BuildSelfSignedX509Der(RSACryptoServiceProvider rsa, RSAParameters p, string cn)
    {
        // Random positive 16-byte serial number
        byte[] serial = new byte[16];
        using (var rng = new RNGCryptoServiceProvider()) rng.GetBytes(serial);
        serial[0] &= 0x7F;
        if (serial[0] == 0) serial[0] = 0x01;

        // sha1WithRSAEncryption (1.2.840.113549.1.1.5)
        byte[] sigAlgId = DerSeq(DerOid(new int[] { 1, 2, 840, 113549, 1, 1, 5 }), DerNull());

        // Name: CN=<cn>
        byte[] name = DerSeq(
            DerSet(
                DerSeq(
                    DerOid(new int[] { 2, 5, 4, 3 }),
                    DerUtf8(cn)
                )
            )
        );

        // Validity: 1 day ago to 10 years from now
        DateTime notBefore = DateTime.UtcNow.AddDays(-1);
        DateTime notAfter = DateTime.UtcNow.AddYears(10);
        byte[] validity = DerSeq(DerUtcTime(notBefore), DerUtcTime(notAfter));

        // SubjectPublicKeyInfo (rsaEncryption: 1.2.840.113549.1.1.1)
        byte[] rsaPubKey = DerSeq(DerInteger(p.Modulus), DerInteger(p.Exponent));
        byte[] spki = DerSeq(
            DerSeq(DerOid(new int[] { 1, 2, 840, 113549, 1, 1, 1 }), DerNull()),
            DerBitString(rsaPubKey)
        );

        // Extensions [3]: KeyUsage (digitalSignature | keyEncipherment) + EKU (clientAuth, serverAuth)
        byte[] keyUsageExt = DerSeq(
            DerOid(new int[] { 2, 5, 29, 15 }),
            DerBool(true),
            DerOctetString(DerBitString(new byte[] { 0xA0 }, 5)) // bits 0 (digitalSignature) and 2 (keyEncipherment)
        );
        byte[] ekuExt = DerSeq(
            DerOid(new int[] { 2, 5, 29, 37 }),
            DerOctetString(
                DerSeq(
                    DerOid(new int[] { 1, 3, 6, 1, 5, 5, 7, 3, 2 }), // clientAuth
                    DerOid(new int[] { 1, 3, 6, 1, 5, 5, 7, 3, 1 })  // serverAuth
                )
            )
        );
        byte[] extensions = DerTag(0xA3, DerSeq(keyUsageExt, ekuExt));

        // TBSCertificate
        byte[] tbs = DerSeq(
            DerTag(0xA0, DerInteger(new byte[] { 0x02 })), // v3
            DerInteger(serial),
            sigAlgId,
            name,
            validity,
            name,
            spki,
            extensions
        );

        byte[] signature = rsa.SignData(tbs, new SHA1CryptoServiceProvider());
        return DerSeq(tbs, sigAlgId, DerBitString(signature));
    }

    static byte[] DerTag(byte tag, byte[] content)
    {
        var ms = new MemoryStream();
        ms.WriteByte(tag);
        WriteDerLength(ms, content.Length);
        ms.Write(content, 0, content.Length);
        return ms.ToArray();
    }

    static void WriteDerLength(MemoryStream ms, int len)
    {
        if (len < 0x80)
        {
            ms.WriteByte((byte)len);
        }
        else if (len <= 0xFF)
        {
            ms.WriteByte(0x81);
            ms.WriteByte((byte)len);
        }
        else
        {
            ms.WriteByte(0x82);
            ms.WriteByte((byte)((len >> 8) & 0xFF));
            ms.WriteByte((byte)(len & 0xFF));
        }
    }

    static byte[] Concat(params byte[][] parts)
    {
        int total = 0;
        foreach (byte[] p in parts) total += p.Length;
        byte[] r = new byte[total];
        int o = 0;
        foreach (byte[] p in parts) { Buffer.BlockCopy(p, 0, r, o, p.Length); o += p.Length; }
        return r;
    }

    static byte[] DerSeq(params byte[][] items) { return DerTag(0x30, Concat(items)); }
    static byte[] DerSet(params byte[][] items) { return DerTag(0x31, Concat(items)); }
    static byte[] DerNull() { return new byte[] { 0x05, 0x00 }; }
    static byte[] DerBool(bool v) { return new byte[] { 0x01, 0x01, v ? (byte)0xFF : (byte)0x00 }; }
    static byte[] DerOctetString(byte[] b) { return DerTag(0x04, b); }
    static byte[] DerUtf8(string s) { return DerTag(0x0C, Encoding.UTF8.GetBytes(s)); }

    static byte[] DerBitString(byte[] b, byte unusedBits = 0)
    {
        byte[] content = new byte[b.Length + 1];
        content[0] = unusedBits;
        Buffer.BlockCopy(b, 0, content, 1, b.Length);
        return DerTag(0x03, content);
    }

    static byte[] DerInteger(byte[] bigEndianUnsigned)
    {
        int start = 0;
        while (start < bigEndianUnsigned.Length - 1 && bigEndianUnsigned[start] == 0) start++;
        int len = bigEndianUnsigned.Length - start;
        bool needZero = (bigEndianUnsigned[start] & 0x80) != 0;
        byte[] content = new byte[len + (needZero ? 1 : 0)];
        if (needZero) content[0] = 0x00;
        Buffer.BlockCopy(bigEndianUnsigned, start, content, needZero ? 1 : 0, len);
        return DerTag(0x02, content);
    }

    static byte[] DerOid(int[] arcs)
    {
        var ms = new MemoryStream();
        ms.WriteByte((byte)(arcs[0] * 40 + arcs[1]));
        for (int i = 2; i < arcs.Length; i++)
        {
            int v = arcs[i];
            var stack = new Stack<byte>();
            stack.Push((byte)(v & 0x7F));
            v >>= 7;
            while (v > 0) { stack.Push((byte)((v & 0x7F) | 0x80)); v >>= 7; }
            while (stack.Count > 0) ms.WriteByte(stack.Pop());
        }
        return DerTag(0x06, ms.ToArray());
    }

    static byte[] DerUtcTime(DateTime utc)
    {
        string s = utc.ToUniversalTime().ToString("yyMMddHHmmss") + "Z";
        return DerTag(0x17, Encoding.ASCII.GetBytes(s));
    }

    static string FindTool(string root, string exe)
    {
        var candidates = new List<string>();
        candidates.Add(Path.Combine(root, @"ffmpeg\" + exe));
        candidates.Add(Path.Combine(root, exe));
        candidates.Add(@"C:\ffmpeg\bin\" + exe);
        candidates.Add(@"C:\Program Files\ffmpeg\bin\" + exe);

        string pathEnv = Environment.GetEnvironmentVariable("PATH") ?? "";
        foreach (string dir in pathEnv.Split(';'))
        {
            if (!string.IsNullOrWhiteSpace(dir))
                candidates.Add(Path.Combine(dir.Trim(), exe));
        }

        string localApp = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
        if (!string.IsNullOrEmpty(localApp))
        {
            candidates.Add(Path.Combine(localApp, @"Microsoft\WinGet\Links\" + exe));
            string pkgRoot = Path.Combine(localApp, @"Microsoft\WinGet\Packages");
            if (Directory.Exists(pkgRoot))
            {
                try
                {
                    foreach (string dir in Directory.GetDirectories(pkgRoot, "*FFmpeg*"))
                        foreach (string f in Directory.GetFiles(dir, exe, SearchOption.AllDirectories))
                            candidates.Add(f);
                }
                catch { }
            }
        }

        foreach (string c in candidates)
        {
            try { if (File.Exists(c)) return c; } catch { }
        }
        return null;
    }
}
