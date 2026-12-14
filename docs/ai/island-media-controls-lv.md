# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (25367 linhas) · versão 1.0.15-lv.15 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (37): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3322: `HHOOK hook = SetWindowsHookExW(`
  - 23957: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 24243: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 25204: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 25206: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 25208: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 25210: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 25215: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (653 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 260 LvHandlerFailed · 907 LvLogFrameBurst · 931 LvCardBegin · 936 LvCardMark · 946 LvCardEnd · 951 LvCardReport · 971 LvFrameNow · 1265 LvFreeOverlayBitmap · 4033 LvOpenProgressTable · 4046 LvCloseProgressTable · 4053 LvProcessAlive · 4062 LvReadConvertJob · 4090 LvConvertJobStamp · 4095 LvShowingConverter · 4251 RunMediaCommand · 10334 LvEnsurePointerLightTextures · 10395 LvPlacePointerLight · 10416 LvUpdateIslandLightBrushes · 10431 LvPlaceIslandLight · 10927 LvLower · 10933 LvExeStem · 10942 LvExeMatchesAumid · 10950 LvProcessPath · 10961 LvFindProcessPathForAumid · 10976 LvAppIconFor · 11046 LvWindowBelongsToAumid · 11071 LvActivateApp · 11100 LvActiveMediaAumid · 11105 LvOnSelectorClick · 11128 LvCreateSessionSelector · 11150 LvBuildSelectorItems · 11226 LvUpdateSessionSelector · 11288 LvArtZoomOpen · 11292 LvCloseArtZoom · 11298 LvZoomEase · 11304 LvDecodeCover · 11338 LvArtZoomProc · 11354 LvRunArtZoom · 11547 LvArtZoomThread · 11560 LvOpenArtZoom · 11592 LvStopArtZoom · 11605 LvCreateOpenAppTarget · 11642 LvCreateOpenAppTargets · 11648 LvUpdateOpenAppTargets · 13945 LvFullReservationExtent · 13953 LvApplyReservationScale · 13977 LvStopReservationRenderLoop · 13991 LvReservationClosed · 13995 LvRemoveClosedReservation · 14005 LvFinishReservationOpen · 14046 LvSetReservationTarget · 14076 LvReserveIslandAnchorSpaceFull · 17699 LvStopPopupOverlayWgcBackdrop · 17792 LvFreezePopupOverlayWgcCapture · 18410 LvCapturePopupBackdrop · 18443 LvPlanPopupBackdropCapture · 25179 TrayUI_StartTaskbar_Hook · 25195 HookTaskbarSymbols · 25221 Wh_ModInit · 25236 Wh_ModAfterInit · 25251 Wh_ModUninit · 25339 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 2140 linhas novas ou trocadas, em 109 trechos. Os maiores:
  - 10913–11694 (782): LvLower()
  - 18397–18627 (231): LvCapturePopupBackdrop()
  - 13920–14078 (159): ReserveIslandAnchorSpace()
  - 874–1012 (139): struct LvFrameClock
  - 10319–10436 (118): struct LvPointerLightGpu
  - 4004–4098 (95): struct LvProgressSlot
  - 3932–3985 (54): Apps that stopped playing leave the "already playing" list, 
  - 256–298 (43): LvHandlerFailed()
  - 17787–17828 (42): LvFreezePopupOverlayWgcCapture()
  - 10490–10527 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 22331–22363 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1412–1443 (32): struct LvAppIcon
  - 1255–1285 (31): LvFreeOverlayBitmap()
  - 3228–3254 (27): lv: the island no longer grows under the pointer; it glows i
  - 815–840 (26): struct IslandPointerHandlers
  - 13647–13671 (25): Every shell path is in the animated host's local coordinates
  - 14305–14326 (22): fromSlot = true;
  - 7186–7206 (21): StepPopupAnimationSpring()
  - 25051–25070 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7451–7469 (19): lv: the card shell's layers all share one contour. Build it 
  - 9769–9786 (18): surface.PointerEntered([](auto const& sender, input::Pointer
  - 19295–19312 (18): lv: time spent on the click, logged per stage.
  - 23572–23589 (18): g_transportLayoutToken = transportIsland.LayoutUpdated([](au
  - 17695–17711 (17): LvStopPopupOverlayWgcBackdrop()
- **Citado em:** `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 221 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Decisões do dono:** o vidro do cartão é ao vivo a vida toda (WGC + `WDA_EXCLUDEFROMCAPTURE`). As versões lv.3–lv.8 congelavam o fundo numa imagem e quebravam o fechamento; o dono nunca tira print com o cartão aberto. Hover com brilho, sem crescer; sem molas. A roda do mouse muda o volume, com o indicador do Windows.
- **DockLike:** a ilha fica no espaço reservado ao lado da bandeja. Com DockLike não há uma `Grid` em comum (a raiz é um `ScrollViewer`); por isso a posição vinda da bandeja não é presa na grade do host (lv.12).
- **Progresso:** com nada tocando, mostra a tabela `Local\lv-convert-progress` (conversões e o mod [Progresso na ilha](taskbar-progress-lv.md)).
- **Capa ampliada (lv.14):** o dono usa o modo fullsize. O clique na capa abre uma janela própria (DComp + D2D) com a imagem grande, EaseInOut 280 ms. Abrir o app fica no clique no título. Falta o dono ver.
- **Armadilha:** testada fora do Explorer, fica em 30 fps sem o primeiro plano.
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- **Efeito elástico desligado** (`Behavior.ClassicMorphScaleAnimation`=0, 2026-12-14, backup em `backups/`): com ele, o clique na barra de progresso rebatia ~7%. Sem ele, a física amortecida não passa do ponto. Reescrever o cartão com EaseInOut puro só se o dono pedir.
