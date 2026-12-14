# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (25311 linhas) · versão 1.0.15-lv.14 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (37): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3297: `HHOOK hook = SetWindowsHookExW(`
  - 23901: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 24187: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 25148: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 25150: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 25152: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 25154: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 25159: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (652 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 882 LvLogFrameBurst · 906 LvCardBegin · 911 LvCardMark · 921 LvCardEnd · 926 LvCardReport · 946 LvFrameNow · 1240 LvFreeOverlayBitmap · 4008 LvOpenProgressTable · 4021 LvCloseProgressTable · 4028 LvProcessAlive · 4037 LvReadConvertJob · 4065 LvConvertJobStamp · 4070 LvShowingConverter · 4226 RunMediaCommand · 10302 LvEnsurePointerLightTextures · 10363 LvPlacePointerLight · 10384 LvUpdateIslandLightBrushes · 10399 LvPlaceIslandLight · 10895 LvLower · 10901 LvExeStem · 10910 LvExeMatchesAumid · 10918 LvProcessPath · 10929 LvFindProcessPathForAumid · 10944 LvAppIconFor · 11014 LvWindowBelongsToAumid · 11039 LvActivateApp · 11068 LvActiveMediaAumid · 11073 LvOnSelectorClick · 11096 LvCreateSessionSelector · 11118 LvBuildSelectorItems · 11190 LvUpdateSessionSelector · 11252 LvArtZoomOpen · 11256 LvCloseArtZoom · 11262 LvZoomEase · 11268 LvDecodeCover · 11302 LvArtZoomProc · 11318 LvRunArtZoom · 11511 LvArtZoomThread · 11524 LvOpenArtZoom · 11556 LvStopArtZoom · 11569 LvCreateOpenAppTarget · 11604 LvCreateOpenAppTargets · 11610 LvUpdateOpenAppTargets · 13906 LvFullReservationExtent · 13914 LvApplyReservationScale · 13938 LvStopReservationRenderLoop · 13952 LvReservationClosed · 13956 LvRemoveClosedReservation · 13966 LvFinishReservationOpen · 14007 LvSetReservationTarget · 14037 LvReserveIslandAnchorSpaceFull · 17660 LvStopPopupOverlayWgcBackdrop · 17753 LvFreezePopupOverlayWgcCapture · 18370 LvCapturePopupBackdrop · 18403 LvPlanPopupBackdropCapture · 25123 TrayUI_StartTaskbar_Hook · 25139 HookTaskbarSymbols · 25165 Wh_ModInit · 25180 Wh_ModAfterInit · 25195 Wh_ModUninit · 25283 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 2059 linhas novas ou trocadas, em 94 trechos. Os maiores:
  - 10881–11656 (776): LvLower()
  - 18357–18587 (231): LvCapturePopupBackdrop()
  - 13881–14039 (159): ReserveIslandAnchorSpace()
  - 849–987 (139): struct LvFrameClock
  - 10287–10404 (118): struct LvPointerLightGpu
  - 3979–4073 (95): struct LvProgressSlot
  - 3907–3960 (54): Apps that stopped playing leave the "already playing" list, 
  - 17748–17789 (42): LvFreezePopupOverlayWgcCapture()
  - 10458–10495 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 1387–1418 (32): struct LvAppIcon
  - 1230–1260 (31): LvFreeOverlayBitmap()
  - 3203–3229 (27): lv: the island no longer grows under the pointer; it glows i
  - 790–815 (26): struct IslandPointerHandlers
  - 13608–13632 (25): Every shell path is in the animated host's local coordinates
  - 14266–14287 (22): fromSlot = true;
  - 7161–7181 (21): StepPopupAnimationSpring()
  - 24995–25014 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7426–7444 (19): lv: the card shell's layers all share one contour. Build it 
  - 19255–19272 (18): lv: time spent on the click, logged per stage.
  - 17656–17672 (17): LvStopPopupOverlayWgcBackdrop()
  - 19032–19048 (17): PopupBackdropOverlayMaxAlpha()
  - 156–171 (16): - PopupElasticity: 20
  - 3836–3851 (16): struct LvSessionEntry
  - 4172–4186 (15): Shown as a track: no artwork, no skipping or seeking, the ba
- **Citado em:** `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 221 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Decisões do dono:** o vidro do cartão é ao vivo a vida toda (WGC + `WDA_EXCLUDEFROMCAPTURE`). As versões lv.3–lv.8 congelavam o fundo numa imagem e quebravam o fechamento; o dono nunca tira print com o cartão aberto. Hover com brilho, sem crescer; sem molas. A roda do mouse muda o volume, com o indicador do Windows.
- **DockLike:** a ilha fica no espaço reservado ao lado da bandeja. Com DockLike não há uma `Grid` em comum (a raiz é um `ScrollViewer`); por isso a posição vinda da bandeja não é presa na grade do host (lv.12).
- **Progresso:** com nada tocando, mostra a tabela `Local\lv-convert-progress` (conversões e o mod [Progresso na ilha](taskbar-progress-lv.md)).
- **Capa ampliada (lv.14):** o dono usa o modo fullsize. O clique na capa abre uma janela própria (DComp + D2D) com a imagem grande, EaseInOut 280 ms. Abrir o app fica no clique no título. Falta o dono ver.
- **Armadilha:** testada fora do Explorer, fica em 30 fps sem o primeiro plano.
