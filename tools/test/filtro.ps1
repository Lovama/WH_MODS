# Digitar filtra a pasta (69) e Ctrl+V cria o arquivo da imagem (70), sem tomar a tela: uma janela de pasta no Explorer
# principal, fora do monitor (-4200, 200), com arquivos de teste. Mesma regra do janelas-fundo.ps1: a janela pega a frente por
# ~0,3 s ao abrir (devolvida logo), então só começa com o PC parado há 1 min.
#   powershell -NoProfile -File tools/test/filtro.ps1 [-Colar]     fotos em %TEMP%\lv-filtro-*.bmp
#   ... -Voltas <n>   só o "nada com esse texto" → apagar → Esc, com pressa, n vezes: um item não pode aparecer dobrado
#   ... -Pasta <caminho> [-Durante <script>]   só abre essa pasta fora da tela e fotografa (antes e depois do script)
param([switch]$Colar, [int]$Voltas, [string]$Pasta, [string]$Durante)
[Console]::OutputEncoding = [Text.Encoding]::UTF8
Add-Type -TypeDefinition (((Get-Content "$PSScriptRoot\janelas-fundo.ps1" -Raw -Encoding UTF8) -split 'Add-Type @"\r?\n')[1] -split '\r?\n"@')[0]
if ([JF]::Idle() -lt 60 -and -not $env:LV_TESTE_JA) { 'filtro: o PC está em uso; tente com ele parado há 1 min'; exit 1 }
python "$PSScriptRoot\tela.py" acordar
$tool = "$PSScriptRoot\bin\pasta.exe"; $dir = "$env:TEMP\lv-filtro"
if ($Pasta) { $dir = $Pasta } else {
Remove-Item $dir -Recurse -Force -ErrorAction SilentlyContinue; New-Item -ItemType Directory $dir | Out-Null
foreach ($i in 1..300) { [IO.File]::WriteAllText("$dir\foto $i.txt", 'x') }
foreach ($i in 1..20) { [IO.File]::WriteAllText("$dir\Relatório $i.txt", 'x') }
New-Item -ItemType Directory "$dir\Relatos antigos" | Out-Null
}
$sh = New-Object -ComObject Shell.Application; $app = $sh.Windows().Item([uint32]8).Document.Application
$front = [JF]::GetForegroundWindow(); $before = @($sh.Windows() | ForEach-Object { $_.HWND })
$app.ShellExecute($dir, '', '', 'explore', 7); $new = $null
for ($t = 0; $t -lt 60 -and -not $new; $t++) { Start-Sleep -Milliseconds 100; $new = $sh.Windows() | Where-Object { $before -notcontains $_.HWND } | Select-Object -First 1 }
if (-not $new) { 'a janela não abriu'; exit 1 }
$h = $new.HWND; Start-Sleep -Milliseconds 300
[JF]::Away([IntPtr]$h, 1200, 700); [JF]::SwitchToThisWindow($front, $true); Start-Sleep -Milliseconds 1500
try {
  if ($Pasta) {
    & $tool $h conta "foto:$env:TEMP\lv-pasta-0.bmp"
    if ($Durante) { & $Durante; & $tool $h espera:1500 "foto:$env:TEMP\lv-pasta-1.bmp" }
  } elseif ($Voltas) {
    $bad = 0
    Add-Type -Namespace LvT -Name Shell -MemberDefinition '[DllImport("shell32.dll", CharSet = CharSet.Unicode)] public static extern void SHChangeNotify(int e, uint f, string a, IntPtr b);'
    # O Explorer relista a pasta inteira (é o que ele faz quando muita coisa muda de uma vez).
    function Relista { [LvT.Shell]::SHChangeNotify(0x1000, 0x1005, $dir, [IntPtr]::Zero) }
    foreach ($i in 1..$Voltas) {
      # Um arquivo chega e outro sai no meio, em momentos diferentes a cada volta.
      $new = "$dir\relatorio 1 volta $i.txt"; $late = 150 * ($i % 6)
      & $tool $h 'digita:relatorio 1' "espera:$late" | Out-Null; [IO.File]::WriteAllText($new, 'x'); if ($i % 2) { Relista }
      $n = @(& $tool $h "espera:$late" digita:xyz "espera:$late" tecla:8 tecla:8 tecla:8 espera:900 conta)
      Remove-Item $new; if ($i % 3) { Relista }
      $n = @($n + @(& $tool $h "espera:$late" tecla:27 espera:900 conta confere) | ForEach-Object { if ("$_" -match 'dobrado|fantasma') { Write-Host "$_" }; if ("$_" -match 'na vista (\d+)') { [int]$Matches[1] } })
      if ($n[1] -ne 321) {  # Com a janela atrás, o Explorer demora a saber do arquivo que saiu.
        $n += @(& $tool $h espera:2500 conta confere) | ForEach-Object { if ("$_" -match 'dobrado|fantasma') { Write-Host "$_ (2,5 s depois)" }; if ("$_" -match 'na vista (\d+)') { [int]$Matches[1] } }
      }
      if ($n[0] -ne 12 -or $n[-1] -ne 321) { $bad++ }
      "volta ${i}: $($n -join ', ') (12, 321)"
    }
    if ($bad) { "filtro com pressa -> RUIM ($bad de $Voltas)" } else { 'filtro com pressa -> OK' }
  } elseif (-not $Colar) {
    'aberta (321):'; & $tool $h conta "foto:$env:TEMP\lv-filtro-0.bmp"
    'relat (21):'; & $tool $h digita:relat espera:600 conta "foto:$env:TEMP\lv-filtro-1.bmp"
    'relatorio 1 (11):'; & $tool $h 'digita:orio 1' espera:600 conta "foto:$env:TEMP\lv-filtro-2.bmp"
    'arquivo novo com o texto (12):'; [IO.File]::WriteAllText("$dir\relatorio 1 novo.txt", 'x'); [IO.File]::WriteAllText("$dir\outro.txt", 'x'); & $tool $h espera:3000 conta
    'xyz, nada (0):'; & $tool $h digita:xyz espera:600 conta "foto:$env:TEMP\lv-filtro-3.bmp"
    'três Backspace (12):'; & $tool $h tecla:8 tecla:8 tecla:8 espera:600 conta "foto:$env:TEMP\lv-filtro-6.bmp"
    'apagado de fora, depois Esc (322):'; Remove-Item "$dir\foto 7.txt"; & $tool $h espera:300 tecla:27 espera:800 conta "foto:$env:TEMP\lv-filtro-4.bmp"
  } else {
    & $tool 0 "guarda:$env:TEMP\lv-clip.bin" imagem
    'colar (322, a imagem selecionada):'; & $tool $h colar espera:1500 conta "foto:$env:TEMP\lv-filtro-5.bmp"
    Get-ChildItem $dir -Filter *.png | ForEach-Object { "$($_.Name) $($_.Length) bytes" }
    'Ctrl+Z (321):'; & $tool $h desfazer espera:1500 conta
    & $tool 0 "devolve:$env:TEMP\lv-clip.bin"; Remove-Item "$env:TEMP\lv-clip.bin"
  }
} finally { [JF]::PostMessage([IntPtr]$h, 0x10, [IntPtr]::Zero, [IntPtr]::Zero) | Out-Null }
