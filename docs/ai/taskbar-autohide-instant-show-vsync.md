# Taskbar Instant Reveal (lv) (`taskbar-autohide-instant-show-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (1048 linhas) · versão 2.2-vsync.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Barra de tarefas oculta que aparece na hora, com animação travada no vsync
- **Configurações** (11): `animationType`, `showSpeedup`, `hideSpeedup`, `showDuration`, `hideDuration`, `vsyncLock`, `frameRate`, `unhideDelay`, `hideDelay`, `oldTaskbarOnWin11`, `edgeDetection`
- **Ganchos e escutas** (8):
  - 741: `public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONI`
  - 747: `if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {`
  - 748: `Wh_Log(L"HookSymbols failed");`
  - 856: `Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);`
  - 988: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 994: `WindhawkUtils::SetFunctionHook(`
  - 999: `WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,`
  - 1005: `WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,`
- **Mapa** (34 funções): 121 WinVersion · 141 TimerInitialize · 148 TimerGetCycles · 154 TimerGetSeconds · 169 FrameClock · 200 ReadCompositorTiming · 213 WaitUntil · 234 WaitForNextFrame · 275 LogFrameStats · 289 AnimationPriority · 310 EaseOutCubic · 315 EaseInCubic · 319 EaseOutQuint · 324 EaseInQuint · 329 EaseInOutCubic · 335 GetTickCount_Hook · 348 Sleep_Hook · 360 Lerp · 592 SetTimer_Hook · 614 FindTaskbarForMonitor · 634 IsTaskbarEffectivelyHidden · 655 IsCursorAtMonitorEdge · 666 EdgeCheckThreadProc · 707 StartEdgeCheckThread · 716 StopEdgeCheckThread · 726 HookTaskbarSymbols · 755 GetModuleVersionInfo · 782 GetExplorerVersion · 810 EXPLORER_PATCHER_HOOK · 828 HookExplorerPatcherSymbols · 871 IsExplorerPatcherModule · 896 HandleLoadedExplorerPatcher · 913 LoadLibraryExW_Hook · 926 LoadSettings · 954 Wh_ModInit · 1019 Wh_ModAfterInit · 1027 Wh_ModUninit · 1032 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- A barra oculta aparece sem o atraso do Windows; a animação fica presa ao vsync e sem mola.
- Mexe nos timers 2/3 do `TrayUI`. Por isso não deve conviver com outro mod de auto-ocultar que mexa nos mesmos timers (ex.: taskbar-auto-hide-when-maximized): juntar, se o dono pedir os dois.
- **vsync.2 (2026-12-14):** Slide + Fade (o que o dono usa) agora é EaseInOut cúbico na ida e na volta. As opções Elastic, Bounce e Overshoot saíram; quem tinha uma delas cai em Slide + Fade.
