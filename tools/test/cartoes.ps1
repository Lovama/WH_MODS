# Todos os cartões do conversor, um depois do outro, pelo hospedeiro da DLL (um erro aqui não derruba o Explorer).
# Uma linha por cartão (a do card.ps1) e um resumo. Rodar depois de mexer na base comum (ui.inc, vidro, texto)
# ou antes de uma release:   powershell -NoProfile -File tools/test/cartoes.ps1 [-Only peek,trim]
# As amostras vêm de tools/test/amostras.py (geradas se faltarem). Cada cartão abre, espera e fecha com Esc:
# nenhum deles grava nada nas amostras.
param([string[]]$Only = @(), [int]$MinFps = 165)
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$root = Split-Path (Split-Path $PSScriptRoot)
$a = (python "$root\tools\test\amostras.py" | Select-Object -Last 1).Trim()
$clip = "$env:LOCALAPPDATA\lv-clipboard"
$cases = @(
    @{ n = 'peek-foto';    t = '--peek';    f = @("$a\foto.jpg") },
    @{ n = 'peek-video';   t = '--peek';    f = @("$a\video.mp4") },
    @{ n = 'peek-audio';   t = '--peek';    f = @("$a\musica.mp3") },
    @{ n = 'peek-pdf';     t = '--peek';    f = @("$a\doc.pdf") },
    @{ n = 'peek-texto';   t = '--peek';    f = @("$a\texto.txt") },
    @{ n = 'peek-zip';     t = '--peek';    f = @("$a\pacote.zip") },
    @{ n = 'opcoes-foto';  t = '--options'; f = @("$a\foto.png") },
    @{ n = 'opcoes-video'; t = '--options'; f = @("$a\video.mp4") },
    @{ n = 'trim';         t = 'trim';      f = @("$a\video.mp4") },
    @{ n = 'gif';          t = 'gif';       f = @("$a\video.mp4") },
    @{ n = 'mark';         t = 'mark';      f = @("$a\foto.jpg") },
    @{ n = 'locks';        t = 'locks';     f = @("$a\texto.txt") },
    @{ n = 'rename';       t = 'rename';    f = @("$a\lote\a.txt", "$a\lote\b.txt", "$a\lote\c.txt") },
    @{ n = 'organize';     t = 'organize';  f = @("$a\bagunca") },
    @{ n = 'dupes';        t = 'dupes';     f = @("$a\duplicados") }
)
if (Test-Path $clip) { $cases += @{ n = 'clip'; t = '--near 700,400,380 clip'; f = @($clip) } }
$Only = $Only -split ','  # Pelo Bash (-File) a lista "peek,trim" chega como um texto só.
if ($Only) { $cases = @($cases | Where-Object { $n = $_.n; $Only | Where-Object { $n -like "$_*" } }) }
if (-not $cases.Count) { "cartões: nenhum se chama $($Only -join ', ') → RUIM"; exit 1 }
$bad = @()
foreach ($c in $cases) {
    $global:LASTEXITCODE = 0  # Um script que termina sem "exit" deixa o código do cartão anterior.
    $r = & "$PSScriptRoot\card.ps1" -Tool $c.t -Files $c.f -MinFps $MinFps 2>&1 | Out-String
    if ($r -match 'LV_TESTE_JA') { $r.Trim(); "cartões: parei no $($c.n)"; exit 1 }  # O dono voltou ao PC (livre.ps1).
    $first = ($r -split "`r?`n")[0] -replace '^cartão [^·]+', "cartão $($c.n) "
    $first
    if ($LASTEXITCODE -ne 0 -or $r -notmatch '→ OK') {
        $bad += $c.n
        ($r -split "`r?`n") | Select-Object -Skip 1 | Where-Object { $_ } | Select-Object -First 4 | ForEach-Object { "    $_" }
    }
}
if ($bad.Count) { "cartões: $($cases.Count - $bad.Count) de $($cases.Count) OK; RUIM: $($bad -join ', ')"; exit 1 }
"cartões: todos os $($cases.Count) OK"
