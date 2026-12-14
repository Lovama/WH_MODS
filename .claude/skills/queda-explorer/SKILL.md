---
name: queda-explorer
description: Investigar uma queda ou tela preta do Explorer (ou de outro processo com mods): eventos, dumps, qual mod estava na pilha, conflitos de ganchos.
---

# Queda do Explorer

1. **Quando e o quê:** eventos 1000/1001 do Application
   (`Get-WinEvent -FilterHashtable @{LogName='Application';Id=1000} -MaxEvents 20`): módulo, deslocamento
   e código.
   - `0xc000027b` em `Windows.UI.Xaml.dll+0x90d4d3`: erro não tratado num callback do XAML (genérico).
     Uma causa conhecida foi um `BrushTransition` sobre `AcrylicBrush` (ficha do Taskbar Smooth Motion).
     Outra continua aberta (ver `docs/PLANO.md`).
   - Violação de acesso no XAML logo depois de recarregar um mod: tratador de evento XAML deixado para trás
     (ficha das Miniaturas da barra).
2. **Dumps:** `%LOCALAPPDATA%\CrashDumps\explorer.exe.*.dmp`. Ler com `python tools/test/dumpstack.py <dmp>`
   (exceção, pilha da linha que caiu, módulos `*_lv*`/mods carregados). Comparar os mods carregados entre
   dois dumps; ver se algum mod aparece na pilha.
3. **Mudou algo perto da hora?** `git log --since=<data>`; mods instalados naquele dia; `python tools/conflicts.py`.
4. **Se a pilha não basta:** dumps completos (`HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps\explorer.exe`,
   `DumpType=2`) e símbolos da Microsoft. **Os dois precisam do OK do dono** (mudança de sistema e download).
   Exportar a chave antes.
5. Para isolar: desligar um mod por vez (`Disabled=1` na chave dele, com backup e com o OK do dono)
   e reproduzir.

Registrar o achado no `docs/PLANO.md` (aberto) ou na ficha do mod culpado (armadilha), não só na conversa.
