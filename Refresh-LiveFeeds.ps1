# Refresh the cached Samsung TV Plus US lineup + EPG used by MrMockServer and live playback.
# Usage: powershell -ExecutionPolicy Bypass -File Refresh-LiveFeeds.ps1
$d = Join-Path $PSScriptRoot 'feeds'
New-Item -ItemType Directory $d -Force | Out-Null
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
$m3u = Join-Path $d 'samsungtvplus_us.m3u'; $gz = Join-Path $d 'samsungtvplus_us.xml.gz'
Invoke-WebRequest -UseBasicParsing -Uri 'https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/samsungtvplus_us.m3u' -OutFile $m3u
Invoke-WebRequest -UseBasicParsing -Uri 'https://i.mjh.nz/SamsungTVPlus/us.xml.gz' -OutFile $gz
$lines = Get-Content $m3u -Encoding UTF8; $chs = @{}
for ($i = 0; $i -lt $lines.Count; $i++) { if ($lines[$i].StartsWith('#EXTINF')) { $a = @{}; [regex]::Matches($lines[$i], '([\w-]+)="([^"]*)"') | % { $a[$_.Groups[1].Value] = $_.Groups[2].Value }; $chs[$a['tvg-name']] = @{ num = $a['tvg-chno']; name = $a['tvg-name']; id = $a['tvg-id']; url = $lines[$i+1].Trim() } } }
$want = 'CBS News 24/7','NBC News NOW','ABC News Live','FOX Weather','Bloomberg TV+','Scripps News','CBC News','Yahoo Finance','Cheddar News','USA Today','Comedy Dynamics','The Bob Ross Channel','FailArmy','Forensic Files','Kitchen Nightmares',"Hell's Kitchen",'Top Gear','This Old House','Tastemade','Family Feud'
$fs = [IO.File]::OpenRead($gz); $gs = New-Object IO.Compression.GzipStream($fs, [IO.Compression.CompressionMode]::Decompress); $sr = New-Object IO.StreamReader($gs); [xml]$x = $sr.ReadToEnd(); $sr.Close()
$out = @('pos|number|name|tvgid|url|programs'); $pos = 0
foreach ($w in $want) { if (-not $chs.ContainsKey($w)) { continue }; $pos++; $c = $chs[$w]; $ps = @(); foreach ($p in $x.tv.programme) { if ($p.channel -eq $c.id) { $t = $p.title; if ($t -is [System.Xml.XmlElement]) { $t = $t.InnerText }; $ps += ($p.start + '~' + $p.stop + '~' + (([string]$t) -replace '[|~\r\n]', ' ')) } }; $out += ($pos.ToString() + '|' + $c.num + '|' + $c.name + '|' + $c.id + '|' + $c.url + '|' + ($ps -join ';')) }
$out | Set-Content (Join-Path $d 'lineup.txt') -Encoding UTF8
Write-Host ("lineup.txt refreshed: " + ($out.Count - 1) + " channels")
