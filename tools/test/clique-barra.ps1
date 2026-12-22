# Reinicia o Explorer e clica num botão da barra logo que ele aparece (a queda
# "ao ligar o PC" de 15/12 se repetia assim). Uma linha por tentativa: quedas novas.
# Uso: powershell -NoProfile -File tools/test/clique-barra.ps1 -ReiniciarExplorer [-Tries 3]
# Mata o Explorer e fecha as pastas abertas: só com o ok do dono. Sem -ReiniciarExplorer ele não faz nada.
param([int]$Tries=1, [switch]$ReiniciarExplorer)
if (-not $ReiniciarExplorer) { "nao comecou: este teste reinicia o Explorer. So com o ok do dono: -ReiniciarExplorer"; exit 1 }
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes,System.Windows.Forms
Add-Type -Namespace R -Name U -MemberDefinition '[DllImport("user32.dll")] public static extern bool SetCursorPos(int x,int y); [DllImport("user32.dll")] public static extern void mouse_event(uint f,uint x,uint y,uint d,UIntPtr e);'
$scr=[System.Windows.Forms.Screen]::PrimaryScreen.Bounds
function Find-Button {
  $A=[System.Windows.Automation.AutomationElement]
  $tray=$A::RootElement.FindFirst('Children',(New-Object System.Windows.Automation.PropertyCondition($A::ClassNameProperty,'Shell_TrayWnd')))
  if (!$tray) { return $null }
  $tray.FindFirst('Descendants',(New-Object System.Windows.Automation.PropertyCondition($A::ClassNameProperty,'Taskbar.TaskListButtonAutomationPeer')))
}
function Count-Crashes($since) {
  @(Get-WinEvent -FilterHashtable @{LogName='Application';Id=1000;StartTime=$since} -ErrorAction SilentlyContinue | ? { $_.Message -match 'Explorer.EXE' }).Count
}
$start=Get-Date
for ($t=0; $t -lt $Tries; $t++) {
  $before=Count-Crashes $start
  Stop-Process -Name explorer -Force
  $t0=Get-Date; $b=$null
  while (((Get-Date)-$t0).TotalSeconds -lt 30 -and !$b) { Start-Sleep -m 300; try { $b=Find-Button } catch {} }
  if (!$b) { "tentativa ${t}: o botão não apareceu em 30 s"; continue }
  $r=$b.Current.BoundingRectangle; $x=[int]($r.X+$r.Width/2); $y=[int]($r.Y+$r.Height/2)
  # passa por cima, aperta, arrasta para fora e solta (não abre nada)
  for ($i=0; $i -lt 12; $i++) {
    [R.U]::SetCursorPos($x,$scr.Bottom-1)|Out-Null; Start-Sleep -m 250; [R.U]::SetCursorPos($x,$y)|Out-Null; Start-Sleep -m 150
    [R.U]::mouse_event(2,0,0,0,[UIntPtr]::Zero); Start-Sleep -m 80
    [R.U]::SetCursorPos([int]($scr.Width/2),[int]($scr.Height/3))|Out-Null; Start-Sleep -m 80
    [R.U]::mouse_event(4,0,0,0,[UIntPtr]::Zero); Start-Sleep -m 700
  }
  Start-Sleep -s 4
  "tentativa ${t}: botão em $x,$y depois de $([int]((Get-Date)-$t0).TotalSeconds) s · quedas novas: $((Count-Crashes $start)-$before)"
}
Stop-Teste
