# Taskbar Smooth Motion (lv) (`taskbar-smooth-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (1341 linhas) · versão 1.0-lv.6 · roda em `explorer.exe` · x86-64
- **O que faz:** Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, tudo pela GPU
- **Configurações** (9): `slideIcons`, `iconInOut`, `dockBackground`, `hoverSpring`, `runningIndicator`, `durationMs`, `hoverScale`, `pressScale`, `debugLog`
- **Ganchos e escutas** (6):
  - 298: `HHOOK hook = SetWindowsHookExW(`
  - 1280: `CTaskBand::GetTaskbarHost(void)const`
  - 1282: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 1284: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 1286: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 1289: `return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));`
- **Mapa** (45 funções): 57 LvHandlerFailed · 84 LvThreadJob · 90 LvThreadStart · 106 LvThread · 139 wf · 140 wfn · 141 wuc · 142 xaml · 143 xc · 144 xh · 145 xi · 146 xm · 154 Settings · 191 FindCurrentProcessTaskbarWnd · 210 GetTaskbarXamlRoot · 275 RunFromWindowThread · 330 FindChildByName · 354 FindChildOfType · 380 AnimationState · 388 Ms · 392 Snap · 401 StartElementAnimation · 430 SetCenter · 449 HasForeignTranslation · 463 AnimateTranslationFrom · 473 AnimateScaleFrom · 511 SnapScaleTo · 520 ResetFacades · 541 Rect · 545 TrackedButton · 561 TaskbarState · 592 RectOf · 621 FindTracked · 630 UpdateHoverScale · 642 CreatePointerHandlers · 696 AddPointerHandlers · 720 RemovePointerHandlers · 747 FillButtonParts · 785 SpawnGhost · 841 IsAnimatedButton · 848 IsElementShown · 859 AnimateDock · 889 AnimateIndicator · 920 ScanButtons · 1050 OnLayoutUpdated · 1067 Attach · 1148 Detach · 1198 RetryTimerProc · 1220 ScheduleRetry · 1228 AttachOrRetry · 1243 TrayUI_StartTaskbar_Hook · 1254 LoadSettings · 1269 HookTaskbarSymbols · 1292 RunOnTaskbar · 1303 Wh_ModInit · 1313 Wh_ModAfterInit · 1318 Wh_ModBeforeUninit · 1330 Wh_ModUninit · 1334 Wh_ModSettingsChanged
- **Citado em:** `docs/TESTES.md`: 539 (Taskbar Smooth Motion (lv) 1.0-lv.5 (202) · `docs/HISTORICO.md`: 316 (15–16/12: queda ao ligar, vazamento anti)

<!-- /auto -->

## Notas

- **Armadilha que já derrubou o Explorer em laço (tela preta no boot):** um `BrushTransition` num `Border#BackgroundElement` que o tema DockLike pinta com `AcrylicBrush`. O XAML só faz transição entre `SolidColorBrush`. Nunca pôr transição de pincel num elemento que um tema do styler possa pintar com pincel não sólido. O `backgroundFade` foi removido (lv.2), e os tratadores de ponteiro têm proteção.
- **Pendente:** `hoverSpring` ainda é uma mola com overshoot (amortecimento 0,62), contra a regra. Perguntar ao dono antes de mudar.
- Quedas 0xc000027b em `Windows.UI.Xaml.dll+0x90d4d3` são falhas genéricas do XAML. Esta foi uma causa; ainda há outra aberta (ver `docs/PLANO.md`).
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- **lv.3 (2026-12-14):** a mola do hover saiu: `SnapScaleTo` muda o tamanho no quadro seguinte (o nome da configuração `hoverSpring` ficou, para não perder o valor). O deslize dos ícones usa EaseInOut cúbico (0.65,0 / 0.35,1).
- `LvHandlerFailed` vem da peça `shared/lv-base.h` (bloco `// ==lv-shared lv-base==`): mudar lá e rodar `python tools/shared.py`.
- **lv.5 (2026-12-15): a queda ao ligar o PC (0xc000027b em `Windows.UI.Xaml.dll+0x90d4d3`, E_ACCESSDENIED).**
  O próprio Windows anima o aperto do ícone pelo visual dele (`TaskListButton::UpdateIsPressed` →
  `SharedAnimations::StartItemPressedScaleAnimation` → `ElementCompositionPreview::GetElementVisual`).
  O XAML não deixa usar os dois jeitos no mesmo elemento: se o mod usa antes as propriedades do
  `UIElement` (`StartAnimation`/`CenterPoint`, o aumento do hover), o `GetElementVisual` do Windows
  falha e o Explorer cai. Só acontecia logo depois de o Explorer abrir, porque o mod tocava o ícone
  primeiro (no uso normal o Windows já tinha pegado o visual, e o mod caía no visual sozinho).
  Correção: o ícone e o indicador vão para `g_handoutElements` em `FillButtonParts` e são animados
  sempre pelo visual. **Armadilha:** a chave da lista é o ponteiro `IUIElement`
  (`get_abi(x.as<UIElement>())`); o ponteiro de um `FrameworkElement` é outra interface e nunca
  bate (a lv.4 errou nisso e não corrigiu nada).
  Achado eliminando mods com `tools/test/clique-barra.ps1` (reinicia o Explorer e aperta um botão):
  todos ligados = queda sempre; sem este mod ou com `hoverSpring` desligado = nenhuma; lv.5 com
  tudo ligado = 6 reinícios sem queda.
- **lv.6 (20/12): a tremida ao abrir/fechar um app (PROBLEMAS P-017).** `RectOf` usava `TransformToVisual` do
  próprio botão, que conta a `Translation` que este mod anima: com um ícone deslizando, a passada seguinte o via
  fora do lugar e mandava de volta (+22/-22 px). Agora: `TransformToVisual` do **pai** + `ActualOffset` do elemento
  (só layout). Medido: abrir/fechar o Paint só alarga/estreita o fundo, sem vai e vem. **Para medir de novo:**
  `debugLog` nas configurações **e** `LoggingEnabled=1` na chave do mod, depois `python tools/test/dbwin.py 15
  Layout Dock`; desligar os dois no fim. Não tentar "segurar até assentar" (testado e jogado fora: piorava).
