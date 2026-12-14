# Acha a janela de uma classe e mostra o retângulo, ou manda uma tecla (-Do key -Key 27) ou um clique.
param([string]$Class = "LvConvertOptions", [string]$Do = "info", [int]$X = 0, [int]$Y = 0, [int]$Key = 0)
Add-Type @'
using System; using System.Text; using System.Runtime.InteropServices; using System.Collections.Generic;
public static class WM {
 public delegate bool EnumProc(IntPtr h, IntPtr l);
 [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc p, IntPtr l);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetClassName(IntPtr h, StringBuilder s, int n);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
 public struct RECT { public int L,T,R,B; }
 public static IntPtr Find(string cls){ IntPtr found=IntPtr.Zero; EnumWindows((h,l)=>{ var sb=new StringBuilder(256); GetClassName(h,sb,256); if(sb.ToString()==cls){found=h; return false;} return true;},IntPtr.Zero); return found; }
}
'@
$h = [WM]::Find($Class)
if ($h -eq [IntPtr]::Zero) { "sem janela $Class"; exit 1 }
switch ($Do) {
  "info" { $r = New-Object WM+RECT; [WM]::GetWindowRect($h, [ref]$r) | Out-Null; "h=$h fg=$([WM]::GetForegroundWindow() -eq $h) rect=$($r.L),$($r.T),$($r.R),$($r.B)" }
  "key"  { [WM]::PostMessage($h, 0x100, [IntPtr]$Key, [IntPtr]0) | Out-Null; "key $Key" }
  "click" { $lp = [IntPtr](($Y -shl 16) -bor ($X -band 0xFFFF)); [WM]::PostMessage($h, 0x200, [IntPtr]0, $lp) | Out-Null; [WM]::PostMessage($h, 0x201, [IntPtr]1, $lp) | Out-Null; Start-Sleep -Milliseconds 30; [WM]::PostMessage($h, 0x202, [IntPtr]0, $lp) | Out-Null; "click $X,$Y" }
}
