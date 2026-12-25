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
Settings '<VALUE name="window" val="300 200 1100 700"/>'
Copy-Item tests/check.root song.root
Start-Process Root/Root.exe -ArgumentList "`"$pwd/song.root`""; Start-Sleep 8
Write-Host "RESULT alone: $([U]::List((Pids)))"
$h = [U]::Find('Root', (Pids)); $r = [U]::Rect($h)
foreach ($way in 'x','sc_close','wm_close','esc','twice','altf4') {
  $d = [U]::Find('Settings', (Pids)); if ($d -eq [IntPtr]::Zero) { [U]::Click($r.r - 28, $r.t + 27); Start-Sleep 1; $d = [U]::Find('Settings', (Pids)) }
  if ($d -eq [IntPtr]::Zero) { Shot 'settings.png'; Write-Host 'RESULT Settings did not open'; break }
  $o = [U]::Rect($d)
  if ($way -eq 'x') { Shot 'settings.png' }
  $before = [U]::List((Pids))
  switch ($way) {
    'esc' { [System.Windows.Forms.SendKeys]::SendWait('{ESC}') }
    'altf4' { [System.Windows.Forms.SendKeys]::SendWait('%{F4}') }
    'x' { [U]::Click($o.r - 24, $o.t + 14) }
    'wm_close' { [U]::Post($d, 0x10, 0) }
    'sc_close' { [U]::Post($d, 0x112, 0xf060) }
    'twice' { [U]::Click($o.l + 250, $o.t + 14); [System.Windows.Forms.SendKeys]::SendWait('{ESC}') }
  }
  Start-Sleep 1; Write-Host "RESULT $way : $before => $([U]::List((Pids)))"
}
gh release upload draft-2 settings.png --clobber
