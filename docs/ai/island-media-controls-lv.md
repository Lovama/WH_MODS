# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26441 linhas) · versão 1.0.15-lv.21 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3483: `HHOOK hook = SetWindowsHookExW(`
  - 25019: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25309: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26276: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26278: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26280: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26282: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26287: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (702 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 264 LvHandlerFailed · 297 LvThreadStart · 313 LvThread · 808 LvEaseInOut · 814 LvFollow · 1073 LvLogFrameBurst · 1097 LvCardBegin · 1102 LvCardMark · 1112 LvCardEnd · 1117 LvCardReport · 1137 LvFrameNow · 1434 LvFreeOverlayBitmap · 4194 LvOpenProgressTable · 4207 LvCloseProgressTable · 4214 LvProcessAlive · 4223 LvReadConvertJob · 4251 LvConvertJobStamp · 4256 LvShowingConverter · 4399 RunMediaCommand · 10462 LvEnsurePointerLightTextures · 10523 LvPlacePointerLight · 10544 LvUpdateIslandLightBrushes · 10559 LvPlaceIslandLight · 11055 LvLower · 11061 LvExeStem · 11070 LvExeMatchesAumid · 11078 LvProcessPath · 11089 LvFindProcessPathForAumid · 11104 LvAppIconFor · 11174 LvWindowBelongsToAumid · 11199 LvActivateApp · 11228 LvActiveMediaAumid · 11233 LvOnSelectorClick · 11256 LvCreateSessionSelector · 11278 LvBuildSelectorItems · 11354 LvUpdateSessionSelector · 11416 LvArtZoomOpen · 11420 LvCloseArtZoom · 11426 LvZoomEase · 11432 LvDecodeCover · 11466 LvArtZoomProc · 11482 LvRunArtZoom · 11675 LvArtZoomThread · 11688 LvOpenArtZoom · 11720 LvStopArtZoom · 11733 LvCreateOpenAppTarget · 11770 LvCreateOpenAppTargets · 11776 LvUpdateOpenAppTargets · 14049 LvFullReservationExtent · 14057 LvApplyReservationScale · 14081 LvStopReservationRenderLoop · 14095 LvReservationClosed · 14099 LvRemoveClosedReservation · 14109 LvFinishReservationOpen · 14151 LvSetReservationTarget · 14181 LvReserveIslandAnchorSpaceFull · 17813 LvStopPopupOverlayWgcBackdrop · 17906 LvFreezePopupOverlayWgcCapture · 18524 LvCapturePopupBackdrop · 18557 LvPlanPopupBackdropCapture · 23207 LvMicExeName · 23239 LvMicPackageName · 23260 LvMicProcessName · 23443 LvMicThreadProc · 23495 LvMicStartThread · 23503 LvMicStopThread · 23557 LvMicPillWidth · 23559 LvMicOnlyReservationScale · 23566 LvMicEase · 23571 LvMicReadDword · 23578 LvMicAccent · 23588 LvMakeMicVisual · 23615 LvMicPaintVisual · 23630 LvMicApplyLevel · 23639 LvMicApplyReveal · 23651 LvMicStopRendering · 23662 LvMicMeter · 23684 LvMicLevelLive · 23744 LvMicEnsureRendering · 23754 LvMicBeginPillFade · 23762 LvMicSetRevealTarget · 23776 LvMicHideTip · 23781 LvMicFillTip · 23795 LvMicShowTip · 23858 LvMicToggle · 23869 LvMicAttachHandlers · 23909 LvMicBuild · 23997 LvMicApplyMode · 24021 LvFinishMicOnlyOpen · 24031 LvMicRefreshUi · 24056 LvMicTeardownUi · 26251 TrayUI_StartTaskbar_Hook · 26267 HookTaskbarSymbols · 26293 Wh_ModInit · 26308 Wh_ModAfterInit · 26324 Wh_ModUninit · 26413 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3328 linhas novas ou trocadas, em 126 trechos. Os maiores:
  - 23108–24079 (972): struct LvAudioMeter
  - 11041–11822 (782): LvLower()
  - 18511–18741 (231): LvCapturePopupBackdrop()
  - 259–431 (173): LvHandlerFailed()
  - 14018–14183 (166): ReserveIslandAnchorSpace()
  - 1040–1178 (139): struct LvFrameClock
  - 10447–10564 (118): struct LvPointerLightGpu
  - 4165–4259 (95): struct LvProgressSlot
  - 4093–4146 (54): Apps that stopped playing leave the "already playing" list, 
  - 17901–17942 (42): LvFreezePopupOverlayWgcCapture()
  - 10618–10655 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 801–833 (33): struct LvTween
  - 22420–22452 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1581–1612 (32): struct LvAppIcon
  - 3384–3415 (32): lv: the island no longer grows under the pointer; it glows i
  - 1424–1454 (31): LvFreeOverlayBitmap()
  - 981–1006 (26): struct IslandPointerHandlers
  - 13745–13769 (25): Every shell path is in the animated host's local coordinates
  - 14375–14398 (24): lv: a position read from the tray's reserved slot is kept as
  - 14416–14437 (22): fromSlot = true;
  - 26123–26142 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7579–7597 (19): lv: the card shell's layers all share one contour. Build it 
  - 9897–9914 (18): surface.PointerEntered([](auto const& sender, input::Pointer
  - 19409–19426 (18): lv: time spent on the click, logged per stage.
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
- **lv.21 (20/12): medidor de quadros** no laço `OnPopupXamlRendering` (o painel aberto): `g_popupMeter`,
  `Begin` + `End` por guarda no fim de cada retorno, `Report(L"painel")` em `StopPopupXamlRenderLoop`. Precisa do
  `<cwchar>` antes da peça (`swprintf`). Ainda sem medida: clique e hover simulados não chegam à ilha; a primeira
  vez que o dono abrir o painel, a linha aparece no `lv-quadros.log`. Os outros laços (`Rendering` do disco,
  texto compacto, microfone, hover) ainda sem medidor.
