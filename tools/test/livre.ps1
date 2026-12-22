# Trava dos testes em PowerShell que tomam o mouse, o teclado ou a tela: com o dono no PC, o teste não começa (tela.py).
#   . "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }   logo depois do param. O "exit" é do teste: aqui dentro ele
#                                                             não para quem chamou (21/12: um teste seguiu e reiniciou o Explorer)
#   Stop-Teste                                                no fim: a última entrada foi do teste, e o seguinte pode começar
# Só com o ok do dono, ou se ele disse que saiu: $env:LV_TESTE_JA = 1
$livre, $lvTeste = $true, $false
if (-not $env:LV_TESTE_JA) {
    python "$PSScriptRoot\tela.py" livre
    $livre = $LASTEXITCODE -eq 0
    if ($livre) { $env:LV_TESTE_JA, $lvTeste = 1, $true }  # Os testes que este chamar não perguntam de novo.
}
function Stop-Teste { if ($lvTeste) { python "$PSScriptRoot\tela.py" fim; $env:LV_TESTE_JA = $null } }
