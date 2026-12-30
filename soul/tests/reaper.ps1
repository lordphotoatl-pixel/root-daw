# Soul inside REAPER, a DAW from another company, in its free evaluation: is the plugin found, does its window open, and is what it sends the track's own sound?
$ErrorActionPreference = 'Stop'
$page = (Invoke-WebRequest https://www.reaper.fm/download.php -UseBasicParsing).Content
$file = [regex]::Match($page, 'files/[\w./]+_x64-install\.exe').Value
if (-not $file) { throw "REAPER's download page looks different" }
Invoke-WebRequest "https://www.reaper.fm/$file" -OutFile reaper-setup.exe
Start-Process ./reaper-setup.exe -ArgumentList '/S', "/D=$pwd\REAPER" -Wait
$test = (Get-ChildItem build -Recurse -Filter SoulTests.exe | Select-Object -First 1).FullName
$settings = "$env:APPDATA\REAPER"
New-Item -ItemType Directory "$settings/Scripts" -Force | Out-Null
Copy-Item "$PSScriptRoot/reaper.lua" "$settings/Scripts/__startup.lua"
$env:SOUL_LINK = "-reaper$PID"; $env:SOUL_RESULT = "$pwd\reaper-result.txt"; $env:SOUL_SONG = "$pwd\reaper-song.wav"
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$said = ''
# This computer has no sound card, so REAPER uses its Dummy Audio.
foreach ($mode in @(4)) {
  Remove-Item $env:SOUL_RESULT -ErrorAction SilentlyContinue
  "[REAPER]`r`nvstpath64=$pwd\package`r`nerrnowarn=1`r`nsplashwnd=0`r`nverchk=0`r`n[audioconfig]`r`nmode=$mode" | Set-Content "$settings/reaper.ini" -Encoding ascii
  $watch = Start-Process $test -ArgumentList '--watch', "--song=$env:SOUL_SONG", '--seconds=45' -PassThru -NoNewWindow -RedirectStandardOutput watch.txt
  $null = $watch.Handle
  Start-Sleep 1
  $daw = Start-Process "$pwd/REAPER/reaper.exe" -ArgumentList '-nosplash', '-new' -PassThru
  $pictured = $false
  while (-not $watch.HasExited) {
    Start-Sleep 1
    $said = Get-Content $env:SOUL_RESULT -Raw -ErrorAction SilentlyContinue
    if ($said -match 'window closed' -and -not $pictured) {
      $pictured = $true; Start-Sleep 1
      $size = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
      $image = New-Object System.Drawing.Bitmap $size.Width, $size.Height
      [System.Drawing.Graphics]::FromImage($image).CopyFromScreen(0, 0, 0, 0, $image.Size)
      $image.Save("$pwd/Soul-in-REAPER.png")
    }
    if ($said -match '(?m)^done') { Start-Sleep 2; break }
    if ($daw.HasExited) { break }
  }
  # The ear may have heard enough before REAPER's script gets to taking the plugin off.
  for ($i = 0; $i -lt 25 -and -not $daw.HasExited -and $said -notmatch '(?m)^done'; ++$i) { Start-Sleep 1; $said = Get-Content $env:SOUL_RESULT -Raw -ErrorAction SilentlyContinue }
  $crashed = $daw.HasExited
  if (-not $pictured) {
    $size = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
    $image = New-Object System.Drawing.Bitmap $size.Width, $size.Height
    [System.Drawing.Graphics]::FromImage($image).CopyFromScreen(0, 0, 0, 0, $image.Size)
    $image.Save("$pwd/Soul-in-REAPER.png")
  }
  if (-not $crashed) { Stop-Process $daw }
  if (-not $watch.HasExited) { $watch.WaitForExit(50000) | Out-Null }
  "Mode ${mode}:"; $said; Get-Content watch.txt
  if ($crashed) { throw "REAPER closed by itself with code $($daw.ExitCode)" }
  if ($watch.HasExited -and $watch.ExitCode -eq 0) { if ($said -notmatch 'removed 0') { throw 'The plugin could not be taken off the track' }; 'Soul works in REAPER'; exit 0 }
}
throw 'Soul was not heard in REAPER'
