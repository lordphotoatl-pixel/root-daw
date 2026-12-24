cmd /c "gh api -H ""Accept: application/octet-stream"" repos/%GITHUB_REPOSITORY%/releases/assets/933473451 > Root-Windows.zip"
Expand-Archive Root-Windows.zip Root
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
  public static IntPtr Find (string title, uint[] pids) { IntPtr f = IntPtr.Zero; EnumWindows ((h, p) => { uint pid; GetWindowThreadProcessId (h, out pid); var s = new StringBuilder (200); GetWindowText (h, s, 200); if (IsWindowVisible (h) && Array.IndexOf (pids, pid) >= 0 && s.ToString() == title) { f = h; return false; } return true; }, IntPtr.Zero); return f; }
  public static string List (uint[] pids) { var o = new List<string>(); EnumWindows ((h, p) => { uint pid; GetWindowThreadProcessId (h, out pid); if (IsWindowVisible (h) && Array.IndexOf (pids, pid) >= 0) { var s = new StringBuilder (200); GetWindowText (h, s, 200); o.Add (s + " " + Where (h)); } return true; }, IntPtr.Zero); return string.Join (" | ", o); }
  public static R Rect (IntPtr h) { R r; GetWindowRect (h, out r); return r; }
  public static string Where (IntPtr h) { var r = Rect (h); return r.l + "," + r.t + " " + (r.r - r.l) + "x" + (r.b - r.t); }
  public static bool Answers (IntPtr h) { IntPtr x; return SendMessageTimeout (h, 0, IntPtr.Zero, IntPtr.Zero, 2, 3000, out x) != IntPtr.Zero; }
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
Settings '<VALUE name="window" val="300 200 1100 700"/>'
Copy-Item tests/check.root song.root
Start-Process Root/Root.exe -ArgumentList "`"$pwd/song.root`""; Start-Sleep 8
Write-Host "RESULT alone: $([U]::List((Pids)))"
$h = [U]::Find('Root', (Pids)); $r = [U]::Rect($h); [U]::Drag($r.l + 330, $r.t + 14, 70, 50)
Write-Host "RESULT by its title bar: now $([U]::Where($h)) answers=$([U]::Answers($h))"
Try-Edges 'Root'; Shot 'edge-1.png'
foreach ($p in 'echo','stomp','kiln','root') { Start-Process Root/Root.exe -ArgumentList "--program=$p"; Start-Sleep 5; Write-Host "RESULT --program=$p while it runs: $((Pids).Count) running: $([U]::List((Pids)))" }
Shot 'edge-2.png'
Get-Process Root | Stop-Process; Start-Sleep 2
Settings '<VALUE name="window" val="60 40 880 480"/><VALUE name="window.Kiln" val="open 940 40 880 480"/><VALUE name="window.Echo" val="open 60 520 880 480"/><VALUE name="window.Stomp" val="open 940 520 880 480"/>'
Start-Process Root/Root.exe -ArgumentList "`"$pwd/song.root`""; Start-Sleep 8
Write-Host "RESULT four: $([U]::List((Pids)))"
$h = [U]::Find('Root', (Pids)); $r = [U]::Rect($h); [U]::Drag($r.r - 3, $r.t + 200, -120, 0)
Write-Host "RESULT four, Root's right edge by -120: $([U]::List((Pids))) answers=$([U]::Answers($h))"
Shot 'edge-3.png'
Start-Sleep 1; Write-Host "RESULT still running: $((Pids).Count)"
gh release upload draft-2 edge-1.png edge-2.png edge-3.png --clobber
