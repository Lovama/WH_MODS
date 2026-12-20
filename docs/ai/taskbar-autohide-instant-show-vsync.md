# Taskbar Instant Reveal (lv) (`taskbar-autohide-instant-show-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (1142 linhas) · versão 2.2-vsync.3 · roda em `explorer.exe` · x86-64
- **O que faz:** Barra de tarefas oculta que aparece na hora, com animação travada no vsync
- **Configurações** (11): `animationType`, `showSpeedup`, `hideSpeedup`, `showDuration`, `hideDuration`, `vsyncLock`, `frameRate`, `unhideDelay`, `hideDelay`, `oldTaskbarOnWin11`, `edgeDetection`
- **Ganchos e escutas** (8):
  - 835: `public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONI`
  - 841: `if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {`
  - 842: `Wh_Log(L"HookSymbols failed");`
  - 950: `Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);`
  - 1082: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 1088: `WindhawkUtils::SetFunctionHook(`
  - 1093: `WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,`
  - 1099: `WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,`
- **Mapa** (39 funções): 116 LvFrameMeter · 211 WinVersion · 231 TimerInitialize · 238 TimerGetCycles · 244 TimerGetSeconds · 259 FrameClock · 290 ReadCompositorTiming · 303 WaitUntil · 324 WaitForNextFrame · 365 LogFrameStats · 379 AnimationPriority · 400 EaseOutCubic · 405 EaseInCubic · 409 EaseOutQuint · 414 EaseInQuint · 419 EaseInOutCubic · 425 GetTickCount_Hook · 438 Sleep_Hook · 450 Lerp · 686 SetTimer_Hook · 708 FindTaskbarForMonitor · 728 IsTaskbarEffectivelyHidden · 749 IsCursorAtMonitorEdge · 760 EdgeCheckThreadProc · 801 StartEdgeCheckThread · 810 StopEdgeCheckThread · 820 HookTaskbarSymbols · 849 GetModuleVersionInfo · 876 GetExplorerVersion · 904 EXPLORER_PATCHER_HOOK · 922 HookExplorerPatcherSymbols · 965 IsExplorerPatcherModule · 990 HandleLoadedExplorerPatcher · 1007 LoadLibraryExW_Hook · 1020 LoadSettings · 1048 Wh_ModInit · 1113 Wh_ModAfterInit · 1121 Wh_ModUninit · 1126 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- A barra oculta aparece sem o atraso do Windows; a animação fica presa ao vsync e sem mola.
- Mexe nos timers 2/3 do `TrayUI`. Por isso não deve conviver com outro mod de auto-ocultar que mexa nos mesmos timers (ex.: taskbar-auto-hide-when-maximized): juntar, se o dono pedir os dois.
- **vsync.2 (2026-12-14):** Slide + Fade (o que o dono usa) agora é EaseInOut cúbico na ida e na volta. As opções Elastic, Bounce e Overshoot saíram; quem tinha uma delas cai em Slide + Fade.
- **vsync.3 (20/12): medidor de quadros** no laço da animação (`Report("mostrar"/"esconder")`). Ainda sem
  medida: o mouse simulado (SetCursorPos/SendInput) não fez a barra aparecer no log; aparece na primeira vez
  que o dono usar (`tools/saude.py` ou `%LOCALAPPDATA%\lv-quadros.log`).
