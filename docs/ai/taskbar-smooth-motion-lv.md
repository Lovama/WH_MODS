# Taskbar Smooth Motion (lv) (`taskbar-smooth-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (1915 linhas) · versão 1.0-lv.8 · roda em `explorer.exe` · x86-64
- **O que faz:** Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, e um sinal ao lado do risco mostra quem está fazendo som; tudo pela GPU
- **Configurações** (9): `slideIcons`, `iconInOut`, `dockBackground`, `hoverSpring`, `soundSign`, `durationMs`, `hoverScale`, `pressScale`, `debugLog`
- **Ganchos e escutas** (6):
  - 133: `HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid`
  - 1849: `CTaskBand::GetTaskbarHost(void)const`
  - 1851: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 1853: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 1855: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 1858: `return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));`
- **Mapa** (62 funções): 68 LvThreadCall · 75 LvThreadCallMessage · 80 LvThreadCallHook · 99 LvOnWindowThread · 164 LvHandlerFailed · 191 LvThreadJob · 197 LvThreadStart · 213 LvThread · 257 wf · 258 wfn · 259 wuc · 260 xaml · 261 xc · 262 xh · 263 xi · 264 xm · 278 KnownFolder · 279 KnownFolders · 305 SameId · 307 ProcessPath · 318 ProcessHasId · 358 ShortcutTarget · 372 FromShortcut · 381 LvProcesses · 400 ProcessOfApp · 416 Settings · 453 FindCurrentProcessTaskbarWnd · 472 GetTaskbarXamlRoot · 539 FindChildByName · 563 FindChildOfType · 589 AnimationState · 597 Ms · 601 Snap · 610 StartElementAnimation · 639 SetCenter · 658 HasForeignTranslation · 672 AnimateTranslationFrom · 682 AnimateScaleFrom · 720 SnapScaleTo · 729 ResetFacades · 750 Rect · 756 Sound · 758 SoundSign · 767 TrackedButton · 784 TaskbarState · 815 RectOf · 844 FindTracked · 853 UpdateHoverScale · 865 CreatePointerHandlers · 919 AddPointerHandlers · 943 RemovePointerHandlers · 971 IsInside · 981 FillButtonParts · 1026 SpawnGhost · 1082 IsAnimatedButton · 1089 IsElementShown · 1100 AnimateDock · 1133 ReadIndicator · 1146 RemoveSign · 1158 UpdateSign · 1239 SoundWatch · 1249 SoundEvents · 1290 ISoundMeter · 1295 SoundLoop · 1429 StartSound · 1442 StopSound · 1453 ScanButtons · 1612 OnLayoutUpdated · 1629 Attach · 1714 Detach · 1767 RetryTimerProc · 1789 ScheduleRetry · 1797 AttachOrRetry · 1812 TrayUI_StartTaskbar_Hook · 1823 LoadSettings · 1838 HookTaskbarSymbols · 1861 RunOnTaskbar · 1872 Wh_ModInit · 1882 Wh_ModAfterInit · 1888 Wh_ModBeforeUninit · 1901 Wh_ModUninit · 1905 Wh_ModSettingsChanged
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
- **lv.8 (22/12): quem está fazendo som (ideia 87).** Três barrinhas (2 px, 3/5/4 px de altura) 3 px à direita do risco, da cor dele; caladas,
  viram três pontos mais fracos. Configuração `soundSign`.
  - **Desenho:** um visual de composição entregue ao botão (`SetElementChildVisual`; se já houver um de outro, não mexe), então não muda o layout e
    desliza com o botão. Lugar, cor e tamanho animam em 200 ms, o passo do risco do Windows. `Detach` tira tudo.
  - **Som:** linha "Barra: som", avisada pelo Windows (sessões, volume, saídas); sem som aberto, dorme. Com uma sessão ativa, mede o pico 2 vezes por
    segundo: há programa que deixa um som aberto e mudo. Some 2 s depois do último som. De quem é: peça `lv-som-app`, guardado por processo e botão.
  - O `endpointvolume.h` do compilador só declara o nome do `IAudioMeterInformation`: a interface está escrita aqui (`ISoundMeter`).
  - Teste: `som_barra.py` (toca, cala, volta, muda a frente, para).
- **lv.8: o risco esticava antes de encolher (P-046).** O Windows já anima o risco por cima do layout, que pula para a largura final; a nossa animação
  multiplicava a dele (16 → 37 → 6 px). Saiu, com a configuração `runningIndicator`. Medir de novo: `risco.py`.
- **lv.8: peças velhas de botões reciclados (P-049).** O Windows estaciona os botões de apps fechados perto de (−9300, −10000), guarda 4 e, do 5º app em
  diante, remonta o botão por dentro. O mod guardava ícone e risco para sempre e animava os antigos, já soltos. Agora `FillButtonParts` confere com
  `IsInside`. Botão estacionado: `RemoveSign` e sem nome. (`IsElementShown` ainda o conta como visível, limite de 20000: a animação de saída do ícone
  depende disso e não foi mexida.) Teste sem tomar o PC: `som_fundo.py`.
  - Depois de uma sessão de som nova, a lista é relida por 1,5 s: a mudança para "tocando" pode cair entre pegar a sessão e se registrar nela.
