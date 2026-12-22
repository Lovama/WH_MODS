# Teste de um cartão num comando: abre pelo hospedeiro da DLL (primeiro plano, 180 Hz), faz as ações,
# fecha e responde numa linha: fps, quadros lentos, pior quadro, saída, erros no log, e OK/RUIM.
#   powershell -NoProfile -File tools/test/card.ps1 -Tool trim -Files "C:\v\jogo.mp4"
#   ... -Tool "--near 700,400,380 clip" -Files "$env:LOCALAPPDATA\lv-clipboard" -Actions "key:40","key:27"
#   ... -Snap "600,1800"   (grava fotos; elas atrasam quadros, então o fps dessa rodada não vale)
# Ações (como no tooltest.ps1): key:<vk> char:<texto> click:x,y move/down/drag/up:x,y sleep:<ms>.
param([Parameter(Mandatory)][string]$Tool, [string[]]$Files = @(), [string[]]$Actions = @("sleep:1500", "key:27"),
      [string]$Snap = "", [int]$Wait = 1500, [int]$MinFps = 165, [int]$MaxSlow = 8, [string]$Class = "")
[Console]::OutputEncoding = [Text.Encoding]::UTF8
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
$log = "$env:TEMP\lv-convert.log"
$before = if (Test-Path $log) { (Get-Content $log).Count } else { 0 }
# A classe da janela: o Espiar e as opções não são LvConvertTool (sem ela o Esc não chega e o cartão "não fecha").
if (-not $Class) { $Class = if ($Tool -match '--peek') { 'LvPeek' } elseif ($Tool -match '--options') { 'LvConvertOptions' } else { 'LvConvertTool' } }
$out = & "$PSScriptRoot\tooltest.ps1" -Tool $Tool -Files $Files -Dll -Snap $Snap -Class $Class -Wait $Wait -Actions $Actions 2>&1 | Out-String
Stop-Teste
$lines = if (Test-Path $log) { @(Get-Content $log) } else { @() }
$new = if ($lines.Count -gt $before) { $lines[$before..($lines.Count - 1)] } else { @() }
$q = $new | Where-Object { $_ -match 'quadros:' } | Select-Object -Last 1
$err = @($new | Where-Object { $_ -match 'erro|falh|exce|crash|0xc0' })
$exit = if ($out -match 'sa\S*da (-?\d+)') { [int]$Matches[1] } else { -999 }
$fps = 0; $slow = -1; $worst = '?'
# O ritmo típico (a mediana): um cartão parado descansa e conta poucos quadros, e a média viraria o preço da abertura.
if ($q -match 't\S*pico (\d+) fps') { $fps = [int]$Matches[1] }
if ($q -match '(\d+) acima de') { $slow = [int]$Matches[1] }
if ($q -match 'pior ([\d.]+) ms') { $worst = $Matches[1] }
$ok = (($fps -ge $MinFps -and $slow -le $MaxSlow) -or $Snap) -and $exit -eq 0 -and $err.Count -eq 0 -and $out -notmatch 'ainda aberto'
"cartão $Tool · $fps fps · $slow lentos (pior $worst ms) · saída $exit · $($err.Count) erros no log → $(if ($ok) {'OK'} else {'RUIM'})"
if ($out -match 'ainda aberto') { "o cartão não fechou com as ações; foi parado" }
$err | Select-Object -First 5 | ForEach-Object { "  log: $_" }
if ($Snap) { $Snap.Split(',') | ForEach-Object { "  foto: $env:TEMP\lv-snap-$_.png" } }
if (-not $ok -and -not $q) { "  (sem linha 'quadros:'; fim do log:)"; $new | Select-Object -Last 8 | ForEach-Object { "  $_" } }
if (-not $ok) { exit 1 }
