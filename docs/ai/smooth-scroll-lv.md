# Rolagem suave (lv) (`smooth-scroll-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/smooth-scroll/smooth-scroll-lv.wh.cpp` (372 linhas) · versão 1.1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** A roda do mouse nas listas antigas (painel de navegação do Explorer, Regedit, Painel de Controle, MMC) rola devagar-rápido-devagar, linha a linha no ritmo do monitor, sem saltos de 3 linhas
- **Configurações** (1): `durationMs`
- **Ganchos e escutas** (1):
  - 338: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (19 funções): 52 LvFrameClock · 104 LvHandlerFailed · 131 LvThreadJob · 137 LvThreadStart · 153 LvThread · 164 Anim · 182 NowMs · 193 EaseInOut · 198 IsTargetClass · 211 ListSubclassProc · 248 Subclass · 264 FrameThread · 313 CreateWindowExW_Hook · 321 SubclassChildren · 326 SubclassTopLevel · 333 Wh_ModInit · 342 Wh_ModAfterInit · 346 Wh_ModBeforeUninit · 364 Wh_ModUninit · 370 Wh_ModSettingsChanged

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
- **1.1 (20/12):** a espera do quadro é a peça `lv-relogio`. Corrige: este mod não tinha a trava de < 3 ms (se o relógio do compositor voltasse na hora, o laço girava sem esperar).
- **1.1.1 (21/12):** o resto menor que uma linha (touchpad, rodas de alta resolução) fica guardado por até 1 s, no mesmo
  sentido; antes se perdia, e girar devagar não rolava.
