# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26399 linhas) · versão 1.0.15-lv.19 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3368: `HHOOK hook = SetWindowsHookExW(`
  - 24977: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25267: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26234: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26236: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26238: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26240: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26245: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (695 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 264 LvHandlerFailed · 297 LvThreadStart · 313 LvThread · 952 LvLogFrameBurst · 976 LvCardBegin · 981 LvCardMark · 991 LvCardEnd · 996 LvCardReport · 1016 LvFrameNow · 1310 LvFreeOverlayBitmap · 4079 LvOpenProgressTable · 4092 LvCloseProgressTable · 4099 LvProcessAlive · 4108 LvReadConvertJob · 4136 LvConvertJobStamp · 4141 LvShowingConverter · 4284 RunMediaCommand · 10367 LvEnsurePointerLightTextures · 10428 LvPlacePointerLight · 10449 LvUpdateIslandLightBrushes · 10464 LvPlaceIslandLight · 10960 LvLower · 10966 LvExeStem · 10975 LvExeMatchesAumid · 10983 LvProcessPath · 10994 LvFindProcessPathForAumid · 11009 LvAppIconFor · 11079 LvWindowBelongsToAumid · 11104 LvActivateApp · 11133 LvActiveMediaAumid · 11138 LvOnSelectorClick · 11161 LvCreateSessionSelector · 11183 LvBuildSelectorItems · 11259 LvUpdateSessionSelector · 11321 LvArtZoomOpen · 11325 LvCloseArtZoom · 11331 LvZoomEase · 11337 LvDecodeCover · 11371 LvArtZoomProc · 11387 LvRunArtZoom · 11580 LvArtZoomThread · 11593 LvOpenArtZoom · 11625 LvStopArtZoom · 11638 LvCreateOpenAppTarget · 11675 LvCreateOpenAppTargets · 11681 LvUpdateOpenAppTargets · 13984 LvFullReservationExtent · 13992 LvApplyReservationScale · 14016 LvStopReservationRenderLoop · 14030 LvReservationClosed · 14034 LvRemoveClosedReservation · 14044 LvFinishReservationOpen · 14086 LvSetReservationTarget · 14116 LvReserveIslandAnchorSpaceFull · 17745 LvStopPopupOverlayWgcBackdrop · 17838 LvFreezePopupOverlayWgcCapture · 18456 LvCapturePopupBackdrop · 18489 LvPlanPopupBackdropCapture · 23165 LvMicExeName · 23197 LvMicPackageName · 23218 LvMicProcessName · 23401 LvMicThreadProc · 23453 LvMicStartThread · 23461 LvMicStopThread · 23515 LvMicPillWidth · 23517 LvMicOnlyReservationScale · 23524 LvMicEase · 23529 LvMicReadDword · 23536 LvMicAccent · 23546 LvMakeMicVisual · 23573 LvMicPaintVisual · 23588 LvMicApplyLevel · 23597 LvMicApplyReveal · 23609 LvMicStopRendering · 23620 LvMicMeter · 23642 LvMicLevelLive · 23702 LvMicEnsureRendering · 23712 LvMicBeginPillFade · 23720 LvMicSetRevealTarget · 23734 LvMicHideTip · 23739 LvMicFillTip · 23753 LvMicShowTip · 23816 LvMicToggle · 23827 LvMicAttachHandlers · 23867 LvMicBuild · 23955 LvMicApplyMode · 23979 LvFinishMicOnlyOpen · 23989 LvMicRefreshUi · 24014 LvMicTeardownUi · 26209 TrayUI_StartTaskbar_Hook · 26225 HookTaskbarSymbols · 26251 Wh_ModInit · 26266 Wh_ModAfterInit · 26282 Wh_ModUninit · 26371 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3179 linhas novas ou trocadas, em 116 trechos. Os maiores:
  - 23066–24037 (972): struct LvAudioMeter
  - 10946–11727 (782): LvLower()
  - 18443–18673 (231): LvCapturePopupBackdrop()
  - 13953–14118 (166): ReserveIslandAnchorSpace()
  - 919–1057 (139): struct LvFrameClock
  - 10352–10469 (118): struct LvPointerLightGpu
  - 4050–4144 (95): struct LvProgressSlot
  - 259–340 (82): LvHandlerFailed()
  - 3978–4031 (54): Apps that stopped playing leave the "already playing" list, 
  - 17833–17874 (42): LvFreezePopupOverlayWgcCapture()
  - 10523–10560 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 22378–22410 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1457–1488 (32): struct LvAppIcon
  - 3269–3300 (32): lv: the island no longer grows under the pointer; it glows i
  - 1300–1330 (31): LvFreeOverlayBitmap()
  - 860–885 (26): struct IslandPointerHandlers
  - 13680–13704 (25): Every shell path is in the animated host's local coordinates
  - 14310–14333 (24): lv: a position read from the tray's reserved slot is kept as
  - 14351–14372 (22): fromSlot = true;
  - 7219–7239 (21): StepPopupAnimationSpring()
  - 26081–26100 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7484–7502 (19): lv: the card shell's layers all share one contour. Build it 
  - 9802–9819 (18): surface.PointerEntered([](auto const& sender, input::Pointer
  - 19341–19358 (18): lv: time spent on the click, logged per stage.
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
