# Window Motion (lv) (`window-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/window-motion/window-motion-lv.wh.cpp` (3275 linhas) · versão 1.0-lv.8 · roda em `*`
- **O que faz:** Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar
- **Configurações** (14): `open`, `dialog`, `minimize`, `swellMs`, `maximize`, `maximizeMs`, `close`, `closeMs`, `showDesktopCascade`, `cascadeStepMs`, `shadow`, `excludedApps`, `killHung`, `debugLog`
- **Ganchos e escutas** (5):
  - 438: `g_eventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_OBJECT_HIDE, nullptr, OnEvent, 0, 0,`
  - 1292: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TrackHookProc, nullptr,`
  - 1352: `g_createHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_CREATE,`
  - 1357: `Wh_Log(L"SetWinEventHook failed: %u", GetLastError());`
  - 3196: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (96 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/window-motion/window-motion-lv.wh.cpp`): 1272 TrackHookProc · 3137 EntryPoint_Hook · 3151 Wh_ModInit · 3204 Wh_ModAfterInit · 3252 Wh_ModSettingsChanged · 3263 Wh_ModUninit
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
- **Achado em 19/12 (não corrigido, perguntar ao dono):** no Explorer o gancho de criação
  (`SetWinEventHook` com `WINEVENT_INCONTEXT`) falha com 126, também na lv.7: as janelas do próprio
  Explorer (pastas) não são animadas, e sem `killHung` o mod nem fica carregado lá (com ele, fica
  "passivo": só a vigia). E o processo central (`windhawk.exe -tool-mod window-motion-lv`) não estava
  rodando: as animações das outras janelas provavelmente também estão paradas.
