# Rolagem suave (lv) (`smooth-scroll-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/smooth-scroll/smooth-scroll-lv.wh.cpp` (314 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** A roda do mouse nas listas antigas (painel de navegação do Explorer, Regedit, Painel de Controle, MMC) rola devagar-rápido-devagar, linha a linha no ritmo do monitor, sem saltos de 3 linhas
- **Configurações** (1): `durationMs`
- **Ganchos e escutas** (1):
  - 280: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (17 funções): 56 LvHandlerFailed · 83 LvThreadJob · 89 LvThreadStart · 105 LvThread · 116 Anim · 131 NowMs · 142 EaseInOut · 147 IsTargetClass · 160 ListSubclassProc · 195 Subclass · 212 FrameThread · 255 CreateWindowExW_Hook · 263 SubclassChildren · 268 SubclassTopLevel · 275 Wh_ModInit · 284 Wh_ModAfterInit · 288 Wh_ModBeforeUninit · 306 Wh_ModUninit · 312 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Por que existe:** ideia 16 (14/12). O dono escolheu "Explorer e listas antigas". A lista de
  arquivos do Explorer já rola suave pelo Explorer GPU (lv) (`Navigation.smoothScrolling`), então
  este mod pega só as listas Win32 antigas: árvore (painel de navegação), ListView fora do
  `SHELLDLL_DefView`, ListBox; em explorer.exe, regedit.exe e mmc.exe.
- **Como:** subclasse (`SetWindowSubclassFromAnyThread`) engole o `WM_MOUSEWHEEL` e soma as
  linhas (`SPI_GETWHEELSCROLLLINES`); a linha "Rolagem" acorda a cada quadro do compositor
  (`DCompositionWaitForCompositorClock`, reserva `DwmFlush`) só enquanto alguma lista anda, e
  manda `WM_VSCROLL SB_LINEUP/DOWN` pelo `EaseInOut` cúbico (200 ms por dente). Um dente novo
  no meio continua de onde a lista está.
- **Limite:** controles antigos só rolam por linha inteira (o `LVM_SCROLL` arredonda), então o
  suave é linha a linha, não pixel a pixel. Ctrl/Shift + roda passam direto (zoom, horizontal).
- **Teste:** abrir uma pasta, expandir o Disco C: no painel e rolar: 2 dentes = 6 linhas.
