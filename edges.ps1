gh release download draft-2 -p Root-Setup.exe; gh release download v0.5.0 -p Root-Setup.exe -O Root-0.5-Setup.exe
try { Set-DisplayResolution -Width 1920 -Height 1080 -Force } catch {}
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -TypeDefinition @'
using System; using System.Text; using System.Threading; using System.Runtime.InteropServices; using System.Collections.Generic;
public static class U {
  public struct R { public int l, t, r, b; }
  delegate bool E (IntPtr h, IntPtr p);
  [DllImport("user32.dll")] static extern bool EnumWindows (E e, IntPtr p);
  [DllImport("user32.dll")] static extern bool IsWindowVisible (IntPtr h);
  [DllImport("user32.dll")] static extern bool GetWindowRect (IntPtr h, out R r);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText (IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId (IntPtr h, out uint pid);
  [DllImport("user32.dll")] static extern bool SetCursorPos (int x, int y);
  [DllImport("user32.dll")] static extern void mouse_event (uint w, uint x, uint y, uint d, UIntPtr e);
  [DllImport("user32.dll")] static extern IntPtr SendMessageTimeout (IntPtr h, uint m, IntPtr w, IntPtr l, uint f, uint ms, out IntPtr res);
  public static IntPtr Find (string title, uint[] pids) { IntPtr f = IntPtr.Zero; EnumWindows ((h, p) => { uint pid; GetWindowThreadProcessId (h, out pid); var s = new StringBuilder (200); GetWindowText (h, s, 200); if (IsWindowVisible (h) && pids != null && Array.IndexOf (pids, pid) >= 0 && s.ToString() == title) { f = h; return false; } return true; }, IntPtr.Zero); return f; }
  public static string List (uint[] pids) { var o = new List<string>(); EnumWindows ((h, p) => { uint pid; GetWindowThreadProcessId (h, out pid); if (IsWindowVisible (h) && Array.IndexOf (pids, pid) >= 0) { var s = new StringBuilder (200); GetWindowText (h, s, 200); o.Add (s + " " + Where (h)); } return true; }, IntPtr.Zero); return string.Join (" | ", o); }
  public static R Rect (IntPtr h) { R r; GetWindowRect (h, out r); return r; }
  public static string Where (IntPtr h) { var r = Rect (h); return r.l + "," + r.t + " " + (r.r - r.l) + "x" + (r.b - r.t); }
  public static bool Answers (IntPtr h) { IntPtr x; return SendMessageTimeout (h, 0, IntPtr.Zero, IntPtr.Zero, 2, 3000, out x) != IntPtr.Zero; }
  [DllImport("user32.dll")] static extern bool PostMessage (IntPtr h, uint m, IntPtr w, IntPtr l);
  public static void Post (IntPtr h, uint m, int w) { PostMessage (h, m, (IntPtr) w, IntPtr.Zero); }
  public static void Click (int x, int y) { SetCursorPos (x, y); Thread.Sleep (400); mouse_event (2, 0, 0, 0, UIntPtr.Zero); Thread.Sleep (80); mouse_event (4, 0, 0, 0, UIntPtr.Zero); Thread.Sleep (900); }
  public static void Drag (int x, int y, int dx, int dy) { SetCursorPos (x, y); Thread.Sleep (300); mouse_event (2, 0, 0, 0, UIntPtr.Zero); Thread.Sleep (200); for (int i = 1; i <= 15; ++i) { SetCursorPos (x + dx * i / 15, y + dy * i / 15); Thread.Sleep (40); } Thread.Sleep (200); mouse_event (4, 0, 0, 0, UIntPtr.Zero); Thread.Sleep (900); }
}
'@
function Shot($name) { $i = New-Object System.Drawing.Bitmap 1920, 1080; [System.Drawing.Graphics]::FromImage($i).CopyFromScreen(0, 0, 0, 0, $i.Size); $i.Save("$pwd/$name") }
function Pids { [uint32[]]@(Get-Process Root -ErrorAction SilentlyContinue | ForEach-Object Id) }
function Settings($v) { New-Item -ItemType Directory -Force "$env:APPDATA/Root" | Out-Null; Set-Content "$env:APPDATA/Root/Root.settings" ('<?xml version="1.0" encoding="UTF-8"?><PROPERTIES>' + $v + '</PROPERTIES>') }
function Try-Edges($title) {
  foreach ($d in @('bottom right bigger',1,1,120,90), @('bottom right smaller',1,1,-90,-60), @('left',0,2,-40,0), @('right',1,2,60,0), @('top',2,0,0,-20), @('bottom',2,1,0,40), @('top left',0,0,30,20), @('far too small',1,1,-1500,-900)) {
    $h = [U]::Find($title, (Pids)); $r = [U]::Rect($h); $was = [U]::Where($h)
    $x = @(($r.l + 2), ($r.r - 3), [int](($r.l + $r.r) / 2 + 37))[$d[1]]; $y = @(($r.t + 2), ($r.b - 3), [int](($r.t + $r.b) / 2 + 37))[$d[2]]
    [U]::Drag($x, $y, $d[3], $d[4])
    Write-Host "RESULT $title, $($d[0]) by $($d[3]),$($d[4]): $was -> $([U]::Where($h)) answers=$([U]::Answers($h))"
  }
}
function Install($file) { $p = Start-Process "./$file" -ArgumentList '/VERYSILENT','/SUPPRESSMSGBOXES','/CURRENTUSER' -Wait -PassThru; Write-Host "RESULT $file installed with code $($p.ExitCode)" }
function Entry { Get-ChildItem 'HKCU:/Software/Microsoft/Windows/CurrentVersion/Uninstall' | Get-ItemProperty | Where-Object { $_.DisplayName -like 'Root*' } | ForEach-Object { Write-Host "RESULT listed as: $($_.DisplayName) by $($_.Publisher)" } }
$exe = "$env:LOCALAPPDATA/Programs/Root/Root.exe"
Install 'Root-0.5-Setup.exe'; Entry
Settings '<VALUE name="window" val="100 60 1480 880"/><VALUE name="lastFolderTest" val="kept"/>'
New-Item -ItemType Directory song | Out-Null; Copy-Item tests/check.root song/song.root
Start-Process $exe -ArgumentList "`"$pwd/song/song.root`""; Start-Sleep 12
$h = [U]::Find('Root', (Pids)); [U]::Drag(500, 70, 40, 30); Start-Sleep 2; Write-Host "RESULT 0.5 moved to $([U]::Where($h))"
[U]::Post($h, 0x10, 0); Start-Sleep 4; Write-Host "RESULT 0.5 still running: $((Get-Process Root -ErrorAction SilentlyContinue | Measure-Object).Count)"
Install 'Root-Setup.exe'; Entry
Write-Host "RESULT settings kept: $((Get-Content "$env:APPDATA/Root/Root.settings" -Raw) -match 'lastFolderTest')"
Start-Process $exe -ArgumentList "--program=kiln `"$pwd/song/song.root`""; Start-Sleep 14
$h = [U]::Find('Root', (Pids)); Write-Host "RESULT new one opens where 0.5 was: $([U]::Where($h)), version $((Get-Item $exe).VersionInfo.FileVersion), company $((Get-Item $exe).VersionInfo.CompanyName)"
$r = [U]::Rect($h)
[U]::Click($r.l + 335, $r.t + 138); [System.Windows.Forms.SendKeys]::SendWait('Root Bridge'); Start-Sleep 2
[U]::Click($r.l + 320, $r.t + 215); [System.Windows.Forms.SendKeys]::SendWait('{ENTER}'); Start-Sleep 1
Shot 'plugin-1.png'
if ([U]::Find('Root Bridge on Bells', (Pids)) -eq [IntPtr]::Zero) { [U]::Click($r.l + 1074, $r.t + 630); Start-Sleep 4 }
$w = [U]::Find('Root Bridge on Bells', (Pids)); Shot 'plugin-2.png'
Write-Host "RESULT plugin: $([U]::List((Pids)))"
if ($w -ne [IntPtr]::Zero) {
  $o = [U]::Rect($w); [U]::Drag($o.l + 200, $o.t + 20, 60, 40); Write-Host "RESULT plugin window dragged from $($o.l),$($o.t) to $([U]::Where($w))"
  $o = [U]::Rect($w); [U]::Click($o.l + 24, $o.t + 24); Start-Sleep 1; Write-Host "RESULT plugin window after its red button: $([U]::List((Pids)))"
}
foreach ($way in 'light','done','esc','ctrlw','altf4','wm_close','moved') {
  $r = [U]::Rect($h); [U]::Click($r.r - 37, $r.t + 29); Start-Sleep 1
  $d = [U]::Find('Settings', (Pids)); if ($d -eq [IntPtr]::Zero) { Write-Host "RESULT $way : Settings did not open"; Shot "no-$way.png"; continue }
  $o = [U]::Rect($d)
  if ($way -eq 'light') { Shot 'settings-new.png' }
  switch ($way) {
    'light' { [U]::Click($o.l + 20, $o.t + 21) }
    'done' { [U]::Click($o.r - 62, $o.b - 25) }
    'esc' { [System.Windows.Forms.SendKeys]::SendWait('{ESC}') }
    'ctrlw' { [System.Windows.Forms.SendKeys]::SendWait('^w') }
    'altf4' { [System.Windows.Forms.SendKeys]::SendWait('%{F4}') }
    'wm_close' { [U]::Post($d, 0x10, 0) }
    'moved' { [U]::Drag($o.l + 200, $o.t + 20, 80, 60); Write-Host "RESULT Settings dragged from $($o.l),$($o.t) to $([U]::Where($d))"; $o = [U]::Rect($d); [U]::Click($o.l + 20, $o.t + 21) }
  }
  Start-Sleep 1; Write-Host "RESULT $way closes it: $([U]::Find('Settings', (Pids)) -eq [IntPtr]::Zero); running: $((Get-Process Root -ErrorAction SilentlyContinue | Measure-Object).Count)"
}
Get-ChildItem *.png | ForEach-Object { gh release upload draft-2 $_.Name --clobber }
