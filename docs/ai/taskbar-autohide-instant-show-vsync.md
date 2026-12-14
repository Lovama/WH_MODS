# Taskbar Instant Reveal (lv) (`taskbar-autohide-instant-show-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (1103 linhas) · versão 2.2-vsync.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Barra de tarefas oculta que aparece na hora, com animação travada no vsync
- **Configurações** (11): `animationType`, `showSpeedup`, `hideSpeedup`, `showDuration`, `hideDuration`, `vsyncLock`, `frameRate`, `unhideDelay`, `hideDelay`, `oldTaskbarOnWin11`, `edgeDetection`
- **Ganchos e escutas** (8):
  - 793: `public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONI`
  - 799: `if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {`
  - 800: `Wh_Log(L"HookSymbols failed");`
  - 908: `Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);`
  - 1043: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 1049: `WindhawkUtils::SetFunctionHook(`
  - 1054: `WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,`
  - 1060: `WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,`
- **Mapa** (37 funções): 124 WinVersion · 144 TimerInitialize · 151 TimerGetCycles · 157 TimerGetSeconds · 172 FrameClock · 203 ReadCompositorTiming · 216 WaitUntil · 237 WaitForNextFrame · 278 LogFrameStats · 292 AnimationPriority · 313 EaseOutElastic · 321 EaseOutBounce · 336 EaseOutCubic · 341 EaseInCubic · 345 EaseOutQuint · 350 EaseInQuint · 354 EaseOutBack · 361 EaseInBack · 369 GetTickCount_Hook · 382 Sleep_Hook · 394 Lerp · 644 SetTimer_Hook · 666 FindTaskbarForMonitor · 686 IsTaskbarEffectivelyHidden · 707 IsCursorAtMonitorEdge · 718 EdgeCheckThreadProc · 759 StartEdgeCheckThread · 768 StopEdgeCheckThread · 778 HookTaskbarSymbols · 807 GetModuleVersionInfo · 834 GetExplorerVersion · 862 EXPLORER_PATCHER_HOOK · 880 HookExplorerPatcherSymbols · 923 IsExplorerPatcherModule · 948 HandleLoadedExplorerPatcher · 965 LoadLibraryExW_Hook · 978 LoadSettings · 1009 Wh_ModInit · 1074 Wh_ModAfterInit · 1082 Wh_ModUninit · 1087 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- A barra oculta aparece sem o atraso do Windows; a animação fica presa ao vsync e sem mola.
- Mexe nos timers 2/3 do `TrayUI`. Por isso não deve conviver com outro mod de auto-ocultar que mexa nos mesmos timers (ex.: taskbar-auto-hide-when-maximized): juntar, se o dono pedir os dois.
