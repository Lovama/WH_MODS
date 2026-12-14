# Taskbar Smooth Motion (lv) (`taskbar-smooth-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (1252 linhas) · versão 1.0-lv.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, tudo pela GPU
- **Configurações** (9): `slideIcons`, `iconInOut`, `dockBackground`, `hoverSpring`, `runningIndicator`, `durationMs`, `hoverScale`, `pressScale`, `debugLog`
- **Ganchos e escutas** (6):
  - 237: `HHOOK hook = SetWindowsHookExW(`
  - 1191: `CTaskBand::GetTaskbarHost(void)const`
  - 1193: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 1195: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 1197: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 1200: `return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));`
- **Mapa** (42 funções): 78 wf · 79 wfn · 80 wuc · 81 xaml · 82 xc · 83 xh · 84 xi · 85 xm · 93 Settings · 130 FindCurrentProcessTaskbarWnd · 149 GetTaskbarXamlRoot · 214 RunFromWindowThread · 269 FindChildByName · 293 FindChildOfType · 319 AnimationState · 327 Ms · 331 Snap · 340 StartElementAnimation · 369 SetCenter · 388 HasForeignTranslation · 402 AnimateTranslationFrom · 412 AnimateScaleFrom · 450 SpringScaleTo · 460 ResetFacades · 481 Rect · 485 TrackedButton · 501 TaskbarState · 532 RectOf · 548 FindTracked · 557 UpdateHoverScale · 569 CreatePointerHandlers · 623 AddPointerHandlers · 647 RemovePointerHandlers · 674 FillButtonParts · 697 SpawnGhost · 753 IsAnimatedButton · 760 IsElementShown · 771 AnimateDock · 801 AnimateIndicator · 832 ScanButtons · 962 OnLayoutUpdated · 979 Attach · 1059 Detach · 1109 RetryTimerProc · 1131 ScheduleRetry · 1139 AttachOrRetry · 1154 TrayUI_StartTaskbar_Hook · 1165 LoadSettings · 1180 HookTaskbarSymbols · 1203 RunOnTaskbar · 1214 Wh_ModInit · 1224 Wh_ModAfterInit · 1229 Wh_ModBeforeUninit · 1241 Wh_ModUninit · 1245 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Armadilha que já derrubou o Explorer em laço (tela preta no boot):** um `BrushTransition` num `Border#BackgroundElement` que o tema DockLike pinta com `AcrylicBrush`. O XAML só faz transição entre `SolidColorBrush`. Nunca pôr transição de pincel num elemento que um tema do styler possa pintar com pincel não sólido. O `backgroundFade` foi removido (lv.2), e os tratadores de ponteiro têm proteção.
- **Pendente:** `hoverSpring` ainda é uma mola com overshoot (amortecimento 0,62), contra a regra. Perguntar ao dono antes de mudar.
- Quedas 0xc000027b em `Windows.UI.Xaml.dll+0x90d4d3` são falhas genéricas do XAML. Esta foi uma causa; ainda há outra aberta (ver `docs/PLANO.md`).
