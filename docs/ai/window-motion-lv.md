# Window Motion (lv) (`window-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/window-motion/window-motion-lv.wh.cpp` (3415 linhas) · versão 1.0-lv.9 · roda em `*`
- **O que faz:** Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar
- **Configurações** (14): `open`, `dialog`, `minimize`, `swellMs`, `maximize`, `maximizeMs`, `close`, `closeMs`, `showDesktopCascade`, `cascadeStepMs`, `shadow`, `excludedApps`, `killHung`, `debugLog`
- **Ganchos e escutas** (5):
  - 528: `g_eventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_OBJECT_HIDE, nullptr, OnEvent, 0, 0,`
  - 1367: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TrackHookProc, nullptr,`
  - 1446: `if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &g_createWindowExWOrigina`
  - 1447: `!WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &g_createWindowExAOriginal)) `
  - 3282: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (105 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/window-motion/window-motion-lv.wh.cpp`): 1347 TrackHookProc · 1426 CreateWindowExW_Hook · 1434 CreateWindowExA_Hook · 3223 EntryPoint_Hook · 3237 Wh_ModInit · 3367 Wh_ModAfterInit · 3382 Wh_ModSettingsChanged · 3393 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 222 (Conexões (2026-12-12): Tema, Espiar com ), 245 (Ferramentas (2026-12-13): context-menu-l), 607 (Window Motion (lv) lv.8: fechar programa)

<!-- /auto -->

## Notas

- **Por que existe:** substitui o windows-animations do ReDrag (o dono usava Swell a 256 ms). Um processo de ferramenta desenha na GPU com miniaturas do DWM; os apps só escondem a janela (cloak).
- **Decisões do dono:**
  - abrir, diálogos, minimizar, restaurar e Win+D com a sensação **Swell** (118%→100% com fade, ~220 ms);
  - fechar: a janela é "comida" por um círculo radial do ponto do clique (captura WGC logo antes de sumir);
  - maximizar e restaurar: a imagem velha fica embaixo e o conteúdo novo entra com fade (300 ms);
  - Snap, arrastar, redimensionar, F11 e troca de janela ficam com o Windows (ele achou o morph do lv.2 feio e brusco). Não reintroduzir sem perguntar.
- **`LvMotionSkip`:** a janela com essa propriedade não é animada de novo (os cartões do lv-convert já se animam).
- **Religado em 14/12 (ideia 6).** O dono lembra que "as janelas piscavam"; ele preferiu religar
  e ajustar depois do teste dele. Medido com `CabinetWClass` + `WindowMotionLv.Overlay` (estado
  visível/cloak a cada 5 ms), abrindo e fechando uma pasta:
  - abrir: janela criada já escondida (cloak) → **~150 ms sem nada na tela** → a imagem aparece e
    anima ~210 ms → a janela real aparece → a imagem some 2 quadros depois (por projeto, para não
    ficar um buraco). Os 150 ms vazios são o suspeito nº 1 do "pisca/atrasa";
  - fechar: a imagem fica ~340 ms e some.
  - Nas fotos da ferramenta de teste a tela fica cinza durante a animação (a sobreposição é de um
    processo fora da lista dela), não é defeito.
- **lv.8 (19/12): fechar programa travado (ideia 45).** Clicar no X de uma janela "Não está respondendo"
  fecha o programa na hora (`killHung`, ligado). O dono aprovou "dois cliques"; virou **um clique**
  porque o primeiro já é o pedido de fechar e o Windows só esperaria.
  - Roda só no Explorer (`hung::Start` no agente quando `InExplorer()`), numa linha de execução com
    `SetWinEventHook` fora de contexto: o fantasma (`Ghost`, do `dwm.exe`) aparece → guarda
    `HungWindowFromGhostWindow`; o fantasma é escondido sem minimizar → 300 ms depois, se uma janela do
    processo ainda está travada (`IsHungAppWindow`, não manda nada à janela) → `TerminateProcess`.
    Nunca encerra explorer, dwm, csrss, winlogon, windhawk, lsass, services, sihost.
  - **Gancho do mouse não serve:** com um programa travado, um `WH_MOUSE_LL` no Explorer não recebe
    nada (medido). Por isso só eventos de janela.
  - **Não dá para testar o clique automaticamente:** o fantasma é do `dwm.exe` (nível de sistema) e o
    Windows descarta clique simulado, `ShowWindow` e mensagens vindos de fora; só o mouse de verdade.
    Conferido: no fantasma o mod vê o programa travado e consegue abri-lo para encerrar
    (`debugLog` mostra `frozen 1, can end 1`). O clique real fica com o dono (TESTES).
  - Armadilhas do teste: o "escondido" que aparece no log ao fim do teste é o fantasma sumindo porque o
    teste matou o programa; abrir a janela de teste por `explorer.exe` cria um segundo Explorer (com
    todos os mods: tudo aparece duas vezes no log); um leitor de log (`dbwin.py`) preso segura as
    versões velhas do mod carregadas no Explorer (conferir com `(Get-Process explorer).Modules`).
- **Consertado em 19/12 (lv.8): as animações estavam paradas em tudo.**
  - O agente se prendia às janelas novas por `SetWinEventHook(EVENT_OBJECT_CREATE, WINEVENT_INCONTEXT)`, que
    agora falha com **126 em todo processo** (por processo, por linha de execução e global; a lv.7 também):
    o `Init` devolvia FALSE e o mod não ficava em nenhum app. Troca: gancho em `CreateWindowExW`/`A`
    (`WindhawkUtils::SetFunctionHook`), depois da chamada, na mesma linha de execução; a subclasse fica antes
    de a janela aparecer. Uma janela criada já com `WS_VISIBLE` pula a animação de abrir.
  - O processo central (`windhawk.exe -tool-mod window-motion-lv`) não subiu no boot de 19/12 (os outros
    mods de ferramenta subiram às 18:12; nenhuma queda registrada). O lançador agora vigia o processo
    (`LauncherWatchProc`): saída diferente de 0 → abre de novo em 2 s, até 5 vezes seguidas (1 min rodando
    zera a conta). Saída 0 = mod desligado/recarregado. Log: "The animation process ended (0x…)".
  - Testado: Bloco de Notas abrindo → `WindowMotionLv.Overlay` visível ~240 ms; central encerrado à força →
    voltou em ~2 s e a animação seguiu. Ferramenta: `wmopen.ps1` (scratchpad; mede a sobreposição).
- **lv.9 (20/12): medidor de quadros** (`shared/lv-quadros.h`): cada animação grava uma linha "animação" no
  `lv-quadros.log`. Medido: 40 e 60 quadros, ritmo 5,52 ms (181 fps), 0 perdidos, trabalho até 4,4 ms.
