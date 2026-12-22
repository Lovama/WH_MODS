# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26670 linhas) · versão 1.0.15-lv.24 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 338: `HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid`
  - 25242: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25532: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26504: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26506: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26508: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26510: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26515: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (712 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 280 LvThreadCallMessage · 285 LvThreadCallHook · 304 LvOnWindowThread · 369 LvHandlerFailed · 402 LvThreadStart · 418 LvThread · 913 LvEaseInOut · 919 LvFollow · 1016 LvKeepBar · 1187 LvLogFrameBurst · 1211 LvCardBegin · 1216 LvCardMark · 1226 LvCardEnd · 1231 LvCardReport · 1251 LvFrameNow · 1548 LvFreeOverlayBitmap · 4356 RunMediaCommand · 6956 LvGlowEdge · 6961 LvGlowLobeColumns · 6980 LvPutGlowPixel · 6987 LvClearGlowPixels · 7001 LvForgetGlowTextures · 10443 LvEnsurePointerLightTextures · 10504 LvPlacePointerLight · 10525 LvUpdateIslandLightBrushes · 10540 LvPlaceIslandLight · 11031 LvLower · 11037 LvExeStem · 11046 LvExeMatchesAumid · 11054 LvProcessPath · 11065 LvFindProcessPathForAumid · 11080 LvAppIconFor · 11150 LvWindowBelongsToAumid · 11175 LvActivateApp · 11203 LvActiveMediaAumid · 11208 LvOnSelectorClick · 11231 LvCreateSessionSelector · 11253 LvBuildSelectorItems · 11329 LvUpdateSessionSelector · 11391 LvArtZoomOpen · 11395 LvCloseArtZoom · 11401 LvZoomEase · 11407 LvDecodeCover · 11441 LvArtZoomProc · 11457 LvRunArtZoom · 11650 LvArtZoomThread · 11663 LvOpenArtZoom · 11695 LvStopArtZoom · 11708 LvCreateOpenAppTarget · 11745 LvCreateOpenAppTargets · 11751 LvUpdateOpenAppTargets · 12888 LvProgressHighlightKey · 12912 LvPopupProgressVisuals · 14095 LvFullReservationExtent · 14103 LvApplyReservationScale · 14127 LvStopReservationRenderLoop · 14141 LvReservationClosed · 14145 LvRemoveClosedReservation · 14155 LvFinishReservationOpen · 14163 LvTaskbarOffScreen · 14215 LvSetReservationTarget · 14245 LvReserveIslandAnchorSpaceFull · 15523 LvSetText · 15967 LvPopupKeepsMoving · 17387 LvWgcShouldDraw · 18039 LvStopPopupOverlayWgcBackdrop · 18133 LvFreezePopupOverlayWgcCapture · 18758 LvCapturePopupBackdrop · 18791 LvPlanPopupBackdropCapture · 23430 LvMicExeName · 23462 LvMicPackageName · 23483 LvMicProcessName · 23666 LvMicThreadProc · 23718 LvMicStartThread · 23726 LvMicStopThread · 23780 LvMicPillWidth · 23782 LvMicOnlyReservationScale · 23789 LvMicEase · 23794 LvMicReadDword · 23801 LvMicAccent · 23811 LvMakeMicVisual · 23838 LvMicPaintVisual · 23853 LvMicApplyLevel · 23862 LvMicApplyReveal · 23874 LvMicStopRendering · 23885 LvMicMeter · 23907 LvMicLevelLive · 23967 LvMicEnsureRendering · 23977 LvMicBeginPillFade · 23985 LvMicSetRevealTarget · 23999 LvMicHideTip · 24004 LvMicFillTip · 24018 LvMicShowTip · 24081 LvMicToggle · 24092 LvMicAttachHandlers · 24132 LvMicBuild · 24220 LvMicApplyMode · 24244 LvFinishMicOnlyOpen · 24254 LvMicRefreshUi · 24279 LvMicTeardownUi · 26477 TrayUI_StartTaskbar_Hook · 26495 HookTaskbarSymbols · 26521 Wh_ModInit · 26536 Wh_ModAfterInit · 26552 Wh_ModUninit · 26642 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3978 linhas novas ou trocadas, em 154 trechos. Os maiores:
  - 23331–24302 (972): struct LvAudioMeter
  - 11019–11799 (781): LvLower()
  - 259–536 (278): struct LvThreadCall
  - 18745–18975 (231): LvCapturePopupBackdrop()
  - 12872–13064 (193): struct LvPopupProgressFrame
  - 14064–14247 (184): ReserveIslandAnchorSpace()
  - 7020–7180 (161): std::abs()
  - 1154–1292 (139): struct LvFrameClock
  - 10428–10545 (118): struct LvPointerLightGpu
  - 17386–17464 (79): lv: true if this frame has to be drawn (see LvWgcSeen). Unde
  - 6942–7005 (64): struct LvGlowColumns
  - 4145–4198 (54): Apps that stopped playing leave the "already playing" list, 
  - 18128–18169 (42): LvFreezePopupOverlayWgcCapture()
  - 19644–19683 (40): lv: time spent on the click, logged per stage.
  - 10599–10636 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 16044–16081 (38): lv: with the card open and still, a frame touches only what 
  - 2–36 (35): @id              island-media-controls-lv
  - 906–938 (33): struct LvTween
  - 22643–22675 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1619–1650 (32): struct LvWgcLook
  - 1727–1758 (32): struct LvAppIcon
  - 3524–3555 (32): lv: the island no longer grows under the pointer; it glows i
  - 1538–1568 (31): LvFreeOverlayBitmap()
  - 1095–1120 (26): struct IslandPointerHandlers
  - 13791–13815 (25): Every shell path is in the animated host's local coordinates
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
- **1.0.15-lv.24 (22/12): a barra espera o painel fechar (P-035).** Enquanto o painel está aberto ou fechando, a ilha põe a
  propriedade `LvKeepBar` na barra (`LvKeepBar(bool)`, junto de cada mudança de `g_expanded`, e tirada ao descarregar); o Autohide
  adia o esconder. Se a barra já saiu da tela por outro caminho, o painel fecha de uma vez, sem animar para um lugar que não existe.
- **lv.24, conferido na tela (22/12):** `ilha.py --fecha` (barra à mostra, painel aberto, clique fora): o painel some em ~0,3 s e a barra só
  desce depois. O clique fora é lido num timer de 30 ms (`GetAsyncKeyState`): um clique simulado precisa durar mais que isso.
