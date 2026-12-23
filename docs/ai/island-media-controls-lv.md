# Media Island (lv) (`island-media-controls-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/island-media-controls/island-media-controls-lv.wh.cpp` (26522 linhas) · versão 1.0.15-lv.26 · roda em `explorer.exe` · x86-64
- **O que faz:** Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo
- **Configurações** (38): `Main`, `DisplayMode`, `Position`, `AlbumWashBottomShade`, `AcrylicBlurStrength`, `Material`, `ArtworkAbstractMode`, `SideShowTrackInfo`, `PopupButtonStyle`, `PopupBackdropCoverEffect`, `CompactAlbumBackground`, `CompactIslandTint`, `MicaUpperBackgroundOpacity`, `Behavior`, `HideWhenNoMedia`, `ShowMicrophone`, `PopupExpansionAlignment`, `SideReverseExpansion`, `FeedbackLighting`, `FeedbackAnimation`, `ClassicMorphScaleAnimation`, `PopupElasticity`, `AnimationSpeed`, `HoverLerpSpeed`, `Advanced`, `AutoSizeToTaskbar`, `CompactWidth`, `SideIslandWidth`, `Height`, `MarginLeft`, `MarginRight`, `ExpandedWidth`, `ExpandedHeight`, `ExpandedCornerRadius`, `PopupSpacing`, `PopupCardGap`, `PopupShadowDepth`, `PopupShadowOpacity`
- **Ganchos e escutas** (8):
  - 364: `HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid`
  - 25094: `g_fullscreenLocationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,`
  - 25384: `g_taskbarForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 26356: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 26358: `public: int __cdecl TaskbarHost::FrameHeight(void)const`
  - 26360: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 26362: `public: virtual void __cdecl TrayUI::StartTaskbar(void)`
  - 26367: `return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks,`
- **Mapa** (715 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/island-media-controls/island-media-controls-lv.wh.cpp`): 266 LvIsGameWindow · 306 LvThreadCallMessage · 311 LvThreadCallHook · 330 LvOnWindowThread · 395 LvHandlerFailed · 428 LvThreadStart · 444 LvThread · 941 LvEaseInOut · 947 LvFollow · 1044 LvKeepBar · 1215 LvLogFrameBurst · 1239 LvCardBegin · 1244 LvCardMark · 1254 LvCardEnd · 1259 LvCardReport · 1279 LvFrameNow · 1576 LvFreeOverlayBitmap · 4383 RunMediaCommand · 6983 LvGlowEdge · 6988 LvGlowLobeColumns · 7007 LvPutGlowPixel · 7014 LvClearGlowPixels · 7028 LvForgetGlowTextures · 10470 LvEnsurePointerLightTextures · 10531 LvPlacePointerLight · 10552 LvUpdateIslandLightBrushes · 10567 LvPlaceIslandLight · 11057 LvLower · 11229 LvExeStem · 11238 LvExeMatchesAumid · 11246 LvProcessPath · 11257 LvFindProcessPathForAumid · 11272 LvAppIconFor · 11344 LvWindowBelongsToAumid · 11370 LvFindAppWindow · 11393 LvMaximize · 11401 LvStopLaunch · 11411 LvMaximizeWhenShown · 11434 LvActivateApp · 11452 LvActiveMediaAumid · 11457 LvOnSelectorClick · 11480 LvCreateSessionSelector · 11502 LvBuildSelectorItems · 11578 LvUpdateSessionSelector · 11618 LvCreateOpenAppTarget · 11647 LvUpdateOpenAppTarget · 12758 LvProgressHighlightKey · 12782 LvPopupProgressVisuals · 13965 LvFullReservationExtent · 13973 LvApplyReservationScale · 13997 LvStopReservationRenderLoop · 14011 LvReservationClosed · 14015 LvRemoveClosedReservation · 14025 LvFinishReservationOpen · 14033 LvTaskbarOffScreen · 14085 LvSetReservationTarget · 14115 LvReserveIslandAnchorSpaceFull · 15393 LvSetText · 15831 LvPopupKeepsMoving · 17251 LvWgcShouldDraw · 17903 LvStopPopupOverlayWgcBackdrop · 17997 LvFreezePopupOverlayWgcCapture · 18622 LvCapturePopupBackdrop · 18655 LvPlanPopupBackdropCapture · 23296 LvMicExeName · 23328 LvMicPackageName · 23349 LvMicProcessName · 23532 LvMicThreadProc · 23584 LvMicStartThread · 23592 LvMicStopThread · 23646 LvMicPillWidth · 23648 LvMicOnlyReservationScale · 23655 LvMicEase · 23660 LvMicReadDword · 23667 LvMicAccent · 23677 LvMakeMicVisual · 23704 LvMicPaintVisual · 23719 LvMicApplyLevel · 23728 LvMicApplyReveal · 23740 LvMicStopRendering · 23751 LvMicMeter · 23773 LvMicLevelLive · 23833 LvMicEnsureRendering · 23843 LvMicBeginPillFade · 23851 LvMicSetRevealTarget · 23865 LvMicHideTip · 23870 LvMicFillTip · 23884 LvMicShowTip · 23947 LvMicToggle · 23958 LvMicAttachHandlers · 23998 LvMicBuild · 24086 LvMicApplyMode · 24110 LvFinishMicOnlyOpen · 24120 LvMicRefreshUi · 24145 LvMicTeardownUi · 26329 TrayUI_StartTaskbar_Hook · 26347 HookTaskbarSymbols · 26373 Wh_ModInit · 26388 Wh_ModAfterInit · 26404 Wh_ModUninit · 26494 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/island-media-controls`): 3847 linhas novas ou trocadas, em 158 trechos. Os maiores:
  - 23181–24168 (988): struct LvAudioMeter
  - 11045–11662 (618): LvLower()
  - 260–564 (305): LvIsGameWindow()
  - 18609–18839 (231): LvCapturePopupBackdrop()
  - 12742–12934 (193): struct LvPopupProgressFrame
  - 13934–14117 (184): ReserveIslandAnchorSpace()
  - 7047–7207 (161): std::abs()
  - 1182–1320 (139): struct LvFrameClock
  - 10455–10572 (118): struct LvPointerLightGpu
  - 17250–17328 (79): lv: true if this frame has to be drawn (see LvWgcSeen). Unde
  - 6969–7032 (64): struct LvGlowColumns
  - 4172–4225 (54): Apps that stopped playing leave the "already playing" list, 
  - 17992–18033 (42): LvFreezePopupOverlayWgcCapture()
  - 19508–19547 (40): lv: time spent on the click, logged per stage.
  - 10626–10663 (38): lv: GPU light (see LvPointerLightGpu); only click ripples st
  - 15908–15945 (38): lv: with the card open and still, a frame touches only what 
  - 2–37 (36): @id              island-media-controls-lv
  - 934–966 (33): struct LvTween
  - 22506–22538 (33): } catch (...) { LvHandlerFailed(L"PointerReleased", __LINE__
  - 1647–1678 (32): struct LvWgcLook
  - 3551–3582 (32): lv: the island no longer grows under the pointer; it glows i
  - 1566–1596 (31): LvFreeOverlayBitmap()
  - 1755–1785 (31): struct LvAppIcon
  - 1123–1148 (26): struct IslandPointerHandlers
  - 13661–13685 (25): Every shell path is in the animated host's local coordinates
- **Citado em:** `docs/TESTES-antigos.md`: 8 (island-media-controls-lv (1.0.15-lv.10, ), 224 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Decisões do dono:** o vidro do cartão é ao vivo a vida toda (WGC + `WDA_EXCLUDEFROMCAPTURE`). As versões lv.3–lv.8 congelavam o fundo numa imagem e quebravam o fechamento; o dono nunca tira print com o cartão aberto. Hover com brilho, sem crescer; sem molas. A roda do mouse muda o volume, com o indicador do Windows.
- **DockLike:** a ilha fica no espaço reservado ao lado da bandeja. Com DockLike não há uma `Grid` em comum (a raiz é um `ScrollViewer`); por isso a posição vinda da bandeja não é presa na grade do host (lv.12).
- **Só música (lv.19, 19/12):** a ilha não mostra mais downloads, cópias nem conversões. O dono não gostou
  do contador dentro da ilha (lv.18) e pediu para separar: quem mostra agora é a pílula flutuante da
  [Barra de downloads](taskbar-progress-lv.md). A lv.19 é a lv.17 sem o bloco que lia a tabela
  `Local\lv-convert-progress` em `RefreshMediaState`. Não pôr progresso de volta na ilha sem o dono pedir.
- ~~**Capa ampliada (lv.14)**~~ (tirada na lv.25): o dono usa o modo fullsize. O clique na capa abre uma janela própria (DComp + D2D) com a imagem grande, EaseInOut 280 ms. Abrir o app fica no clique no título. Falta o dono ver.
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
- **1.0.15-lv.25 (22/12): clicar em qualquer lugar do cartão abre o app, maximizado.** Pedido do dono: "abrir capa é inútil". A capa ampliada saiu
  (~330 linhas). Um alvo só (`LvCreateOpenAppTarget`), do tamanho do cartão, embaixo de tudo: botões, barra de progresso e seletor continuam com o
  clique deles; capa, painel e tempos deixam o clique passar (`IsHitTestVisible(false)`). O clique na ilha da barra continua abrindo o cartão.
  - **Abrir maximizado (P-051):** `LvMaximize`, menos janela que já cobre o monitor (F11, vídeo, jogo: peça `lv-jogo`). App que ainda não tem janela
    ou estava na bandeja: `LvMaximizeWhenShown`, uma linha que espera a janela por até 15 s e a maximiza; `LvStopLaunch` ao descarregar.
  - A janela do app também é achada pelo atalho do Menu Iniciar (peça `lv-som-app`: `ShortcutTarget`, `FromShortcut`).
  - **Armadilha:** `LvFindAppWindow` pula as janelas do próprio Explorer: pedir o título delas de outra linha espera a linha da barra.
  - Teste: `ilha.py --abre TIDAL` (cliques de verdade no cartão: com `SetCursorPos` + `mouse_event`, com o cartão aberto pelo gatilho, chegam a ele).
  - A troca lv.24 → lv.25 derrubou o Explorer uma vez (P-052).
- **1.0.15-lv.26 (22/12): cantos da barra e sem cor vazando.** Pedido do dono: a ilha era uma pílula (raio 18) numa barra de cantos de 8 px; agora
  `g_layout.cornerRadius` = 8 na barra horizontal, e a capa pequena, por dentro, 4 (era ~7). Na barra vertical nada mudou nos cantos.
  - O brilho com a cor da capa era o `g_compactGlassProjection` do original, desenhado até 12 px abaixo da ilha ("parece um efeito vidro
    bugado"). Não é mais criado; as funções dele ficaram (menos conflito com o original) e param no ponteiro nulo. A cor dentro da ilha fica.
