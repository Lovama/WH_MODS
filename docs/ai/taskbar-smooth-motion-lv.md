# Taskbar Smooth Motion (lv) (`taskbar-smooth-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (1393 linhas) · versão 1.0-lv.7 · roda em `explorer.exe` · x86-64
- **O que faz:** Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, tudo pela GPU
- **Configurações** (9): `slideIcons`, `iconInOut`, `dockBackground`, `hoverSpring`, `runningIndicator`, `durationMs`, `hoverScale`, `pressScale`, `debugLog`
- **Ganchos e escutas** (6):
  - 131: `HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid`
  - 1332: `CTaskBand::GetTaskbarHost(void)const`
  - 1334: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 1336: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 1338: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 1341: `return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));`
- **Mapa** (47 funções): 66 LvThreadCall · 73 LvThreadCallMessage · 78 LvThreadCallHook · 97 LvOnWindowThread · 162 LvHandlerFailed · 189 LvThreadJob · 195 LvThreadStart · 211 LvThread · 244 wf · 245 wfn · 246 wuc · 247 xaml · 248 xc · 249 xh · 250 xi · 251 xm · 259 Settings · 296 FindCurrentProcessTaskbarWnd · 315 GetTaskbarXamlRoot · 382 FindChildByName · 406 FindChildOfType · 432 AnimationState · 440 Ms · 444 Snap · 453 StartElementAnimation · 482 SetCenter · 501 HasForeignTranslation · 515 AnimateTranslationFrom · 525 AnimateScaleFrom · 563 SnapScaleTo · 572 ResetFacades · 593 Rect · 597 TrackedButton · 613 TaskbarState · 644 RectOf · 673 FindTracked · 682 UpdateHoverScale · 694 CreatePointerHandlers · 748 AddPointerHandlers · 772 RemovePointerHandlers · 799 FillButtonParts · 837 SpawnGhost · 893 IsAnimatedButton · 900 IsElementShown · 911 AnimateDock · 941 AnimateIndicator · 972 ScanButtons · 1102 OnLayoutUpdated · 1119 Attach · 1200 Detach · 1250 RetryTimerProc · 1272 ScheduleRetry · 1280 AttachOrRetry · 1295 TrayUI_StartTaskbar_Hook · 1306 LoadSettings · 1321 HookTaskbarSymbols · 1344 RunOnTaskbar · 1355 Wh_ModInit · 1365 Wh_ModAfterInit · 1370 Wh_ModBeforeUninit · 1382 Wh_ModUninit · 1386 Wh_ModSettingsChanged
- **Citado em:** `docs/TESTES-antigos.md`: 542 (Taskbar Smooth Motion (lv) 1.0-lv.5 (202) · `docs/HISTORICO.md`: 316 (15–16/12: queda ao ligar, vazamento anti)

<!-- /auto -->

## Notas

- **Armadilha que já derrubou o Explorer em laço (tela preta no boot):** um `BrushTransition` num `Border#BackgroundElement` que o tema DockLike pinta com `AcrylicBrush`. O XAML só faz transição entre `SolidColorBrush`. Nunca pôr transição de pincel num elemento que um tema do styler possa pintar com pincel não sólido. O `backgroundFade` foi removido (lv.2), e os tratadores de ponteiro têm proteção.
- Quedas 0xc000027b em `Windows.UI.Xaml.dll+0x90d4d3` são falhas genéricas do XAML. Esta foi uma das causas (as outras: P-001 e P-005).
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
- **lv.7 (21/12): mexer na barra só pelo laço de mensagens** (peça `lv-na-linha`, no lugar do `SendMessage` + gancho).
  Dentro do `SendMessage` de outra linha o código podia rodar no meio de um layout do XAML; tirar um elemento ali derruba o
  Explorer (PROBLEMAS P-020; quem caía era a ilha, a troca aqui é a mesma).
