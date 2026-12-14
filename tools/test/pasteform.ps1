# Janela com uma caixa de texto que grava o texto em -Out a cada 150 ms (testar colar).
# Aberta pelo shell elevado ela também é elevada, e o Explorer não pode mandar teclas para ela.
param([string]$Out, [int]$Seconds = 12)
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$f = New-Object System.Windows.Forms.Form
$f.Text = "lv teste colar"; $f.StartPosition = "Manual"; $f.Location = New-Object System.Drawing.Point(500, 300); $f.Size = New-Object System.Drawing.Size(520, 260); $f.TopMost = $true
$t = New-Object System.Windows.Forms.TextBox; $t.Multiline = $true; $t.Dock = "Fill"; $t.Font = New-Object System.Drawing.Font("Segoe UI", 11)
$f.Controls.Add($t)
$timer = New-Object System.Windows.Forms.Timer; $timer.Interval = 150
$start = [Environment]::TickCount
$timer.Add_Tick({ [IO.File]::WriteAllText($Out, $t.Text); if ([Environment]::TickCount - $start -gt $Seconds * 1000) { $f.Close() } })
$f.Add_Shown({ $f.Activate(); $t.Focus() | Out-Null; $timer.Start() })
[System.Windows.Forms.Application]::Run($f)
