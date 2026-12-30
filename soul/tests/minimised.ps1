# Says whether a program's window is down on the taskbar, and whether it's the one in front.
param([int]$id)
Add-Type -Namespace Win -Name Api -MemberDefinition '[DllImport("user32.dll")] public static extern bool IsIconic(IntPtr w); [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();'
$w = (Get-Process -Id $id).MainWindowHandle
"minimised=$([Win.Api]::IsIconic($w)) front=$([Win.Api]::GetForegroundWindow() -eq $w)"
