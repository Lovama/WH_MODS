# Taskbar Instant Reveal (lv) (`taskbar-autohide-instant-show-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (1189 linhas) · versão 2.2-vsync.6 · roda em `explorer.exe` · x86-64
- **O que faz:** Barra de tarefas oculta que aparece na hora, com animação travada no vsync
- **Configurações** (11): `animationType`, `showSpeedup`, `hideSpeedup`, `showDuration`, `hideDuration`, `vsyncLock`, `frameRate`, `unhideDelay`, `hideDelay`, `oldTaskbarOnWin11`, `edgeDetection`
- **Ganchos e escutas** (8):
  - 878: `public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONI`
  - 884: `if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {`
  - 885: `Wh_Log(L"HookSymbols failed");`
  - 993: `Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);`
  - 1125: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 1131: `WindhawkUtils::SetFunctionHook(`
  - 1136: `WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,`
  - 1142: `WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,`
- **Mapa** (42 funções): 116 LvFrameMeter · 211 WinVersion · 231 TimerInitialize · 238 TimerGetCycles · 244 TimerGetSeconds · 259 FrameClock · 290 ReadCompositorTiming · 303 WaitUntil · 324 WaitForNextFrame · 367 LogFrameStats · 381 AnimationPriority · 402 EaseOutCubic · 407 EaseInCubic · 411 EaseOutQuint · 416 EaseInQuint · 421 EaseInOutCubic · 427 GetTickCount_Hook · 440 Sleep_Hook · 452 Lerp · 701 SetTimer_Hook · 723 KeepBarProc · 731 FindOwnTaskbar · 741 WatchKeepBar · 751 FindTaskbarForMonitor · 771 IsTaskbarEffectivelyHidden · 792 IsCursorAtMonitorEdge · 803 EdgeCheckThreadProc · 844 StartEdgeCheckThread · 853 StopEdgeCheckThread · 863 HookTaskbarSymbols · 892 GetModuleVersionInfo · 919 GetExplorerVersion · 947 EXPLORER_PATCHER_HOOK · 965 HookExplorerPatcherSymbols · 1008 IsExplorerPatcherModule · 1033 HandleLoadedExplorerPatcher · 1050 LoadLibraryExW_Hook · 1063 LoadSettings · 1091 Wh_ModInit · 1156 Wh_ModAfterInit · 1165 Wh_ModUninit · 1173 Wh_ModSettingsChanged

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
- **vsync.5 (21/12): quadros a mais no `WaitForNextFrame`.** O relógio soma um período se o instante calculado ainda é o do
  quadro anterior; quando o timer acordava um pouco cedo, um período não bastava e o mesmo quadro saía duas vezes (até 235 fps
  numa animação). O `if` virou `while`. **Medido:** 25 vezes mostrar e esconder: 7 quadros a mais antes, 0 depois; 367
  animações desde a instalação: 180 a 184 fps, nenhum quadro atrasado.
- **vsync.6 (22/12): espera quem está pendurado na barra (P-035).** Uma subclasse da barra (`KeepBarProc`, na linha dela) vê o
  timer 2 (esconder) e, com a propriedade `LvKeepBar` na janela, o adia de 50 em 50 ms, só enquanto o painel da ilha existe.
