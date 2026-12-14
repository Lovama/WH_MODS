# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (25407 linhas) · versão 1.0.15-lv.16 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (37): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 3358: `HHOOK hook = SetWindowsHookExW(`
  - 23993: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 24283: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 25244: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 25246: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 25248: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 25250: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 25255: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (655 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 261 LvHandlerFailed · 294 LvThreadStart · 310 LvThread · 943 LvLogFrameBurst · 967 LvCardBegin · 972 LvCardMark · 982 LvCardEnd · 987 LvCardReport · 1007 LvFrameNow · 1301 LvFreeOverlayBitmap · 4069 LvOpenProgressTable · 4082 LvCloseProgressTable · 4089 LvProcessAlive · 4098 LvReadConvertJob · 4126 LvConvertJobStamp · 4131 LvShowingConverter · 4287 RunMediaCommand · 10370 LvEnsurePointerLightTextures · 10431 LvPlacePointerLight · 10452 LvUpdateIslandLightBrushes · 10467 LvPlaceIslandLight · 10963 LvLower · 10969 LvExeStem · 10978 LvExeMatchesAumid · 10986 LvProcessPath · 10997 LvFindProcessPathForAumid · 11012 LvAppIconFor · 11082 LvWindowBelongsToAumid · 11107 LvActivateApp · 11136 LvActiveMediaAumid · 11141 LvOnSelectorClick · 11164 LvCreateSessionSelector · 11186 LvBuildSelectorItems · 11262 LvUpdateSessionSelector · 11324 LvArtZoomOpen · 11328 LvCloseArtZoom · 11334 LvZoomEase · 11340 LvDecodeCover · 11374 LvArtZoomProc · 11390 LvRunArtZoom · 11583 LvArtZoomThread · 11596 LvOpenArtZoom · 11628 LvStopArtZoom · 11641 LvCreateOpenAppTarget · 11678 LvCreateOpenAppTargets · 11684 LvUpdateOpenAppTargets · 13981 LvFullReservationExtent · 13989 LvApplyReservationScale · 14013 LvStopReservationRenderLoop · 14027 LvReservationClosed · 14031 LvRemoveClosedReservation · 14041 LvFinishReservationOpen · 14082 LvSetReservationTarget · 14112 LvReserveIslandAnchorSpaceFull · 17735 LvStopPopupOverlayWgcBackdrop · 17828 LvFreezePopupOverlayWgcCapture · 18446 LvCapturePopupBackdrop · 18479 LvPlanPopupBackdropCapture · 25219 TrayUI_StartTaskbar_Hook · 25235 HookTaskbarSymbols · 25261 Wh_ModInit · 25276 Wh_ModAfterInit · 25291 Wh_ModUninit · 25379 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 2183 linhas novas ou trocadas, em 110 trechos. Os maiores:
  - 10949–11730 (782): LvLower()
  - 18433–18663 (231): LvCapturePopupBackdrop()
  - 13956–14114 (159): ReserveIslandAnchorSpace()
  - 910–1048 (139): struct LvFrameClock
  - 10355–10472 (118): struct LvPointerLightGpu
  - 4040–4134 (95): struct LvProgressSlot
  - 256–334 (79): LvHandlerFailed()
  - 3968–4021 (54): Apps that stopped playing leave the "already playing" list, 
  - 17823–17864 (42): LvFreezePopupOverlayWgcCapture()
  - 10526–10563 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 2–36 (35): @id              island-media-controls-lv
  - 22367–22399 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1448–1479 (32): struct LvAppIcon
  - 1291–1321 (31): LvFreeOverlayBitmap()
  - 3264–3290 (27): lv: the island no longer grows under the pointer; it glows i
  - 851–876 (26): struct IslandPointerHandlers
  - 13683–13707 (25): Every shell path is in the animated host's local coordinates
  - 14341–14362 (22): fromSlot = true;
  - 7222–7242 (21): StepPopupAnimationSpring()
  - 25091–25110 (20): lv: the mouse wheel over the island turns the volume, in Win
  - 7487–7505 (19): lv: the card shell's layers all share one contour. Build it 
  - 9805–9822 (18): surface.PointerEntered([](auto const& sender, input::Pointer
  - 19331–19348 (18): lv: time spent on the click, logged per stage.
  - 23608–23625 (18): g_transportLayoutToken = transportIsland.LayoutUpdated([](au
  - 17731–17747 (17): LvStopPopupOverlayWgcBackdrop()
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
- `LvHandlerFailed` vem da peça `shared/lv-base.h` (bloco `// ==lv-shared lv-base==`): mudar lá e rodar `python tools/shared.py`.
- **Queda ao ligar o PC (corrigida em lv.16, 14/12):** o original cria o `DesktopWindowXamlSource` do cartão no timer da barra antes do 1º clique; com mídia tocando ao ligar, a animação de clique dos ícones da barra falhava (`GetElementVisual` E_ACCESSDENIED) e o Explorer caía. Agora o cartão nasce no 1º clique. Não voltar a criar o cartão adiantado.
- **(Histórico) Desligado em 14/12 (culpado):** com ele ligado, o Explorer cai nos primeiros ~2 min (XAML, `Taskbar.View.dll` 0x80070005 tratando o mouse) e o Windhawk mostra o toolkit. Ver o PLANO.
