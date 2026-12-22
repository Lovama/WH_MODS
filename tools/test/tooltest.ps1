# Abre um cartão do conversor (com -Dll, pelo hospedeiro da DLL em primeiro plano), manda teclas e cliques
# (-Actions "key:40","char:abc","click:x,y","sleep:300") e mostra o fim do log. -Snap "700,1700" grava fotos.
# Ex.: tools/test/tooltest.ps1 -Tool "--near 700,400,380 clip" -Files @("$env:LOCALAPPDATA\lv-clipboard") -Dll
param([string]$Tool, [string[]]$Files, [string]$Snap = "600", [int]$Wait = 3000, [string[]]$Actions = @("key:27"), [int]$After = 1500, [switch]$Dll, [string]$Class = "LvConvertTool")
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
Add-Type @'
using System; using System.Text; using System.Runtime.InteropServices;
public static class TW {
 public delegate bool EnumProc(IntPtr h, IntPtr l);
 [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc p, IntPtr l);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetClassName(IntPtr h, StringBuilder s, int n);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
 public static IntPtr Find(string cls, uint pid){ IntPtr found=IntPtr.Zero; EnumWindows((h,l)=>{ var sb=new StringBuilder(256); GetClassName(h,sb,256); uint p; GetWindowThreadProcessId(h, out p); if(sb.ToString()==cls && p==pid){found=h; return false;} return true;},IntPtr.Zero); return found; }
}
'@
$exe = "$env:LOCALAPPDATA\Programs\lv-convert\lv-convert.exe"
$log = "$env:TEMP\lv-convert.log"
$before = if (Test-Path $log) { (Get-Content $log).Count } else { 0 }
$env:LVCONVERT_SNAP = $Snap
$args2 = @($Tool) + ($Files | ForEach-Object { '"' + $_ + '"' })
if ($Dll) {
  $list = "$env:TEMP\lv-tooltest-$([Environment]::TickCount).txt"
  [IO.File]::WriteAllText($list, (($Files -join "`r`n") + "`r`n"), [Text.Encoding]::Unicode)
  $p = Start-Process -FilePath "$PSScriptRoot\bin\stagehost.exe" -ArgumentList @("`"$Tool @$list`"", "fg") -PassThru
} else {
  $p = Start-Process -FilePath $exe -ArgumentList $args2 -PassThru
}
$h = [IntPtr]::Zero
for ($i = 0; $i -lt 100 -and $h -eq [IntPtr]::Zero; $i++) { Start-Sleep -Milliseconds 50; $h = [TW]::Find($Class, [uint32]$p.Id) }
"pid $($p.Id) janela $h"
Start-Sleep -Milliseconds $Wait
foreach ($a in $Actions) {
  $parts = $a.Split(':')
  switch ($parts[0]) {
    "key" { [TW]::PostMessage($h, 0x100, [IntPtr][int]$parts[1], [IntPtr]0) | Out-Null }
    "char" { foreach ($c in $parts[1].ToCharArray()) { [TW]::PostMessage($h, 0x102, [IntPtr][int]$c, [IntPtr]0) | Out-Null } }
    "click" { $xy = $parts[1].Split(','); $lp = [IntPtr](([int]$xy[1] -shl 16) -bor ([int]$xy[0] -band 0xFFFF)); [TW]::PostMessage($h, 0x200, [IntPtr]0, $lp) | Out-Null; [TW]::PostMessage($h, 0x201, [IntPtr]1, $lp) | Out-Null; Start-Sleep -Milliseconds 40; [TW]::PostMessage($h, 0x202, [IntPtr]0, $lp) | Out-Null }
    "sleep" { Start-Sleep -Milliseconds ([int]$parts[1]) }
    "move" { $xy = $parts[1].Split(','); $lp = [IntPtr](([int]$xy[1] -shl 16) -bor ([int]$xy[0] -band 0xFFFF)); [TW]::PostMessage($h, 0x200, [IntPtr]0, $lp) | Out-Null }
    "down" { $xy = $parts[1].Split(','); $lp = [IntPtr](([int]$xy[1] -shl 16) -bor ([int]$xy[0] -band 0xFFFF)); [TW]::PostMessage($h, 0x200, [IntPtr]0, $lp) | Out-Null; [TW]::PostMessage($h, 0x201, [IntPtr]1, $lp) | Out-Null }
    "drag" { $xy = $parts[1].Split(','); $lp = [IntPtr](([int]$xy[1] -shl 16) -bor ([int]$xy[0] -band 0xFFFF)); [TW]::PostMessage($h, 0x200, [IntPtr]1, $lp) | Out-Null }
    "up" { $xy = $parts[1].Split(','); $lp = [IntPtr](([int]$xy[1] -shl 16) -bor ([int]$xy[0] -band 0xFFFF)); [TW]::PostMessage($h, 0x202, [IntPtr]0, $lp) | Out-Null }
  }
  Start-Sleep -Milliseconds 120
}
if (-not $p.WaitForExit($After + 8000)) { "ainda aberto: parando $($p.Id)"; Stop-Process -Id $p.Id -Force }
"saída $($p.ExitCode)"
$lines = Get-Content $log
$lines[$before..($lines.Count - 1)] | Select-Object -Last 25
Stop-Teste
