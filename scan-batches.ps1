$dir = 'C:\Users\juler\Documents\Mediaroom-Desktop-Experiment\batches'
$hits = @{}
foreach ($f in Get-ChildItem $dir -Filter *.bin) {
  $b = [IO.File]::ReadAllBytes($f.FullName); $n = $b.Length; $o = 0
  while ($o + 4 -le $n) {
    $h = [BitConverter]::ToUInt32($b, $o); $op = $h -band 0xff; $sub = $h -shr 8
    if ($op -eq 1) { if ($o + 12 -gt $n) { break }; $ps = [BitConverter]::ToUInt32($b, $o + 8); $o += 12 + $ps; continue }
    if ($op -eq 2 -or $op -eq 5 -or $op -eq 11) { $o += 8; continue }
    if ($op -eq 3) { $o += 16; continue }
    if ($op -eq 4) { $o += 12; continue }
    if ($op -eq 7) {
      if ($o + 12 -gt $n) { break }
      $size = [BitConverter]::ToUInt32($b, $o + 8); $p = $o + 12
      $need = @{18=20; 17=4; 16=4; 21=4; 81=24; 112=24; 119=28; 120=28; 121=32; 122=40; 118=12}[[int]$sub]
      $key = 'sub' + $sub
      if (-not $hits.ContainsKey($key)) { $hits[$key] = @{min=[uint32]::MaxValue; cnt=0; small=0; files=''} }
      $hits[$key].cnt++
      if ($size -lt $hits[$key].min) { $hits[$key].min = $size }
      if ($need -ne $null -and $size -lt $need) { $hits[$key].small++; if ($hits[$key].files.Length -lt 120) { $hits[$key].files += $f.Name + '(' + $size + ') ' } }
      $o = $p + (($size + 3) -band (-bnot 3)); continue
    }
    break
  }
}
$hits.GetEnumerator() | Sort-Object Name | % { '{0} count={1} minSize={2} tooSmall={3} {4}' -f $_.Name, $_.Value.cnt, $_.Value.min, $_.Value.small, $_.Value.files }
