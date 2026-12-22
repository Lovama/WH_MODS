# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26647 linhas) · versão 1.0.15-lv.23 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 338: `HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid`
  - 25222: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25512: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26482: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26484: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26486: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26488: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26493: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (711 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 280 LvThreadCallMessage · 285 LvThreadCallHook · 304 LvOnWindowThread · 369 LvHandlerFailed · 402 LvThreadStart · 418 LvThread · 913 LvEaseInOut · 919 LvFollow · 1178 LvLogFrameBurst · 1202 LvCardBegin · 1207 LvCardMark · 1217 LvCardEnd · 1222 LvCardReport · 1242 LvFrameNow · 1539 LvFreeOverlayBitmap · 4347 RunMediaCommand · 6947 LvGlowEdge · 6952 LvGlowLobeColumns · 6971 LvPutGlowPixel · 6978 LvClearGlowPixels · 6992 LvForgetGlowTextures · 10434 LvEnsurePointerLightTextures · 10495 LvPlacePointerLight · 10516 LvUpdateIslandLightBrushes · 10531 LvPlaceIslandLight · 11022 LvLower · 11028 LvExeStem · 11037 LvExeMatchesAumid · 11045 LvProcessPath · 11056 LvFindProcessPathForAumid · 11071 LvAppIconFor · 11141 LvWindowBelongsToAumid · 11166 LvActivateApp · 11194 LvActiveMediaAumid · 11199 LvOnSelectorClick · 11222 LvCreateSessionSelector · 11244 LvBuildSelectorItems · 11320 LvUpdateSessionSelector · 11382 LvArtZoomOpen · 11386 LvCloseArtZoom · 11392 LvZoomEase · 11398 LvDecodeCover · 11432 LvArtZoomProc · 11448 LvRunArtZoom · 11641 LvArtZoomThread · 11654 LvOpenArtZoom · 11686 LvStopArtZoom · 11699 LvCreateOpenAppTarget · 11736 LvCreateOpenAppTargets · 11742 LvUpdateOpenAppTargets · 12879 LvProgressHighlightKey · 12903 LvPopupProgressVisuals · 14086 LvFullReservationExtent · 14094 LvApplyReservationScale · 14118 LvStopReservationRenderLoop · 14132 LvReservationClosed · 14136 LvRemoveClosedReservation · 14146 LvFinishReservationOpen · 14154 LvTaskbarOffScreen · 14206 LvSetReservationTarget · 14236 LvReserveIslandAnchorSpaceFull · 15514 LvSetText · 15951 LvPopupKeepsMoving · 17371 LvWgcShouldDraw · 18023 LvStopPopupOverlayWgcBackdrop · 18117 LvFreezePopupOverlayWgcCapture · 18742 LvCapturePopupBackdrop · 18775 LvPlanPopupBackdropCapture · 23410 LvMicExeName · 23442 LvMicPackageName · 23463 LvMicProcessName · 23646 LvMicThreadProc · 23698 LvMicStartThread · 23706 LvMicStopThread · 23760 LvMicPillWidth · 23762 LvMicOnlyReservationScale · 23769 LvMicEase · 23774 LvMicReadDword · 23781 LvMicAccent · 23791 LvMakeMicVisual · 23818 LvMicPaintVisual · 23833 LvMicApplyLevel · 23842 LvMicApplyReveal · 23854 LvMicStopRendering · 23865 LvMicMeter · 23887 LvMicLevelLive · 23947 LvMicEnsureRendering · 23957 LvMicBeginPillFade · 23965 LvMicSetRevealTarget · 23979 LvMicHideTip · 23984 LvMicFillTip · 23998 LvMicShowTip · 24061 LvMicToggle · 24072 LvMicAttachHandlers · 24112 LvMicBuild · 24200 LvMicApplyMode · 24224 LvFinishMicOnlyOpen · 24234 LvMicRefreshUi · 24259 LvMicTeardownUi · 26455 TrayUI_StartTaskbar_Hook · 26473 HookTaskbarSymbols · 26499 Wh_ModInit · 26514 Wh_ModAfterInit · 26530 Wh_ModUninit · 26619 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3955 linhas novas ou trocadas, em 150 trechos. Os maiores:
  - 23311–24282 (972): struct LvAudioMeter
  - 11010–11790 (781): LvLower()
  - 259–536 (278): struct LvThreadCall
  - 18729–18959 (231): LvCapturePopupBackdrop()
  - 12863–13055 (193): struct LvPopupProgressFrame
  - 14055–14238 (184): ReserveIslandAnchorSpace()
  - 7011–7171 (161): std::abs()
  - 1145–1283 (139): struct LvFrameClock
  - 10419–10536 (118): struct LvPointerLightGpu
  - 17370–17448 (79): lv: true if this frame has to be drawn (see LvWgcSeen). Unde
  - 6933–6996 (64): struct LvGlowColumns
  - 4136–4189 (54): Apps that stopped playing leave the "already playing" list, 
  - 18112–18153 (42): LvFreezePopupOverlayWgcCapture()
  - 10590–10627 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 16028–16065 (38): lv: with the card open and still, a frame touches only what 
  - 2–36 (35): @id              island-media-controls-lv
  - 906–938 (33): struct LvTween
  - 22623–22655 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1610–1641 (32): struct LvWgcLook
  - 1718–1749 (32): struct LvAppIcon
  - 3515–3546 (32): lv: the island no longer grows under the pointer; it glows i
  - 1529–1559 (31): LvFreeOverlayBitmap()
  - 1086–1111 (26): struct IslandPointerHandlers
  - 13782–13806 (25): Every shell path is in the animated host's local coordinates
  - 14430–14453 (24): lv: a position read from the tray's reserved slot is kept as
- **Citado em:** `docs/TESTES-antigos.md`: 8 (island-media-controls-lv (1.0.15-lv.10, ), 224 (Conexões (2026-12-12): Tema, Espiar com )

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
  `<cwchar>` antes da peça (`swprintf`). Medido por
  `tools/test/ilha.py`, que chama o painel por dentro (clique simulado não chega à ilha). Os outros laços (`Rendering` do disco,
  texto compacto, microfone, hover) ainda sem medidor.
- **lv.22 e lv.23 (21/12).** Só velocidade e quedas; o visual é o mesmo.
  - **Vidro do painel:** até 180 quadros/s, só quando algo muda atrás; com a tela apagada o painel fecha. A ilha não lê mais a
    tabela do conversor (sobra da lv.19).
  - **Queda do Explorer (PROBLEMAS P-020):** trocar a DLL (instalar) com a barra escondida caía sempre: a ilha era tirada da
    barra dentro de um `SendMessage`, no meio de um layout do XAML. Agora tudo o que mexe na árvore passa pela peça
    `lv-na-linha`. Provado: 9 trocas seguidas com a barra escondida, nenhuma queda.
  - Com a barra escondida, a vaga da ilha vai direto ao tamanho final (`LvTaskbarOffScreen`).
  - **O painel (PROBLEMAS P-021):** as três texturas do brilho do progresso eram refeitas na CPU 30 vezes por segundo (13,6 ms
    as três); agora cada uma só quando a cor, a abertura ou os fios mudam (0,06 ms; pixels iguais, conferidos por um
    programa à parte). Com o cartão parado, cada quadro mexe só na barra, nos fios e na luz do mouse
    (`LvPopupProgressVisuals`), no relógio de 180 Hz; antes um `SetTimer` de 30 ms refazia o cartão inteiro.
  - **Medido (`tools/test/ilha.py --log`, música tocando):** abrir e fechar 119–132 → 169–176 fps; painel aberto 42–54% →
    ~21% de um núcleo.
  - **A primeira abertura depois de o Explorer ligar** ainda leva ~56 ms (cria janela e captura); as seguintes, ~20 ms.
