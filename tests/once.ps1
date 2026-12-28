# Starts Root twice in every way a person might, and looks at what's open afterwards.
# It can run on a computer somebody uses: it stops if Root is open, and puts their settings back.
param([string] $exe, [string] $song, [string] $pictures)
$ErrorActionPreference = 'Stop'
$exe = (Resolve-Path $exe).Path; $song = (Resolve-Path $song).Path
New-Item -ItemType Directory -Force $pictures | Out-Null
$settings = "$env:APPDATA/Root/Root.settings"
. "$PSScriptRoot/front.ps1"

function Get-Roots { @(Get-CimInstance Win32_Process -Filter "Name='Root.exe'" | Where-Object { $_.CommandLine -notmatch '--(scan|host)-plugin' }) }
function Wait-For([string] $what, [scriptblock] $done, [int] $seconds = 25) {
    $until = (Get-Date).AddSeconds($seconds)
    while (-not (& $done)) {
        if ((Get-Date) -gt $until) { Save-Picture 'failed'; throw "Not so after $seconds seconds: $what. Open: $((Get-Roots | ForEach-Object { "$($_.ProcessId) $($_.CommandLine)" }) -join '; ')" }
        Wait-Awhile 0.2
    }
    Write-Host "Yes: $what"
}
function Save-Picture([string] $name) { $open = @(Get-Roots); if ($open) { Save-Window (Get-Window $open[-1].ProcessId) "$pictures/$name.png" } }
function Get-Window([int] $id) { (Get-Process -Id $id).MainWindowHandle }
function Start-Root([string[]] $with) {
    Show-Cover
    if ($with) { Start-Process $exe -ArgumentList $with -PassThru } else { Start-Process $exe -PassThru }
}
function Close-All {
    Get-Roots | Where-Object { $_.ExecutablePath -eq $exe } | ForEach-Object { Stop-Process -Id $_.ProcessId -Force }
    Wait-For 'every Root is closed' { (Get-Roots).Count -eq 0 }
}

if ((Get-Roots).Count -ne 0) { throw 'Root is open. Close it first' }
$theirs = if (Test-Path $settings) { [IO.File]::ReadAllBytes($settings) }
try {
if ($theirs) { Remove-Item $settings }
$first = Start-Root
Wait-For 'the first Root has a window' { (Get-Window $first.Id) -ne 0 }
$window = Get-Window $first.Id
Wait-Awhile 3

# Another program in front, as when somebody has forgotten that Root is open.
Show-Cover
Save-Picture '1-another-program-in-front'
$second = Test-ComesUp $first.Id { Start-Process $exe -PassThru }
Write-Host 'Yes: the first one is in front'
Wait-For 'the second Root closed by itself' { $second.HasExited }
if ((Get-Roots).Count -ne 1) { throw 'There is more than one Root' }
Save-Picture '2-started-again'

[Once.Windows]::ShowWindow($window, 6) | Out-Null
Wait-For 'it is put away' { [Once.Windows]::IsIconic($window) }
$second = Test-ComesUp $first.Id { [Once.Windows]::ShowWindow($window, 6) | Out-Null; Show-Cover; Start-Process $exe -PassThru }
Write-Host 'Yes: it came to the front from being put away'
Wait-For 'the second Root closed by itself' { $second.HasExited }
Wait-For 'the first one came back up' { -not [Once.Windows]::IsIconic($window) }

# The launcher opens each program like this, and a song by its path.
Copy-Item $song "$pictures/once.root"
$second = Start-Root "`"$pictures/once.root`""
Wait-For 'the one with a song closed by itself' { $second.HasExited }
Wait-Awhile 3
foreach ($program in 'kiln', 'echo', 'stomp', 'root') {
    foreach ($time in 1, 2) {
        $second = Start-Root "--program=$program"
        Wait-For "$program, time $time, closed by itself" { $second.HasExited }
    }
    Wait-Awhile 1
    if ((Get-Roots).Count -ne 1 -or -not (Get-Process -Id $first.Id)) { throw "$program opened another Root" }
    Save-Picture "3-$program-started-twice"
}
Close-All

# Two at once, as with a double click too many.
Show-Cover
$pair = (Start-Process $exe -PassThru), (Start-Process $exe -PassThru)
Wait-For 'one of two started together closed by itself' { @($pair | Where-Object { $_.HasExited }).Count -eq 1 }
Wait-Awhile 3
if ((Get-Roots).Count -ne 1) { throw 'Two started together did not leave one' }
$left = $pair | Where-Object { -not $_.HasExited }
Wait-For 'the other has a window' { (Get-Window $left.Id) -ne 0 }

# Closed, and started again before it's gone.
$left.Refresh(); $left.CloseMainWindow() | Out-Null
$next = Start-Process $exe -PassThru
Wait-For 'the closed one is gone' { $left.HasExited }
Wait-Awhile 5
if ($next.HasExited) {
    # The new one may have been quicker than the click on close. Then the old one was still open, and that's right too, but it has to say so.
    Save-Picture 'failed'; throw 'Closing Root and starting it again left nothing open'
}
Write-Host 'Yes: closing it and starting it again opens it again'
Close-All

# Switched off.
Set-Content $settings '<?xml version="1.0" encoding="UTF-8"?><PROPERTIES><VALUE name="openOnce" val="0"/></PROPERTIES>'
$one = Start-Root "`"$pictures/once.root`""
Wait-For 'the first Root has a window' { (Get-Window $one.Id) -ne 0 }
Wait-Awhile 3
$two = Start-Root "`"$pictures/once.root`""
Wait-For 'a second Root has a window too, with the setting off' { (Get-Window $two.Id) -ne 0 }
Wait-Awhile 4
if ($one.HasExited -or $two.HasExited) { throw 'One of them closed, with the setting off' }
Save-Picture '4-setting-off-same-song'
Stop-Process -Id $two.Id -Force
# Switched on again while one is open: the open one answers.
Wait-Awhile 1
Set-Content $settings '<?xml version="1.0" encoding="UTF-8"?><PROPERTIES><VALUE name="openOnce" val="1"/></PROPERTIES>'
$two = Start-Root
Wait-For 'with the setting on again, the second one closed by itself' { $two.HasExited }
Write-Host 'Root opens only once'
}
finally {
    Get-Roots | Where-Object { $_.ExecutablePath -eq $exe } | ForEach-Object { Stop-Process -Id $_.ProcessId -Force }
    Wait-Awhile 1
    $cover.Close()
    if ($theirs) { [IO.File]::WriteAllBytes($settings, $theirs) } elseif (Test-Path $settings) { Remove-Item $settings }
}
