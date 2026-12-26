# Takes a picture of the screen, and says which windows and WebView2 processes there are.
param([string]$file)
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$size = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$image = New-Object System.Drawing.Bitmap $size.Width, $size.Height
[System.Drawing.Graphics]::FromImage($image).CopyFromScreen(0, 0, 0, 0, $image.Size)
$image.Save($file)
Get-Process | Where-Object MainWindowTitle | ForEach-Object { "window: $($_.ProcessName) - $($_.MainWindowTitle)" }
Get-CimInstance Win32_Process -Filter "Name = 'msedgewebview2.exe'" | Select-Object -First 1 | ForEach-Object { "webview: $($_.CommandLine)" }
Get-NetTCPConnection -LocalPort 9333 -ErrorAction SilentlyContinue | ForEach-Object { "port 9333: $($_.LocalAddress) $($_.State)" }
