$ErrorActionPreference = 'Stop'
$root = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment'
$p = Join-Path $root 'src\MrDesktopLauncher.cs'
$s = [IO.File]::ReadAllText($p)
$nl = [string][char]10
$anchor = '        int vk = Convert.ToInt32(parts[1], 16);'
$ins = @'
        int vk = 0;
        if (!int.TryParse(parts[1], System.Globalization.NumberStyles.HexNumber, System.Globalization.CultureInfo.InvariantCulture, out vk))
        {
            string res = "ok";
            try
            {
                using (System.Net.Sockets.TcpClient tc = new System.Net.Sockets.TcpClient())
                {
                    tc.Connect("127.0.0.1", 5556);
                    System.IO.BinaryWriter bw = new System.IO.BinaryWriter(tc.GetStream());
                    bw.Write("keydown"); bw.Write("key"); bw.Write(parts[1]); bw.Write("__source__"); bw.Write("remote"); bw.Write("<EOM>");
                    bw.Flush();
                    Thread.Sleep(150);
                    bw.Write("keyup"); bw.Write("key"); bw.Write(parts[1]); bw.Write("__source__"); bw.Write("remote"); bw.Write("<EOM>");
                    bw.Flush();
                    Thread.Sleep(150);
                }
            }
            catch (Exception ex) { res = "ERR " + ex.GetType().Name + " " + ex.Message; }
            Log("EVENTINJECT t+" + (DateTime.Now - Started).TotalSeconds.ToString("F1") + "s keydown/keyup key=" + parts[1] + " port=5556 " + res);
            KeyNext++;
            return;
        }

'@
$ins = $ins.Replace([string][char]13 + [char]10, $nl)
$i = $s.IndexOf($anchor); if ($i -lt 0) { throw 'anchor missing' }
$s = $s.Substring(0,$i) + $ins + $s.Substring($i + $anchor.Length)
[IO.File]::WriteAllText($p, $s)
& C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe /nologo /out:MrDesktopLauncher.new.exe /r:System.Windows.Forms.dll src\MrDesktopLauncher.cs
'exit ' + $LASTEXITCODE
