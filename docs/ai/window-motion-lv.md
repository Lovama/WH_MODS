# Window Motion (lv) (`window-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/window-motion/window-motion-lv.wh.cpp` (3051 linhas) · versão 1.0-lv.7 · roda em `*`
- **O que faz:** Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar
- **Configurações** (13): `open`, `dialog`, `minimize`, `swellMs`, `maximize`, `maximizeMs`, `close`, `closeMs`, `showDesktopCascade`, `cascadeStepMs`, `shadow`, `excludedApps`, `debugLog`
- **Ganchos e escutas** (4):
  - 1092: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TrackHookProc, nullptr,`
  - 1141: `g_createHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_CREATE,`
  - 1146: `Wh_Log(L"SetWinEventHook failed: %u", GetLastError());`
  - 2976: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (87 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/window-motion/window-motion-lv.wh.cpp`): 1072 TrackHookProc · 2917 EntryPoint_Hook · 2931 Wh_ModInit · 2984 Wh_ModAfterInit · 3032 Wh_ModSettingsChanged · 3039 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 222 (Conexões (2026-12-12): Tema, Espiar com ), 245 (Ferramentas (2026-12-13): context-menu-l)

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
