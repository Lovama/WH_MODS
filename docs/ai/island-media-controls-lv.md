# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26632 linhas) · versão 1.0.15-lv.18 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3382: `HHOOK hook = SetWindowsHookExW(`
  - 25170: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25460: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26467: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26469: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26471: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26473: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26478: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (697 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 264 LvHandlerFailed · 297 LvThreadStart · 313 LvThread · 960 LvLogFrameBurst · 984 LvCardBegin · 989 LvCardMark · 999 LvCardEnd · 1004 LvCardReport · 1024 LvFrameNow · 1318 LvFreeOverlayBitmap · 4107 LvOpenProgressTable · 4120 LvCloseProgressTable · 4127 LvProcessAlive · 4139 LvJobIconBytes · 4202 LvParseJobDetail · 4222 LvReadConvertJob · 4250 LvConvertJobStamp · 4255 LvShowingConverter · 4427 RunMediaCommand · 10510 LvEnsurePointerLightTextures · 10571 LvPlacePointerLight · 10592 LvUpdateIslandLightBrushes · 10607 LvPlaceIslandLight · 11103 LvLower · 11109 LvExeStem · 11118 LvExeMatchesAumid · 11126 LvProcessPath · 11137 LvFindProcessPathForAumid · 11152 LvAppIconFor · 11222 LvWindowBelongsToAumid · 11247 LvActivateApp · 11276 LvActiveMediaAumid · 11281 LvOnSelectorClick · 11304 LvCreateSessionSelector · 11326 LvBuildSelectorItems · 11402 LvUpdateSessionSelector · 11464 LvArtZoomOpen · 11468 LvCloseArtZoom · 11474 LvZoomEase · 11480 LvDecodeCover · 11514 LvArtZoomProc · 11530 LvRunArtZoom · 11723 LvArtZoomThread · 11736 LvOpenArtZoom · 11768 LvStopArtZoom · 11781 LvCreateOpenAppTarget · 11818 LvCreateOpenAppTargets · 11824 LvUpdateOpenAppTargets · 14127 LvFullReservationExtent · 14135 LvApplyReservationScale · 14159 LvStopReservationRenderLoop · 14173 LvReservationClosed · 14177 LvRemoveClosedReservation · 14187 LvFinishReservationOpen · 14229 LvSetReservationTarget · 14259 LvReserveIslandAnchorSpaceFull · 17888 LvStopPopupOverlayWgcBackdrop · 17981 LvFreezePopupOverlayWgcCapture · 18599 LvCapturePopupBackdrop · 18632 LvPlanPopupBackdropCapture · 23308 LvMicExeName · 23340 LvMicPackageName · 23361 LvMicProcessName · 23544 LvMicThreadProc · 23596 LvMicStartThread · 23604 LvMicStopThread · 23658 LvMicPillWidth · 23660 LvMicOnlyReservationScale · 23667 LvMicEase · 23672 LvMicReadDword · 23679 LvMicAccent · 23689 LvMakeMicVisual · 23716 LvMicPaintVisual · 23731 LvMicApplyLevel · 23740 LvMicApplyReveal · 23752 LvMicStopRendering · 23763 LvMicMeter · 23785 LvMicLevelLive · 23845 LvMicEnsureRendering · 23855 LvMicBeginPillFade · 23863 LvMicSetRevealTarget · 23877 LvMicHideTip · 23882 LvMicFillTip · 23896 LvMicShowTip · 23959 LvMicToggle · 23970 LvMicAttachHandlers · 24010 LvMicBuild · 24098 LvMicApplyMode · 24122 LvFinishMicOnlyOpen · 24132 LvMicRefreshUi · 24157 LvMicTeardownUi · 26442 TrayUI_StartTaskbar_Hook · 26458 HookTaskbarSymbols · 26484 Wh_ModInit · 26499 Wh_ModAfterInit · 26515 Wh_ModUninit · 26604 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3413 linhas novas ou trocadas, em 127 trechos. Os maiores:
  - 23209–24180 (972): struct LvAudioMeter
  - 11089–11870 (782): LvLower()
  - 18586–18816 (231): LvCapturePopupBackdrop()
  - 4078–4258 (181): struct LvProgressSlot
  - 14096–14261 (166): ReserveIslandAnchorSpace()
  - 927–1065 (139): struct LvFrameClock
  - 10495–10612 (118): struct LvPointerLightGpu
  - 259–340 (82): LvHandlerFailed()
  - 4006–4059 (54): Apps that stopped playing leave the "already playing" list, 
  - 24563–24611 (49): lv: the task counter: [55%] | 12,4 MB/s / faltam 2 min. Hidd
  - 17976–18017 (42): LvFreezePopupOverlayWgcCapture()
  - 10666–10703 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 25539–25572 (34): lv: a task shows the counter instead of title and artist. Th
  - 22521–22553 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1465–1496 (32): struct LvAppIcon
  - 3283–3314 (32): lv: the island no longer grows under the pointer; it glows i
  - 1308–1338 (31): LvFreeOverlayBitmap()
  - 4357–4387 (31): Shown as a track: no artwork, no skipping or seeking, the ba
  - 868–893 (26): struct IslandPointerHandlers
  - 13823–13847 (25): Every shell path is in the animated host's local coordinates
  - 14453–14476 (24): lv: a position read from the tray's reserved slot is kept as
  - 14494–14515 (22): fromSlot = true;
  - 3757–3777 (21): SnapshotMediaForUi()
  - 7362–7382 (21): StepPopupAnimationSpring()
- **Citado em:** `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 221 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Decisões do dono:** o vidro do cartão é ao vivo a vida toda (WGC + `WDA_EXCLUDEFROMCAPTURE`). As versões lv.3–lv.8 congelavam o fundo numa imagem e quebravam o fechamento; o dono nunca tira print com o cartão aberto. Hover com brilho, sem crescer; sem molas. A roda do mouse muda o volume, com o indicador do Windows.
- **DockLike:** a ilha fica no espaço reservado ao lado da bandeja. Com DockLike não há uma `Grid` em comum (a raiz é um `ScrollViewer`); por isso a posição vinda da bandeja não é presa na grade do host (lv.12).
- **Progresso:** com nada tocando, mostra a tabela `Local\lv-convert-progress` (conversões e o mod [Progresso na ilha](taskbar-progress-lv.md)).
- **Contador (lv.18, 19/12, opção C escolhida pelo dono entre anel/fio/contador):** uma tarefa da tabela não
  aparece mais como faixa: no lugar da capa, o ícone do programa dono da linha (`LvJobIconBytes`, pelo pid);
  no lugar de título e artista, `Island_LvJob`: porcentagem (14 px, números tabulares) | divisória | duas
  linhas (velocidade / tempo que falta). Pronto = ✓ na cor do Tema + "Pronto" + nome; falhou = ícone de
  erro + "Falhou". Os campos vêm do `detail` (ver `docs/CONEXOES.md`); `MediaState`/`MediaUiSnapshot`
  ganharam `lvJob*`. Título e artista escondidos ficam fixos para a porcentagem não disparar o deslize do
  texto. Falta o dono ver (a barra estava escondida pelo jogo no teste).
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
