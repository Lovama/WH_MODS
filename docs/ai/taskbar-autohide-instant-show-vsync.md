# Taskbar Instant Reveal (lv) (`taskbar-autohide-instant-show-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (1153 linhas) · versão 2.2-vsync.4 · roda em `explorer.exe` · x86-64
- **O que faz:** Barra de tarefas oculta que aparece na hora, com animação travada no vsync
- **Configurações** (11): `animationType`, `showSpeedup`, `hideSpeedup`, `showDuration`, `hideDuration`, `vsyncLock`, `frameRate`, `unhideDelay`, `hideDelay`, `oldTaskbarOnWin11`, `edgeDetection`
- **Ganchos e escutas** (8):
  - 846: `public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONI`
  - 852: `if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {`
  - 853: `Wh_Log(L"HookSymbols failed");`
  - 961: `Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);`
  - 1093: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 1099: `WindhawkUtils::SetFunctionHook(`
  - 1104: `WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,`
  - 1110: `WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,`
- **Mapa** (39 funções): 116 LvFrameMeter · 211 WinVersion · 231 TimerInitialize · 238 TimerGetCycles · 244 TimerGetSeconds · 259 FrameClock · 290 ReadCompositorTiming · 303 WaitUntil · 324 WaitForNextFrame · 365 LogFrameStats · 379 AnimationPriority · 400 EaseOutCubic · 405 EaseInCubic · 409 EaseOutQuint · 414 EaseInQuint · 419 EaseInOutCubic · 425 GetTickCount_Hook · 438 Sleep_Hook · 450 Lerp · 697 SetTimer_Hook · 719 FindTaskbarForMonitor · 739 IsTaskbarEffectivelyHidden · 760 IsCursorAtMonitorEdge · 771 EdgeCheckThreadProc · 812 StartEdgeCheckThread · 821 StopEdgeCheckThread · 831 HookTaskbarSymbols · 860 GetModuleVersionInfo · 887 GetExplorerVersion · 915 EXPLORER_PATCHER_HOOK · 933 HookExplorerPatcherSymbols · 976 IsExplorerPatcherModule · 1001 HandleLoadedExplorerPatcher · 1018 LoadLibraryExW_Hook · 1031 LoadSettings · 1059 Wh_ModInit · 1124 Wh_ModAfterInit · 1132 Wh_ModUninit · 1137 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- A barra oculta aparece sem o atraso do Windows; a animação fica presa ao vsync e sem mola.
- Mexe nos timers 2/3 do `TrayUI`: um mod novo de auto-ocultar que use os mesmos timers brigaria com ele.
- **vsync.2 (2026-12-14):** Slide + Fade (o que o dono usa) agora é EaseInOut cúbico na ida e na volta. As opções Elastic, Bounce e Overshoot saíram; quem tinha uma delas cai em Slide + Fade.
- **vsync.3 (20/12): medidor de quadros** no laço da animação (`Report("mostrar"/"esconder")`).
- **vsync.4 (21/12): a barra escondida travava 0,8 s (PROBLEMAS P-020).** Com a barra escondida, o Windows a "mostra
  invisível" cada vez que a bandeja muda de largura (`TrayUI::InvisibleUnhide` → `SlideWindow`, no meio do layout do XAML). O
  gancho animava essa janela invisível: ~780–820 ms com a barra presa a cada mudança (266 vezes em dois dias de uso). Agora,
  se a janela não está visível, o `SlideWindow` original roda (ele volta na hora). O original 2.2 (de Bo0ii) tem o mesmo
  defeito.
- **Medido (21/12):** mostrar 94 quadros a 184 fps, esconder 47 a 183 fps, 0 atrasados. O mouse simulado faz a barra
  aparecer se ficar na borda de baixo (não só passar por ela).
- **Com o `taskbar-auto-hide-when-maximized` (oficial, ligado):** convivem; ele decide quando esconder, este anima. Os
  ganchos não se repetem (`tools/conflicts.py`).
