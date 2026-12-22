---
name: queda-explorer
description: Investigar uma queda ou tela preta do Explorer (ou de outro processo com mods): eventos, dumps, qual mod estava na pilha, conflitos de ganchos.
---

# Queda do Explorer

0. **Comece por `python tools/saude.py`:** Windhawk rodando? quedas, laços de quedas (3+ em 5 min),
   `%LOCALAPPDATA%\lv-erros.log` (tratadores XAML que falharam e foram contidos, com mod e linha).
   Depois de um laço, o Windhawk pode ficar parado: religar só com o OK do dono.
   O vigia (`tarefa lv-vigia`) pode já ter voltado um mod: ver
   `C:\ProgramData\Windhawk\lv-versoes\vigia.log` e `python tools/versoes.py lista <id>`. Ele pode errar o culpado (P-025).
   Vai provocar quedas de propósito num teste? Criar antes `%LOCALAPPDATA%\lv-teste-em-curso` (vale 5 min): com ele o vigia só anota.
1. **Quando e o quê:** eventos 1000/1001 do Application
   (`Get-WinEvent -FilterHashtable @{LogName='Application';Id=1000} -MaxEvents 20`): módulo, deslocamento
   e código.
   - `0xc000027b` em `Windows.UI.Xaml.dll+0x90d4d3`: erro não tratado num callback do XAML (genérico).
     Uma causa conhecida foi um `BrushTransition` sobre `AcrylicBrush` (ficha do Taskbar Smooth Motion).
     Outra: E_ACCESSDENIED de `GetElementVisual` no aperto de um botão da barra, quando um mod usou
     antes as propriedades do `UIElement` (`StartAnimation`, `CenterPoint`, `Scale`…) num elemento que o
     Windows anima pelo visual (15/12, Taskbar Smooth Motion lv.5). Reproduzir com
     `tools/test/clique-barra.ps1 -ReiniciarExplorer` (só com o ok do dono).
   - `Windows.UI.Xaml.dll+0x2a2170` com a barra escondida: alguém tirou um elemento da árvore de dentro de um `SendMessage`, no meio
     do layout (P-020; peça `lv-na-linha`).
   - Violação de acesso no XAML logo depois de recarregar um mod: tratador de evento XAML deixado para trás
     (ficha das Miniaturas da barra).
2. **Nome de uma função de mod na pilha:** as DLLs são compiladas com `--export-all-symbols`; a função é a
   exportação mais próxima abaixo do deslocamento (ler a tabela de exportação da DLL em
   `C:\ProgramData\Windhawk\Engine\Mods\64\`). Um gancho que só repassa (ex.: o `DefWindowProc` do Translucent
   Windows) aparece em toda pilha e não é culpado.
   O `lv-stage` (o conversor dentro do Explorer) não exporta nomes: cada build fica com o mapa em
   `C:\ProgramData\Windhawk\lv-versoes\lv-stage\`, e `python tools/versoes.py funcao-stage <data do módulo> <deslocamento>`
   (os dois do evento 1000, em hexadecimal) dá a função; o `saude.py` já faz isso sozinho.
   `0x40000015` em `libc++.whl` é um `std::terminate`: uma exceção escapou de uma linha de execução de um mod
   (regra `linha` do fiscal).
   **Pilha sem nenhum mod** (só `Windows.UI.Xaml` reagindo ao mouse): um mod deixou a barra num estado em que
   o código dela falha (14/12: o Island criava um `DesktopWindowXamlSource` escondido e a animação de clique
   dos ícones falhava). Dar nome aos quadros de `Taskbar.View.dll`/`taskbar.dll`/`explorer.exe` das
   exceções guardadas com `python tools/test/simbolos.py <dll> <desloc. hex>...`: usa os PDBs que o Windhawk
   já guardou (`C:\ProgramData\Windhawk\Engine\Symbols`), sem baixar nada. Precisa de dump completo.
   **Se a pilha não basta, eliminar:** desligar todos os mods uma vez (anotar a lista em `backups/`); se
   parar, religar por grupos (os que mexem na barra primeiro) até achar. A queda também se repete no
   Restart Explorer, sem reiniciar o PC.
3. **Dumps:** `%LOCALAPPDATA%\CrashDumps\explorer.exe.*.dmp`. Ler com `python tools/test/dumpstack.py <dmp>`
   (exceção, a pilha de verdade da linha que caiu, com nomes, e os mods carregados; `--varredura` mostra também restos de chamadas
   que já voltaram: servem de pista, não de prova). Comparar os mods carregados entre
   dois dumps; ver se algum mod aparece na pilha.
   **Travou sem cair?** `python tools/test/amostra.py <pid> barra 10`: onde a linha da barra passa o tempo, com o PC em uso.
4. **Mudou algo perto da hora?** `git log --since=<data>`; mods instalados naquele dia; `python tools/conflicts.py`.
5. **Se a pilha não basta:** dumps completos (`HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps\explorer.exe`,
   `DumpType=2`) e símbolos da Microsoft. **Os dois precisam do OK do dono** (mudança de sistema e download).
   Exportar a chave antes.
6. Voltar uma versão: `python tools/versoes.py voltar <id>` (o repositório fica com a nova; corrigir e
   reinstalar). Para isolar: `python tools/versoes.py desligar <id>`, um mod por vez (`Disabled=1` na chave dele, com backup e com o OK do dono)
   e reproduzir.

Registrar no `docs/PROBLEMAS.md` (próximo P-NNN: sintoma, causa, solução, resultado, lição) e na ficha do mod culpado
(armadilha); se ficou aberto, também no `docs/PLANO.md`.
