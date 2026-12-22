# Fotos da região x 650-1550, y 750-1080 (a barra) a cada ~16 ms enquanto o hoverat move o mouse; score.py mede.
param([string]$Out, [string]$Moves, [int]$Ms = 4800, [string]$Dir = $env:TEMP)
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
New-Item -ItemType Directory -Force "$Dir\$Out" | Out-Null
if (Test-Path "$env:TEMP\lv-thumb-debug.txt") { Remove-Item "$env:TEMP\lv-thumb-debug.txt" }
Add-Type -AssemblyName System.Drawing, System.Windows.Forms
$shots = New-Object System.Collections.ArrayList
$h = Start-Process "$PSScriptRoot\bin\hoverat.exe" -ArgumentList $Moves -PassThru
$t0 = [Environment]::TickCount
"t0 " + ($t0 % 100000)
while ([Environment]::TickCount - $t0 -lt $Ms) { $bmp = New-Object System.Drawing.Bitmap 900, 330; $g = [System.Drawing.Graphics]::FromImage($bmp); $g.CopyFromScreen(650, 750, 0, 0, $bmp.Size); $g.Dispose(); [void]$shots.Add(@([Environment]::TickCount, $bmp)); Start-Sleep -Milliseconds 5 }
$h.WaitForExit(10000) | Out-Null
$i = 0; foreach ($shot in $shots) { $shot[1].Save("$Dir\$Out\$('{0:D3}' -f $i)_$($shot[0]-$t0).png"); $shot[1].Dispose(); $i++ }
"$i fotos"
if (Test-Path "$env:TEMP\lv-thumb-debug.txt") { [IO.File]::ReadAllText("$env:TEMP\lv-thumb-debug.txt", [Text.Encoding]::Unicode) }
"explorer " + (Get-Process explorer).Id
Stop-Teste
