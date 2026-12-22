# O que cada janela do Explorer deixa para trás, sem tomar a tela: abre pastas no Explorer principal, minimizadas, leva cada
# uma para fora do monitor (-4200, 200), espera desenhar, fecha e mede memória, memória de vídeo e alças.
#   powershell -NoProfile -File tools/test/janelas-fundo.ps1 [-N 10] [-Folder "shell:MyComputerFolder"] [-W 1200 -H 700]
# Não usa o mouse nem o teclado, mas cada janela pega a frente por ~0,3 s (devolvida logo): só começa com o PC parado há 1 min
# e para sozinho se alguém voltar. A versão com janelas à vista (Win+E) é o janelas.py.
# Medido em 21/12 (P-033), por janela: pasta comum +4,5 MB de vídeo e ~85 alças; Início +8,8 MB; Painel de Controle zero.
param([int]$N = 10, [string]$Folder = "$env:LOCALAPPDATA\lv-amostras", [int]$W = 1200, [int]$H = 700)
[Console]::OutputEncoding = [Text.Encoding]::UTF8
Add-Type @"
using System; using System.Runtime.InteropServices; using System.Text;
public static class JF {
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll")] public static extern IntPtr GetShellWindow();
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint p);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
 [DllImport("user32.dll")] public static extern void SwitchToThisWindow(IntPtr h, bool alt);
 [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr a, int x, int y, int w, int c, uint f);
 [StructLayout(LayoutKind.Sequential)] struct WP { public int len, flags, show, mx, my, Mx, My, l, t, r, b; }
 [DllImport("user32.dll")] static extern bool GetWindowPlacement(IntPtr h, ref WP p);
 [DllImport("user32.dll")] static extern bool SetWindowPlacement(IntPtr h, ref WP p);
 public static void Away(IntPtr h, int w, int c) {
  var p = new WP(); p.len = 44; GetWindowPlacement(h, ref p); p.show = 4; p.flags = 0;
  p.l = -4200; p.t = 200; p.r = p.l + w; p.b = p.t + c; SetWindowPlacement(h, ref p); SetWindowPos(h, IntPtr.Zero, p.l, p.t, w, c, 0x14);
 }
 [StructLayout(LayoutKind.Sequential)] struct LI { public uint cb, t; }
 [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref LI l);
 [DllImport("kernel32.dll")] static extern uint GetTickCount();
 public static double Idle() { var l = new LI(); l.cb = 8; GetLastInputInfo(ref l); return (GetTickCount() - l.t) / 1000.0; }
}
"@
if ([JF]::Idle() -lt 60 -and -not $env:LV_TESTE_JA) { 'janelas-fundo: o PC está em uso; tente com ele parado há 1 min'; exit 1 }
$shell = 0; [JF]::GetWindowThreadProcessId([JF]::GetShellWindow(), [ref]$shell) | Out-Null
$sh = New-Object -ComObject Shell.Application
$app = $sh.Windows().Item([uint32]8).Document.Application  # A área de trabalho: o ShellExecute dela roda no Explorer principal.
function Measure-Explorer {
  $p = Get-Process -Id $shell
  $v = (Get-Counter '\GPU Process Memory(pid_*)\Dedicated Usage' -ErrorAction SilentlyContinue).CounterSamples | Where-Object { $_.InstanceName -like "pid_${shell}_*" }
  [pscustomobject]@{ ram = $p.PrivateMemorySize64 / 1MB; vram = ($v | Measure-Object CookedValue -Sum).Sum / 1MB; handles = $p.HandleCount; threads = $p.Threads.Count }
}
$front = [JF]::GetForegroundWindow(); $a = Measure-Explorer; $done = 0
for ($i = 1; $i -le $N; $i++) {
  if ([JF]::Idle() -lt 60 -and -not $env:LV_TESTE_JA) { "parei na janela ${i}: alguém voltou ao PC"; break }
  $before = @($sh.Windows() | ForEach-Object { $_.HWND })
  $app.ShellExecute($Folder, '', '', 'explore', 7)
  $new = $null
  for ($t = 0; $t -lt 60 -and -not $new; $t++) { Start-Sleep -Milliseconds 100; $new = $sh.Windows() | Where-Object { $before -notcontains $_.HWND } | Select-Object -First 1 }
  if (-not $new) { "a janela $i não abriu: a conta não vale"; break }
  $hwnd = [IntPtr]$new.HWND; Start-Sleep -Milliseconds 300
  [JF]::Away($hwnd, $W, $H); [JF]::SwitchToThisWindow($front, $true); Start-Sleep -Milliseconds 1700
  [JF]::PostMessage($hwnd, 0x10, [IntPtr]::Zero, [IntPtr]::Zero) | Out-Null; $done++
  Start-Sleep -Milliseconds 700
}
Start-Sleep 5
if (-not $done) { exit 1 }
$b = Measure-Explorer
"antes  {0:N0} MB, {1:N0} MB de vídeo, {2} alças, {3} linhas" -f $a.ram, $a.vram, $a.handles, $a.threads
"depois {0:N0} MB, {1:N0} MB de vídeo, {2} alças, {3} linhas" -f $b.ram, $b.vram, $b.handles, $b.threads
"por janela ({0}): {1:+0.0;-0.0} MB, {2:+0.0;-0.0} MB de vídeo, {3:+0;-0} alças, {4:+0.0;-0.0;0} linhas" -f $done, (($b.ram - $a.ram) / $done), (($b.vram - $a.vram) / $done), (($b.handles - $a.handles) / $done), (($b.threads - $a.threads) / $done)
