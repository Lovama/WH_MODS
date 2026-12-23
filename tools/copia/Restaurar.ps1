# Restaura uma cópia do tools/copia.py. Roda no PowerShell 5.1 de um Windows limpo, sem depender de mais nada.
param([string]$Zip, [switch]$SoConferir, [switch]$SemProgramas, [switch]$SemPausa)
$ErrorActionPreference = 'Stop'
$faltou = New-Object Collections.Generic.List[string]
function Diz($t, $cor = 'Gray') { Write-Host $t -ForegroundColor $cor }
function Fim($codigo) {
    if (-not $SemPausa) { Read-Host 'Enter para fechar' | Out-Null }
    exit $codigo
}

$admin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)  # Pelo número: o nome do grupo muda com o idioma.
if (-not $admin -and -not $SoConferir) {
    $a = "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`""
    if ($Zip) { $a += " -Zip `"$Zip`"" }
    if ($SemProgramas) { $a += ' -SemProgramas' }
    if ($SemPausa) { $a += ' -SemPausa' }
    Start-Process powershell -Verb RunAs -ArgumentList $a
    exit 0
}

$dir = $null
try {
    if (-not $Zip) {
        $Zip = Get-ChildItem -LiteralPath $PSScriptRoot -Filter 'wh-mods-*.zip' | Sort-Object Name | Select-Object -Last 1 -ExpandProperty FullName
        if (-not $Zip) { throw 'Nenhuma cópia (wh-mods-*.zip) ao lado deste arquivo.' }
    }
    Diz "Cópia: $Zip" White

    # ---- abrir e conferir tudo antes de mudar qualquer coisa
    $dir = Join-Path $env:TEMP ('lv-restaurar-' + [Guid]::NewGuid().ToString('N').Substring(0, 8))
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    [IO.Compression.ZipFile]::ExtractToDirectory($Zip, $dir)
    $info = [IO.File]::ReadAllText("$dir\copia.json") | ConvertFrom-Json
    $nomes = @()
    foreach ($linha in [IO.File]::ReadAllLines("$dir\conferir.tsv")) {
        $soma, $nome = $linha -split "`t", 2
        if ((Get-FileHash -LiteralPath "$dir\$nome" -Algorithm SHA256).Hash -ne $soma) { throw "Arquivo estragado na cópia: $nome. Nada foi mudado." }
        $nomes += $nome
    }
    Diz "Conferida: $($nomes.Count) arquivos inteiros, de $($info.data)." Green

    $perfil = $env:USERPROFILE
    $repo = Join-Path $perfil $info.repo
    $lugar = @{ Windhawk = "$env:ProgramData\Windhawk"; Local = $env:LOCALAPPDATA; Perfil = $perfil }
    # Quem copia: só o que falta ou está diferente (as DLLs em uso, iguais, não são tocadas).
    $mudar = foreach ($n in $nomes) {
        $topo, $resto = $n -split '/', 2
        if (-not $lugar.ContainsKey($topo)) { continue }
        $para = Join-Path $lugar[$topo] ($resto -replace '/', '\')
        $igual = (Test-Path -LiteralPath $para) -and (Get-FileHash -LiteralPath $para).Hash -eq (Get-FileHash -LiteralPath "$dir\$n").Hash
        if (-not $igual) { [pscustomobject]@{ De = "$dir\$n"; Para = $para } }
    }
    $mudar = @($mudar)
    if ($SoConferir) {
        Diz "Seriam copiados $($mudar.Count) arquivos:"
        $mudar | Select-Object -First 30 | ForEach-Object { Diz "  $($_.Para)" }
        Remove-Item -LiteralPath $dir -Recurse -Force
        Fim 0
    }

    # ---- os programas que faltam
    $wh = "$env:ProgramFiles\Windhawk\windhawk.exe"
    function Tem($nome) { [bool](Get-Command $nome -CommandType Application -ErrorAction SilentlyContinue | Where-Object { $_.Source -notlike '*\WindowsApps\*' }) }
    $pedir = @()
    if (-not (Test-Path $wh)) { $pedir += 'RamenSoftware.Windhawk' }
    if (-not (Tem 'git.exe')) { $pedir += 'Git.Git' }
    if (-not (Tem 'python.exe')) { $pedir += "Python.Python.$($info.python)" }
    if ($pedir -and -not $SemProgramas -and (Get-Command winget -ErrorAction SilentlyContinue)) {
        foreach ($id in $pedir) {
            Diz "Instalando $id..."
            & winget install --id $id -e --source winget --accept-source-agreements --accept-package-agreements --silent | Out-Host
        }
        $env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
    }
    if (-not (Test-Path $wh)) { throw 'O Windhawk não está instalado. Instale pelo site oficial (windhawk.net) e rode de novo. Nada foi mudado.' }

    # ---- o que havia antes fica guardado
    $antes = Join-Path $env:LOCALAPPDATA ('lv-antes-de-restaurar\' + (Get-Date -Format 'yyyy-MM-dd_HHmmss'))
    New-Item -ItemType Directory -Force $antes | Out-Null
    foreach ($k in @('HKLM\SOFTWARE\Windhawk', 'windhawk'), @('HKCU\Software\Lovama', 'lovama')) {
        $ErrorActionPreference = 'Continue'
        & reg.exe export $k[0] "$antes\$($k[1]).reg" /y 2>&1 | Out-Null
        $ErrorActionPreference = 'Stop'
    }

    # ---- arquivos
    $n = 0
    foreach ($m in $mudar) {
        try {
            New-Item -ItemType Directory -Force (Split-Path $m.Para) | Out-Null
            if (Test-Path -LiteralPath $m.Para) {
                $guarda = Join-Path "$antes\arquivos" ($m.Para -replace '^([A-Za-z]):', '$1')
                New-Item -ItemType Directory -Force (Split-Path $guarda) | Out-Null
                Copy-Item -LiteralPath $m.Para $guarda -Force
            }
            Copy-Item -LiteralPath $m.De $m.Para -Force
            $n++
        } catch { $faltou.Add("arquivo: $($m.Para) ($($_.Exception.Message))") }
    }
    Diz "Arquivos: $n copiados, $($nomes.Count - $mudar.Count) já estavam iguais ou são do repositório." Green

    # ---- registro (o nome do usuário pode ter mudado)
    foreach ($r in 'guardado', 'lovama', 'windhawk') {
        $arq = "$dir\registro\$r.reg"
        if ($perfil -ne $info.perfil) {
            $t = [IO.File]::ReadAllText($arq)
            $t = [regex]::Replace($t, [regex]::Escape($info.perfil.Replace('\', '\\') + '\\'), { $perfil.Replace('\', '\\') + '\\' }, 'IgnoreCase')
            [IO.File]::WriteAllText($arq, $t, [Text.Encoding]::Unicode)
        }
        $ErrorActionPreference = 'Continue'
        & reg.exe import $arq 2>&1 | Out-Null
        if ($LASTEXITCODE) { $faltou.Add("registro: $r.reg não entrou") }
        $ErrorActionPreference = 'Stop'
    }
    $mods = @(Get-ChildItem 'HKLM:\SOFTWARE\Windhawk\Engine\Mods')
    $semDll = @($mods | Where-Object { $l = $_.GetValue('LibraryFileName'); $l -and -not (Test-Path "$env:ProgramData\Windhawk\Engine\Mods\64\$l") -and -not (Test-Path "$env:ProgramData\Windhawk\Engine\Mods\32\$l") })
    foreach ($m in $semDll) { $faltou.Add("mod sem o arquivo: $($m.PSChildName)") }
    Diz "Mods: $($mods.Count) no Windhawk, $(@($mods | Where-Object { $_.GetValue('Disabled') -ne 1 }).Count) ligados." Green

    # ---- o repositório: nunca por cima de um que já existe
    if (Test-Path -LiteralPath "$repo\.git") { Diz "Repositório: já existe em $repo, não mexi." }
    elseif (-not (Tem 'git.exe')) {
        New-Item -ItemType Directory -Force $antes | Out-Null
        Copy-Item "$dir\repo.bundle" "$perfil\Desktop\WH_MODS.bundle" -Force
        $faltou.Add('repositório: sem o Git, deixei WH_MODS.bundle na Área de trabalho (git clone WH_MODS.bundle)')
    } else {
        $ErrorActionPreference = 'Continue'
        & git clone -q -b main "$dir\repo.bundle" $repo 2>&1 | Out-Host
        if ($LASTEXITCODE) { $faltou.Add('repositório: o git clone falhou') }
        else {
            & git -C $repo remote set-url origin $info.git.'remote.origin.url'
            & git -C $repo config user.name $info.git.'user.name'
            & git -C $repo config user.email $info.git.'user.email'
            & git -C $repo config core.hooksPath tools/githooks
            if (Test-Path "$dir\Repo") { Copy-Item "$dir\Repo\*" $repo -Recurse -Force }
            Diz "Repositório: $repo" Green
        }
        $ErrorActionPreference = 'Stop'
    }

    # ---- o vigia e o Leitor nos .md
    if ((Tem 'python.exe') -and (Test-Path "$repo\tools\vigia.py")) {
        $ErrorActionPreference = 'Continue'
        & python "$repo\tools\vigia.py" --instalar 2>&1 | Out-Host
        if ($LASTEXITCODE) { $faltou.Add('tarefa lv-vigia (python tools/vigia.py --instalar)') }
        & python "$repo\tools\leitor_registro.py" 2>&1 | Out-Host
        if ($LASTEXITCODE) { $faltou.Add('Leitor em "Abrir com" (python tools/leitor_registro.py)') }
        $ErrorActionPreference = 'Stop'
    } else { $faltou.Add('sem o Python: a tarefa lv-vigia e o Leitor em "Abrir com" (instale o Python e rode de novo)') }

    $s = Get-Service windhawk -ErrorAction SilentlyContinue
    if ($s -and $s.Status -ne 'Running') { Start-Service windhawk }
    Remove-Item -LiteralPath $dir -Recurse -Force
    Diz ''
    if ($faltou.Count) { Diz 'Quase tudo voltou. Faltou:' Yellow; $faltou | ForEach-Object { Diz "  - $_" Yellow } }
    else { Diz 'Tudo voltou.' Green }
    Diz 'Reinicie o PC para os mods entrarem em todos os programas.'
    Fim ([int]($faltou.Count -gt 0))
} catch {
    Diz "Parei: $($_.Exception.Message)" Red
    if ($dir -and (Test-Path -LiteralPath $dir)) { Remove-Item -LiteralPath $dir -Recurse -Force }
    Fim 2
}
