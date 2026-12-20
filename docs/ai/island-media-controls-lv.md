# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26347 linhas) · versão 1.0.15-lv.20 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3392: `HHOOK hook = SetWindowsHookExW(`
  - 24925: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25215: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26182: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26184: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26186: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26188: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26193: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (697 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 264 LvHandlerFailed · 297 LvThreadStart · 313 LvThread · 717 LvEaseInOut · 723 LvFollow · 982 LvLogFrameBurst · 1006 LvCardBegin · 1011 LvCardMark · 1021 LvCardEnd · 1026 LvCardReport · 1046 LvFrameNow · 1343 LvFreeOverlayBitmap · 4103 LvOpenProgressTable · 4116 LvCloseProgressTable · 4123 LvProcessAlive · 4132 LvReadConvertJob · 4160 LvConvertJobStamp · 4165 LvShowingConverter · 4308 RunMediaCommand · 10371 LvEnsurePointerLightTextures · 10432 LvPlacePointerLight · 10453 LvUpdateIslandLightBrushes · 10468 LvPlaceIslandLight · 10964 LvLower · 10970 LvExeStem · 10979 LvExeMatchesAumid · 10987 LvProcessPath · 10998 LvFindProcessPathForAumid · 11013 LvAppIconFor · 11083 LvWindowBelongsToAumid · 11108 LvActivateApp · 11137 LvActiveMediaAumid · 11142 LvOnSelectorClick · 11165 LvCreateSessionSelector · 11187 LvBuildSelectorItems · 11263 LvUpdateSessionSelector · 11325 LvArtZoomOpen · 11329 LvCloseArtZoom · 11335 LvZoomEase · 11341 LvDecodeCover · 11375 LvArtZoomProc · 11391 LvRunArtZoom · 11584 LvArtZoomThread · 11597 LvOpenArtZoom · 11629 LvStopArtZoom · 11642 LvCreateOpenAppTarget · 11679 LvCreateOpenAppTargets · 11685 LvUpdateOpenAppTargets · 13958 LvFullReservationExtent · 13966 LvApplyReservationScale · 13990 LvStopReservationRenderLoop · 14004 LvReservationClosed · 14008 LvRemoveClosedReservation · 14018 LvFinishReservationOpen · 14060 LvSetReservationTarget · 14090 LvReserveIslandAnchorSpaceFull · 17719 LvStopPopupOverlayWgcBackdrop · 17812 LvFreezePopupOverlayWgcCapture · 18430 LvCapturePopupBackdrop · 18463 LvPlanPopupBackdropCapture · 23113 LvMicExeName · 23145 LvMicPackageName · 23166 LvMicProcessName · 23349 LvMicThreadProc · 23401 LvMicStartThread · 23409 LvMicStopThread · 23463 LvMicPillWidth · 23465 LvMicOnlyReservationScale · 23472 LvMicEase · 23477 LvMicReadDword · 23484 LvMicAccent · 23494 LvMakeMicVisual · 23521 LvMicPaintVisual · 23536 LvMicApplyLevel · 23545 LvMicApplyReveal · 23557 LvMicStopRendering · 23568 LvMicMeter · 23590 LvMicLevelLive · 23650 LvMicEnsureRendering · 23660 LvMicBeginPillFade · 23668 LvMicSetRevealTarget · 23682 LvMicHideTip · 23687 LvMicFillTip · 23701 LvMicShowTip · 23764 LvMicToggle · 23775 LvMicAttachHandlers · 23815 LvMicBuild · 23903 LvMicApplyMode · 23927 LvFinishMicOnlyOpen · 23937 LvMicRefreshUi · 23962 LvMicTeardownUi · 26157 TrayUI_StartTaskbar_Hook · 26173 HookTaskbarSymbols · 26199 Wh_ModInit · 26214 Wh_ModAfterInit · 26230 Wh_ModUninit · 26319 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3234 linhas novas ou trocadas, em 124 trechos. Os maiores:
  - 23014–23985 (972): struct LvAudioMeter
  - 10950–11731 (782): LvLower()
  - 18417–18647 (231): LvCapturePopupBackdrop()
  - 13927–14092 (166): ReserveIslandAnchorSpace()
  - 949–1087 (139): struct LvFrameClock
  - 10356–10473 (118): struct LvPointerLightGpu
  - 4074–4168 (95): struct LvProgressSlot
  - 259–340 (82): LvHandlerFailed()
  - 4002–4055 (54): Apps that stopped playing leave the "already playing" list, 
  - 17807–17848 (42): LvFreezePopupOverlayWgcCapture()
  - 10527–10564 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 710–742 (33): struct LvTween
  - 22326–22358 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1490–1521 (32): struct LvAppIcon
  - 3293–3324 (32): lv: the island no longer grows under the pointer; it glows i
  - 1333–1363 (31): LvFreeOverlayBitmap()
  - 890–915 (26): struct IslandPointerHandlers
  - 13654–13678 (25): Every shell path is in the animated host's local coordinates
  - 14284–14307 (24): lv: a position read from the tray's reserved slot is kept as
  - 14325–14346 (22): fromSlot = true;
  - 26029–26048 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7488–7506 (19): lv: the card shell's layers all share one contour. Build it 
  - 9806–9823 (18): surface.PointerEntered([](auto const& sender, input::Pointer
  - 19315–19332 (18): lv: time spent on the click, logged per stage.
- **Citado em:** `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 221 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Decisões do dono:** o vidro do cartão é ao vivo a vida toda (WGC + `WDA_EXCLUDEFROMCAPTURE`). As versões lv.3–lv.8 congelavam o fundo numa imagem e quebravam o fechamento; o dono nunca tira print com o cartão aberto. Hover com brilho, sem crescer; sem molas. A roda do mouse muda o volume, com o indicador do Windows.
- **DockLike:** a ilha fica no espaço reservado ao lado da bandeja. Com DockLike não há uma `Grid` em comum (a raiz é um `ScrollViewer`); por isso a posição vinda da bandeja não é presa na grade do host (lv.12).
- **Só música (lv.19, 19/12):** a ilha não mostra mais downloads, cópias nem conversões. O dono não gostou
  do contador dentro da ilha (lv.18) e pediu para separar: quem mostra agora é a pílula flutuante da
  [Barra de downloads](taskbar-progress-lv.md). A lv.19 é a lv.17 sem o bloco que lia a tabela
  `Local\lv-convert-progress` em `RefreshMediaState`. Não pôr progresso de volta na ilha sem o dono pedir.
- **Capa ampliada (lv.14):** o dono usa o modo fullsize. O clique na capa abre uma janela própria (DComp + D2D) com a imagem grande, EaseInOut 280 ms. Abrir o app fica no clique no título. Falta o dono ver.
- **Armadilha:** testada fora do Explorer, fica em 30 fps sem o primeiro plano.
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- **Efeito elástico desligado** (`Behavior.ClassicMorphScaleAnimation`=0, 2026-12-14, backup em `backups/`): com ele, o clique na barra de progresso rebatia ~7%. Sem ele, a física amortecida não passa do ponto. Reescrever o cartão com EaseInOut puro só se o dono pedir.
- `LvHandlerFailed` vem da peça `shared/lv-base.h` (bloco `// ==lv-shared lv-base==`): mudar lá e rodar `python tools/shared.py`.
- **Queda ao ligar o PC (corrigida em lv.16, 14/12):** o original cria o `DesktopWindowXamlSource` do cartão no timer da barra antes do 1º clique; com mídia tocando ao ligar, a animação de clique dos ícones da barra falhava (`GetElementVisual` E_ACCESSDENIED) e o Explorer caía. Agora o cartão nasce no 1º clique. Não voltar a criar o cartão adiantado.
- **(Histórico) Desligado em 14/12 (culpado):** com ele ligado, o Explorer cai nos primeiros ~2 min (XAML, `Taskbar.View.dll` 0x80070005 tratando o mouse) e o Windhawk mostra o toolkit. Ver o PLANO.

### Microfone na ilha (lv.17, ideia 2, 14/12)

- **Decisões do dono:** com mídia, um selo de microfone na ponta direita da ilha; sem mídia
  (e `HideWhenNoMedia`), uma ilha redonda só com o ícone (sem nome do app). Clique = mudo do
  microfone **todo** (todos os dispositivos de captura com sessão ativa + o padrão console e o
  de comunicação). Mudo = ícone riscado vermelho (`EC54`, `#FF5A5F`); ligado = cor de destaque
  do Tema. O ícone acende com a voz; hover mostra os apps (Popup de vidro, abre e fecha no
  mesmo quadro). Configuração `Behavior.ShowMicrophone` (ligada).
- **Detecção pelas sessões WASAPI de captura** (`LvMicEngine`, linha `LvMicThreadProc`):
  endpoints de captura ativos → `IAudioSessionManager2` → sessões em estado Active, menos o
  próprio processo e os sons do sistema. Tudo por notificação (sessão criada, estado mudou,
  dispositivo mudou, volume/mudo), sem consulta periódica.
  - **Não usar o registro do CapabilityAccessManager**: o ffmpeg (dshow) não aparece lá, e
    há registros "abertos" velhos (Xbox, NVIDIA Broadcast) de antes do boot.
  - Um app que segura o microfone o tempo todo (NVIDIA Broadcast) deixa o selo sempre aceso.
- **Nível:** `IAudioMeterInformation` lido no `CompositionTarget::Rendering`, só com o selo
  visível e sem mudo; dB → 0..1 por `(db+54)/42`, suavizado pelo tempo do quadro.
- **Ilha só com o microfone** (`g_lvMicOnly`): o espaço da bandeja abre só até
  `LvMicPillWidth()` (= altura) com a mesma animação de reserva; `LvFinishMicOnlyOpen`.
  Só nos modos não dinâmicos; nos modos vertical/circular o selo não entra.
- **Armadilha de teste:** a janela do app do Claude cobre o monitor → a ilha entende tela
  cheia e se esconde (`g_islandEnvironmentSuppressed`, opacidade 0). Clicar na área de
  trabalho antes. O clique/hover simulado (computer-use) não chega à ilha (nem na lv.16; só a
  roda chega): conferir clique e hover com o mouse de verdade.
- Teste: `ffmpeg -f dshow -i audio="Mic (K66)" -t 60 -f null -` grava o microfone.
- **lv.20 (19/12): sem molas** (pedido do dono). Helper `LvTween`/`LvFollow` (EaseInOut cúbico pelo tempo do
  quadro; alvo novo ou valor mexido de fora começa outro trecho de onde está):
  - painel abrindo/fechando (`StepPopupAnimationSpring`): 300 ms ÷ velocidade; `PopupProgress` sem a mistura
    com SmoothStep; sem a deformação "jelly" (`PopupElasticDeformation` = 0);
  - controles da ilha aparecendo (`g_dynamicTransportReveal`): 320 ms;
  - botões (apertar, soltar, o "não" sem mídia como alvos alternados): 160 ms (90 ms no tremor), os impulsos de
    velocidade foram tirados;
  - toque na barra de progresso: 110 ms apertando, 150 ms soltando;
  - disco recuando antes de girar (fase 3): EaseInOut até o ângulo de recuo, sem rebote.
  Fica a rampa de velocidade do disco (fase 5, crítica: não passa do ponto). Não visto na tela: TESTES.
