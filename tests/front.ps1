# What a person does with the mouse, for tests: another program is in front, and they start something from it.
# Only a program somebody just used may bring another one to the front, so the tests have to go about it like this.
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -Name Windows -Namespace Once -MemberDefinition @'
[DllImport("user32.dll")] public static extern System.IntPtr GetForegroundWindow();
[DllImport("user32.dll")] public static extern bool SetForegroundWindow(System.IntPtr window);
[DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(System.IntPtr window, out uint process);
[DllImport("user32.dll")] public static extern bool ShowWindow(System.IntPtr window, int how);
[DllImport("user32.dll")] public static extern bool IsIconic(System.IntPtr window);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
[DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint how, System.UIntPtr extra);
[DllImport("user32.dll")] public static extern bool GetWindowRect(System.IntPtr window, out System.Drawing.Rectangle edges);
[StructLayout(LayoutKind.Sequential)] public struct Last { public uint size; public uint time; }
[DllImport("user32.dll")] public static extern bool GetLastInputInfo(ref Last last);
public static double Idle() { var last = new Last(); last.size = 8; GetLastInputInfo(ref last); return unchecked((uint) System.Environment.TickCount - last.time) / 1000.0; }
'@ -ReferencedAssemblies System.Drawing
[Once.Windows]::SetProcessDPIAware() | Out-Null
$cover = New-Object System.Windows.Forms.Form -Property @{ Text = 'Another program'; Width = 700; Height = 400; StartPosition = 'CenterScreen'; BackColor = 'SteelBlue' }

function Wait-Awhile([double] $seconds) { $until = (Get-Date).AddSeconds($seconds); while ((Get-Date) -lt $until) { [System.Windows.Forms.Application]::DoEvents(); Start-Sleep -Milliseconds 30 } }
function Press-Key([byte] $key) { [Once.Windows]::keybd_event($key, 0, 0, [UIntPtr]::Zero); [Once.Windows]::keybd_event($key, 0, 2, [UIntPtr]::Zero) }
function Get-Front { $owner = [uint32] 0; [Once.Windows]::GetWindowThreadProcessId([Once.Windows]::GetForegroundWindow(), [ref] $owner) | Out-Null; $owner }
function Show-Cover {
    if (-not $cover.Visible) { $cover.Show() }
    foreach ($try in 1..5) {
        if ((Get-Front) -eq $PID) { break }
        Press-Key 0x12     # Windows lets a window come to the front after Alt
        [Once.Windows]::SetForegroundWindow($cover.Handle) | Out-Null; Wait-Awhile 0.4
    }
    if ((Get-Front) -ne $PID) { throw "The other program didn't come to the front, so nothing can be tested" }
    Press-Key 0x87         # F24: from here on Windows guards the front again, as after any click or key
    Wait-Awhile 0.3
}
# Starts something once more and looks whether it comes to the front. When a person clicks on something else meanwhile, it tries again.
function Test-ComesUp([int[]] $ids, [scriptblock] $start) {
    foreach ($try in 1..5) {
        Show-Cover
        $second = & $start; $clock = [Diagnostics.Stopwatch]::StartNew(); $seen = @()
        while ($clock.Elapsed.TotalSeconds -lt 20) {
            [System.Windows.Forms.Application]::DoEvents()
            $front = Get-Front
            if ($seen[-1] -ne $front) { $seen += $front }
            if ($ids -contains $front) { return $second }
            if ($second.HasExited -and $front -ne $PID -and $clock.Elapsed.TotalSeconds -gt 3) { break }
            Start-Sleep -Milliseconds 15
        }
        $names = ($seen | ForEach-Object { if ($_ -eq $PID) { 'cover' } else { (Get-Process -Id $_ -ErrorAction SilentlyContinue).ProcessName } }) -join ' > '
        Write-Host "Not in front. What was: $names"
        if (-not ($seen | Where-Object { $_ -ne $PID -and $_ -ne $second.Id -and $_ -ne 0 })) { break }     # nobody clicked, so it's the program's fault
    }
    throw "It didn't come to the front"
}
function Save-Window([IntPtr] $window, [string] $file) {
    # Only that window, and only while it's in front, as the rest of the screen may be somebody's own.
    $owner = [uint32] 0; [Once.Windows]::GetWindowThreadProcessId($window, [ref] $owner) | Out-Null
    if ((Get-Front) -notin $owner, $PID) { Write-Host "No picture for $file, something else is in front"; return }
    $edges = New-Object System.Drawing.Rectangle; [Once.Windows]::GetWindowRect($window, [ref] $edges) | Out-Null
    $wide = $edges.Width - $edges.X; $high = $edges.Height - $edges.Y      # it holds right and bottom there
    if ($wide -le 0 -or $high -le 0) { return }
    $image = New-Object System.Drawing.Bitmap $wide, $high
    [System.Drawing.Graphics]::FromImage($image).CopyFromScreen($edges.X, $edges.Y, 0, 0, $image.Size); $image.Save($file)
}
