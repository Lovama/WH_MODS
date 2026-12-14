# Taskbar Smooth Motion (lv) (`taskbar-smooth-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (1277 linhas) · versão 1.0-lv.3 · roda em `explorer.exe` · x86-64
- **O que faz:** Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, tudo pela GPU
- **Configurações** (9): `slideIcons`, `iconInOut`, `dockBackground`, `hoverSpring`, `runningIndicator`, `durationMs`, `hoverScale`, `pressScale`, `debugLog`
- **Ganchos e escutas** (6):
  - 262: `HHOOK hook = SetWindowsHookExW(`
  - 1216: `CTaskBand::GetTaskbarHost(void)const`
  - 1218: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 1220: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 1222: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 1225: `return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));`
- **Mapa** (43 funções): 56 LvHandlerFailed · 103 wf · 104 wfn · 105 wuc · 106 xaml · 107 xc · 108 xh · 109 xi · 110 xm · 118 Settings · 155 FindCurrentProcessTaskbarWnd · 174 GetTaskbarXamlRoot · 239 RunFromWindowThread · 294 FindChildByName · 318 FindChildOfType · 344 AnimationState · 352 Ms · 356 Snap · 365 StartElementAnimation · 394 SetCenter · 413 HasForeignTranslation · 427 AnimateTranslationFrom · 437 AnimateScaleFrom · 475 SnapScaleTo · 484 ResetFacades · 505 Rect · 509 TrackedButton · 525 TaskbarState · 556 RectOf · 572 FindTracked · 581 UpdateHoverScale · 593 CreatePointerHandlers · 647 AddPointerHandlers · 671 RemovePointerHandlers · 698 FillButtonParts · 721 SpawnGhost · 777 IsAnimatedButton · 784 IsElementShown · 795 AnimateDock · 825 AnimateIndicator · 856 ScanButtons · 986 OnLayoutUpdated · 1003 Attach · 1084 Detach · 1134 RetryTimerProc · 1156 ScheduleRetry · 1164 AttachOrRetry · 1179 TrayUI_StartTaskbar_Hook · 1190 LoadSettings · 1205 HookTaskbarSymbols · 1228 RunOnTaskbar · 1239 Wh_ModInit · 1249 Wh_ModAfterInit · 1254 Wh_ModBeforeUninit · 1266 Wh_ModUninit · 1270 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Armadilha que já derrubou o Explorer em laço (tela preta no boot):** um `BrushTransition` num `Border#BackgroundElement` que o tema DockLike pinta com `AcrylicBrush`. O XAML só faz transição entre `SolidColorBrush`. Nunca pôr transição de pincel num elemento que um tema do styler possa pintar com pincel não sólido. O `backgroundFade` foi removido (lv.2), e os tratadores de ponteiro têm proteção.
- **Pendente:** `hoverSpring` ainda é uma mola com overshoot (amortecimento 0,62), contra a regra. Perguntar ao dono antes de mudar.
- Quedas 0xc000027b em `Windows.UI.Xaml.dll+0x90d4d3` são falhas genéricas do XAML. Esta foi uma causa; ainda há outra aberta (ver `docs/PLANO.md`).
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- **lv.3 (2026-12-14):** a mola do hover saiu: `SnapScaleTo` muda o tamanho no quadro seguinte (o nome da configuração `hoverSpring` ficou, para não perder o valor). O deslize dos ícones usa EaseInOut cúbico (0.65,0 / 0.35,1).
