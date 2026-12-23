# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (61508 linhas) · versão 1.2.3-lv.21 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `logVerbosity`
- **Ganchos e escutas** (76):
  - 36399: `IShellView::SelectItem(NULL)`
  - 36410: `IFolderView2::SelectAndPositionItems(0)`
  - 44626: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 44636: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 46786: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 46793: `subscription->paint=SetWindowsHookExW(WH_CALLWNDPROC,ColdAttachPaintHook,nullptr,thread);`
  - 46871: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 47659: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 55604: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 55611: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 55618: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 55624: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 55627: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 56988: `if (ShellImplementation(slots[0])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetItemObject`
  - 56990: `if (ShellImplementation(slots[1])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItemCount_t>(`
  - 56992: `if (ShellImplementation(slots[2])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItems_t>(slot`
  - 56994: `if (ShellImplementation(slots[3])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetSelection_`
  - 56996: `if (ShellImplementation(slots[4])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewSelectItem_t>`
  - 56998: `if (ShellImplementation(slots[5])) WindhawkUtils::SetFunctionHook(reinterpret_cast<FolderSelectItem_`
  - 57000: `if (ShellImplementation(slots[6])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewDoRename_t>(s`
  - 57002: `if (ShellImplementation(slots[7])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetFolder_t>(`
  - 57052: `if (const HHOOK hook = SetWindowsHookExW(WH_CBT, MissingSymbolsDialogHook, nullptr, GetCurrentThread`
  - 58248: `public: virtual long __cdecl CDefView::OnBackgroundContextMenu(struct tagPOINT const *)`
  - 58250: `public: virtual long __cdecl CDefView::OnSelectionContextMenu(struct tagPOINT const *)`
  - 58252: `private: long __cdecl CDefView::_GetItems(unsigned int,int,struct _GUID const &,void * *)`
  - 58254: `public: virtual long __cdecl CDefView::SelectAndEditItem(struct _ITEMIDLIST_ABSOLUTE const *,int)`
  - 58256: `private: long __cdecl CDefView::_DoContextMenuPopup(struct IUnknown *,unsigned int,struct tagPOINT,e`
  - 58258: `private: void __cdecl CDefView::CleanupAfterContextMenu(void)`
  - 58260: `public: virtual long __cdecl CNewItemSubCommand::Invoke(struct IShellItemArray *,struct IBindCtx *)`
  - 58264: `public: static long __cdecl CEnumNewItemSubCommands::s_CreateInstance(struct _ITEMIDLIST_ABSOLUTE co`
  - … e mais 46 (`grep -n "Wh_SetFunctionHook\|::" mods/explorer-gpu/explorer-gpu-lv.wh.cpp`)
- **Mapa** (1915 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 328 LvHandlerFailed · 361 LvThreadStart · 377 LvThread · 2009 RegisterFrameHookReleaseMessage · 2174 LvParseHex · 2186 LvRefreshDarkApps · 3121 LvNameMatches · 4282 GetDcHook · 4287 ReleaseDcHook · 9593 NativeShowWindowHook · 9601 NativeShowWindowAsyncHook · 9610 NativeSetWindowPosHook · 9618 NativeDeferWindowPosHook · 9777 RaiseStructureEventHook · 10534 LvThemeValue · 27099 LvSpareDeviceProc · 27139 LvRefillSpareDevice · 27150 LvTakeSpareDevice · 27158 LvSpareDeviceShutdown · 33353 LvEaseAnimation · 33369 LvClearRootEffect · 33378 LvPrimeRootHidden · 33388 LvAnimateRoot · 33406 LvBeginFramePolicies · 33426 LvEntranceAmount · 33440 LvEnsureListBackground · 33486 LvOnPresented · 33502 LvDriveSpaceText · 45028 LvKeepLoaded · 45035 LvIsVideoPath · 45047 LvVideoFade · 45057 LvVideoRun · 45288 LvVideoStop · 45308 LvVideoShutdown · 45319 LvVideoPlaying · 45327 LvVideoStopFor · 45331 LvVideoHover · 46721 ColdAttachPaintHook · 46735 ColdAttachGetMessageHook · 46997 FrameHookCleanupSubclass · 47012 ReleaseFrameHookResources · 47132 ReleaseFrameShellViewHook · 47152 ReleaseAllFrameShellViewHooks · 47163 ClearFrameShellViewHooks · 56652 SelectionMenuInvokeHook · 56826 ViewGetItemObjectHook · 56847 ViewGetFolderHook · 56855 ViewItemCountHook · 56874 ViewItemsHook · 56883 ViewGetSelectionHook · 56940 ViewDoRenameHook · 56945 ViewSelectItemHook · 56950 FolderSelectItemHook · 57029 MissingSymbolsDialogHook · 57126 DefViewGetItemsHook · 57150 DefViewBackgroundMenuHook · 57161 DefViewSelectionMenuHook · 57197 NewMenuInitializeHook · 57208 NewItemInvokeHook · 57400 DefViewPopupHook · 57504 DefViewSelectAndEditHook · 57870 TargetReadOnlyHook · 57877 NewItemSubCommandsCreateHook · 57887 CommandBarNavigatedHook · 57937 BarVoidHook · 57943 BarShellViewChangedHook · 57946 BarCommandStateInvalidatedHook · 57949 BarUpdateCommandsHook · 57952 BarInvalidateCommandsHook · 57958 BarNavigationStateHook · 57964 NavBarNavigationStateHook · 57970 BarConnectToViewHook · 57984 BarItemSetEnabledHook · 58022 AnyFolderMenuHook · 58036 FolderMenuCreateHook · 58071 ViewSettingsGetSortHook · 58087 ViewSettingsGetGroupByHook · 58105 DefViewApplyArrangeByHook · 58123 DefViewSetGroupByHook · 58137 InvokeMenuPresenterHook · 58146 DefViewInvokeMenuHook · 58211 StatusViewItemsHook · 58241 InstallSymbolHooks · 58821 TranslateAcceleratorHook · 58890 DispatchHook · 59954 LvAccentColor · 59967 LvSheetElapsedMs · 59971 LvSheetAnimating · 59974 LvSheetAmount · 59980 LvSheetHit · 59988 LvSheetChoose · 60004 LvSheetRender · 60071 LvSheetProc · 60134 LvRegisterSheetClass · 60150 LvSheetCaptureBackdrop · 60198 LvSheetBuildShadow · 60225 LvSheetCreateGraphics · 60274 LvRunCloseSheet · 60343 LvCountExplorerTabs · 60354 LvConfirmCloseFallback · 60374 LvApplyFrameColor · 60433 LvFilterOf · 60438 LvFilterDraw · 60476 LvFilterPlace · 60487 LvFilterProc · 60517 LvFilterCard · 60547 LvFilterRead · 60584 LvFilterRows · 60637 LvFilterPaneProc · 60673 LvFilterEnd · 60681 LvFilterShutdown · 60686 LvFiltering · 60687 LvFilterFresh · 60692 LvFilterApply · 60709 LvFilterType · 60751 LvFilterClear · 60769 LvFilterAgain · 60774 LvFilterGone · 60802 LvIsTabHost · 60808 LvTabBrowser · … e mais 33
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 2702 linhas novas ou trocadas, em 76 trechos. Os maiores:
  - 59912–61360 (1449): struct LvSheet
  - 45001–45418 (418): struct LvVideoJob
  - 33340–33522 (183): LvClearRootEffect()
  - 324–479 (156): LvHandlerFailed()
  - 27089–27169 (81): LvSpareDeviceProc()
  - 178–225 (48): - newestFirst: true
  - 2–45 (44): @id              explorer-gpu-lv
  - 50525–50558 (34): struct Query
  - 32978–33002 (25): SwipeCurve()
  - 2167–2190 (24): LvParseHex()
  - 48815–48836 (22): if()
  - 61467–61485 (19): Wh_ModUninit runs after Windhawk has removed the API detours
  - 8352–8369 (18): EaseScrollSmoothing()
  - 146–160 (15): - reopenClosedTab: true
  - 24144–24158 (15): struct SelectionAxisMotion
  - 76–87 (12): - zebraStripes: false
  - 11156–11167 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 10583–10593 (11): if()
  - 12535–12545 (11): lv: back from another window (Alt+Tab, a click, the taskbar)
  - 61438–61448 (11): Wh_ModSettingsChanged()
  - 6897–6906 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 10532–10541 (10): LvThemeValue()
  - 17762–17770 (9): ForceRefresh()
  - 2484–2491 (8): lv: the owner's curve everywhere (slow-fast-slow cubic, no o
  - 3120–3127 (8): LvNameMatches()
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 91 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 119 (Explorer GPU (lv) 1.2.3-lv.11: original ), 131 (Explorer GPU (lv) lv.10: vídeo na miniat), 151 (Explorer GPU (lv) lv.9: reabrir aba fech), 176 (Explorer GPU (lv) lv.8: pastas do mais n) · `docs/TESTES-antigos.md`: 41 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 57 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 206 (context-menu-lv 1.0-lv.13 + explorer-gpu), 224 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Por que existe:** fork do Explorer desenhado pela GPU (DarkionAvey), absorvendo o confirm-closing-multiple-explorer-tabs e a ideia do file-explorer-content-animation-pro. O arquivo é enorme: use o mapa de "Mudanças em relação ao original" acima e `python tools/where.py -f`. Quase tudo do dono está nos trechos `lv`.
- **Decisões do dono:**
  - curvas EaseInOutCubic (a roda do mouse e o zoom continuam ease-out);
  - hover instantâneo, inclusive na barra de rolagem;
  - seleção e hover só no nome, na cor de destaque;
  - sem listras;
  - texto 12 px, linha 32 px, margem 10 px (tamanhos nativos: ele rejeitou 14–15 px como "UI para terceira idade míope");
  - entrada de pasta: 8 px da esquerda + fade, 128 ms, mais cascata (6 px, 12 ms, até 122 ms);
  - fade entre abas;
  - confirmar ao fechar várias abas: uma folha na janela, com fundo borrado (`LvSheet`, com fallback `TaskDialog`);
  - "X livres de Y" sob os discos.
- **Cores (paleta "Carvão em camadas"):** lista #151515 (alvo DComp por baixo, no overlay) e painel de navegação #101010 (subclasse que reescreve `TVM_SETBKCOLOR`). As partes XAML (#080808 / #0B0B0B / #101010 / #151515) vêm dos `controlStyles` do explorer-styler, não deste mod. O dono rejeitou a translucidez e o cinza padrão #191919.
- **Armadilhas:**
  - No explorer-styler, nunca pôr `backgroundTranslucentEffect=none`: ele estende o quadro do DWM e as partes GDI ficam transparentes. Use `default`.
  - A lista nativa fica escondida, então de fora não se lê a posição dos itens. Para isso existe a mensagem `lv-explorer-gpu-item-rect` (contrato em `docs/CONEXOES.md`).
- **Inocentado em 14/12:** desligado, o travamento ao ligar continuou. Religado.

- **Pastas do mais novo (lv.8, 19/12):** opção `Columns.newestFirst` (ligada). Pedido do dono: toda pasta abre
  por **Data de modificação, do mais novo**, e **sempre** volta assim ao abrir (a ordem à mão dura até sair da
  pasta). Gancho em `CDefView::CreateViewWindow3` (endereço pela tabela de métodos de uma vista feita com
  `SHCreateShellFolderView`, índice 20); só raiz `CabinetWClass` (fica de fora a área de trabalho e os
  diálogos Abrir/Salvar) e pastas com caminho no disco; `IFolderView2::SetSortColumns`, pulando se já está.
  Testado por `Shell.Application` (`Document.SortColumns` = `prop:-System.DateModified;`) em Downloads e
  Documentos, inclusive depois de ordenar por nome à mão. Primeiro foi feito como mod separado
  (`explorer-newest-first-lv`); o dono quis no Explorer GPU, e o separado foi removido (backup em `backups/`).
- **Reabrir aba fechada (lv.9, 19/12, ideia 39):** `Gestures.reopenClosedTab` (ligada). Numa janela do Explorador,
  **Ctrl+Shift+T** abre de novo a última aba (ou janela) fechada, numa aba nova **na frente**, como no navegador;
  guarda as 25 últimas (só na memória do Explorer). Bloco `// ==== lv reopen` antes do `LvConfirmCloseSubclass`:
  - a pasta de cada aba é lida na linha de execução dela (`WM_USER+7` → `IShellBrowser` → vista → `IPersistFolder2`)
    quando o título da janela muda (`WM_SETTEXT` no subclass da janela) e de novo no `WM_DESTROY` da aba
    (subclass `LvTabSubclass` em cada `ShellTabWindowClass`, pelo gancho de `CreateWindowExW`);
  - a tecla: gancho `WH_GETMESSAGE` em cada linha de execução de janela do Explorer (troca a mensagem por `WM_NULL`);
  - abrir: `WM_COMMAND 0xA21B` (o Ctrl+T do Explorer, aba nova na frente) e, no próximo título da janela com outra
    aba ativa, `BrowseObject` nela. O "abrir em nova aba" (0x400, do clique do meio) abria atrás.
  - Testado com teclas de verdade (Documentos → aba nova em C:\Windows → Ctrl+W → Ctrl+Shift+T: 2 abas, título Windows).
- **Vídeo na miniatura (lv.10, 19/12, ideia 41):** `Hover.videoPreview` (ligada). Decisões do dono: espera de
  **500 ms**, **prévia em pulos** (~2 s de 10, 30, 50, 70 e 90 %, em laço; vídeo com menos de 12 s toca inteiro
  em laço), só em **ícones médios a extra grandes** (`gridView`, modo FVM_ICON/FVM_THUMBNAIL, ícone ≥ 40 px a 96 dpi).
  Bloco `// ==== lv video` logo depois do `ItemTipHoverMoved`, que chama `LvVideoHover` a cada mudança de hover.
  - Uma janela `LvVideoPeek` (dona: a janela do Explorador; `WS_EX_TRANSPARENT`, então o hover da lista continua),
    do tamanho da miniatura encaixada no quadrado do ícone, com os cantos de `ThumbnailCornerRadius`.
  - Linha de execução própria: espera 500 ms no evento de parada, abre com Media Foundation (`IMFSourceReader`,
    D3D11 + DXGI device manager, processamento de vídeo da GPU já reduzindo para o tamanho da miniatura em BGRA),
    copia cada quadro para uma superfície DComp e entrega no tique de `DCompositionWaitForCompositorClock`
    (o quadro só aparece no tique em que é devido). Entra com fade EaseInOut de 120 ms; sai na hora.
  - Para: hover em outro item, clique, roda, tecla, menu, lista escondida/fechada, mouse fora (mensagens no
    `OverlayProc`). Um vídeo por vez em todo o Explorer; a janela de outra linha de execução fecha com `WM_CLOSE`.
  - Só abre com o ícone inteiro visível na lista. Formatos que o Windows não decodifica (sem a extensão de
    vídeo instalada) simplesmente não tocam.
  - Testado (`scratchpad/video/videotest.ps1`, integridade média): janela aos ~500 ms no lugar exato da
    miniatura 16:9, quatro fotos seguidas diferentes (o vídeo anda), some ao tirar o mouse.
- **Original 1.2.3 junto (lv.11, 19/12, pedido do dono):** mistura de 3 vias à mão (o `upstream-merge.py` recusa
  fork de 3 originais): `git merge-file --diff3` com base = `upstream/gpu-accelerated-explorer-view.wh.cpp` (1.1.1),
  24 conflitos. Novidades do original: pastas que abrem dentro da lista (seta, só em Detalhes,
  `Columns.expandableFolders`), colunas lado a lado na exibição Lista (`Columns.millerColumns`), arrastar com o
  botão direito, Shift+roda de lado, `Appearance.nativeGridTextPercent` (100 = texto do Windows; trocou o nosso
  `gridFontSizePercent` 38), `zoomGesture`. Ficaram de pé: hover instantâneo, EaseInOut (o original voltou ao
  ease-out em alguns lugares; trocado de volta na seta de ordenar e no fade das colunas), Tema, item-rect, vídeo,
  aba fechada, mais novo primeiro, confirmar ao fechar, espaço livre dos discos.
  - **Sem molas (pedido do dono):** a seleção pelo teclado do original nova (`kSelectionSpring`, exponencial)
    virou Hermite cúbico com tangente inicial 0 (smoothstep; repetir a tecla continua na mesma velocidade,
    tangente limitada a [0, 3·distância]: não passa do ponto); o indicador de deslize (`SampleSwipeSpring`,
    molas do Android) virou Hermite de 250 ms. As colunas já eram EaseInOut (`EaseColumnReorder`); o que o
    fiscal ainda vê com "spring" são nomes (variáveis, `SpringLoad` = abrir pasta segurando um arrasto).
  - Testado: carregou sem quedas; vídeo na miniatura e item-rect funcionando no build novo.
- **Cor de destaque (lv.12, 20/12):** o original 1.2.3 trocou a cor da barra de título (DWM, `#680081` aqui) pela
  "Accent" das Configurações (`UISettings`, `#A94DC1`, um tom mais claro da mesma paleta). O dono viu a seleção
  "mais rosada" e quer o roxo de antes: `ReadAccentPalette` lê o DWM primeiro e só usa a `UISettings` se ele
  falhar (o `Accent` do Tema lv continua por cima). Conferido numa janela: seleção roxo escuro.
- **Seleção instantânea (lv.13, 20/12, regra do dono):** o original esmaecia a seleção (clique, Ctrl+A,
  qualquer troca) em 260 ms (`AnimateVisibleSelection`). Agora não anima: tudo o que o mouse faz é
  instantâneo; o único atraso + fade é o retângulo da área de trabalho. Medido: linha cheia 20 ms depois.
- **lv.14 (20/12): curvas e mouse.** O original 1.2.3 trouxe a curva "enfatizada" do Material (arranque
  rápido, assentamento longo) em `SharedAxis::Ease`, e o `EaseOutCubic` passou a chamá-la: navegação, colunas
  lado a lado, setinha das pastas, barra de rolagem de toque, fade do carregando. As duas viraram o cúbico
  devagar-rápido-devagar (rolagem e zoom continuam no `EaseScrollSmoothing`, que segue a roda).
  `kHoverAnimationDurationMs` 80 → 50 ms (a seta de ordenar vira ao clicar no cabeçalho; regra do mouse ≤ 50 ms).
- **lv.15 (20/12): medidor de quadros** (`lv-quadros`, um por painel: `tl_lvMeters[state.hwnd]`, mapa
  `thread_local` da linha que desenha). `Begin` no começo do `Paint`, `End` depois do `LvOnPresented` (só
  apresentação aceita), `Report` quando o painel apresentou e `NeedsAnimationFrames` dá falso ("animação" ou
  "animação (apresentação)" para a pista `presentationOnly`). Não usar `UnregisterAnimationWindow` para o
  `Report`: ele roda noutra linha (medido: 0 quadros lá).
  - **Achado, em aberto:** o painel apresenta ~250–300 quadros/s durante as transições (ritmo 3–4 ms; trabalho
    ~1 ms). Causa provável: o `WM_PAINT` (invalidações de modelo/ponteiro) desenha além do quadro do relógio
    (`kMsgFrame`), e o `Present(0, DXGI_PRESENT_DO_NOT_WAIT)` numa cadeia `FLIP_SEQUENTIAL` aceita mais de um
    por vsync. Não se vê na tela (o DWM mostra um por quadro), custa GPU que sobra. Vem do original. Mexer
    exige cuidado com a latência do mouse (regra: mouse instantâneo); não mexido sem o dono ver a tela.
- **lv.16 (20/12): uma apresentação por quadro do compositor.** O medidor (lv.15) mostrava 205–314 fps nas
  transições ("animação (apresentação)"). Contando o motivo de cada `Paint` da linha de apresentação
  (`PresentationWorkerProc`), numa navegação: ~46 pelo pulso do relógio e ~12 extras no mesmo ciclo, quase todos
  por **pacote do modelo** (nomes e ícones da pasta chegando durante a animação), alguns por "validado"; nenhum
  do ponteiro. Agora, com a linha animando e já tendo apresentado neste ciclo (`g_compositionCompleted` igual ao
  `tl_lvPresentCycle`), um pacote assim aplica o modelo e guarda a pintura (`tl_lvDeferredPaint`) para o próximo
  pulso; o `PulsePresentation` mantém a linha animando enquanto houver pintura guardada. **Nunca segura entrada:**
  mudança do ponteiro, da frente (swipe), handoff, zoom, ou qualquer entrada nos últimos 50 ms
  (`GetLastInputInfo`) pinta na hora. Medido depois (7 navegações por `Navigate2`): 180–183 fps, pior 5,6 ms,
  0 quedas (uma pasta grande: 160 fps, trabalho 4,9 ms). O caminho do `WM_PAINT` (sem linha de apresentação) não
  mudou. Falta o dono olhar a tela (transições, hover e clique durante uma transição).
- **lv.17 (20/12): 180 fps também com o mouse; janela e aba novas sem travar.**
  - **Teto de 180 com entrada:** a lv.16 deixava a entrada (ponteiro a 1000 Hz, roda, qualquer tecla nos últimos
    50 ms) pintar na hora mesmo num ciclo que já tinha apresentado: com o mouse mexendo numa transição, 240–289 fps.
    Agora **toda** pintura num ciclo do compositor que já apresentou fica para o próximo pulso (`tl_lvDeferredPaint`),
    no máximo um quadro depois (5,6 ms); a primeira do ciclo, entrada incluída, pinta na hora. Só o handoff (cena
    final de uma transição) e o swipe não esperam. Medido: 8 navegações com o cursor girando sobre a lista
    (`SetCursorPos` a ~1 kHz): 177–182 fps, nenhuma acima.
  - **Travadinha de 21–44 ms:** medida com pontos de tempo dentro do `Paint` (sonda temporária, tirada): era o
    **primeiro quadro de toda janela ou aba nova**, e dentro dele o `D3D11CreateDevice` (23–28 ms; cada painel
    tem o seu dispositivo, do original). Agora há **um dispositivo de reserva** (bloco `// ==== lv spare device`,
    antes do `EnsureTarget`): feito numa linha própria, prioridade abaixo do normal, 1,5 s depois de a última
    reserva ser usada (fazer um dispositivo segura a trava do driver; feito na hora, o primeiro quadro da janela
    que acabou de abrir esperava: Present de 14–21 ms), e **aquecido** com um desenho D2D num bitmap 64×64 + `Flush`
    (o driver termina o dispositivo no primeiro trabalho enviado; sem isso o custo ia para o primeiro Present).
    O `EnsureTarget` pega a reserva (descarta se `GetDeviceRemovedReason` falhar) e pede outra. Medido no Explorer
    principal (Win+E, Ctrl+T, Ctrl+Tab, 3 rodadas): só a primeira janela depois de instalar (reserva vazia) passou
    de 10 ms; as outras 6 pegaram a reserva, nenhum quadro acima de 10 ms. Custa um dispositivo D3D parado no
    Explorer (alguns MB). `LvSpareDeviceShutdown` no `Wh_ModUninit`.
  - **Armadilha de teste:** `Start-Process explorer.exe <pasta>` pelo shell elevado abre um Explorer **a mais**
    por janela (e fica aberto). Abrir janelas de teste com Win+E (`tools/test/keys.ps1 "win+e"`).
- **Memória de vídeo por janela (21/12, P-033):** cada janela de pasta fechada deixa ~4,4 MB no Explorer, mas **não é daqui**: na
  pasta Rede, que este mod não desenha, sobra o mesmo. Os dispositivos D3D daqui são soltos ao fechar (as linhas do driver da
  NVIDIA não crescem: 195 antes e depois de 60 janelas). Conferir: `tools/test/janelas-fundo.ps1`.
- **lv.18 (22/12): digitar filtra a pasta (ideia 69) e Ctrl+V cria o arquivo da imagem (ideia 70).** O dono perguntou "já não
  tenho isso?": o que havia era pular para o primeiro nome que começa com o texto; isso volta desligando `Gestures.typeToFilter`.
  - **Filtro:** o texto vale em qualquer parte do nome, sem ligar para maiúscula nem acento (`LvNameMatches`). Backspace apaga uma
    letra, Esc (ou clicar no cartãozinho) mostra tudo, Enter sem seleção abre o primeiro. Espaço é letra até 1,5 s depois da
    última; depois disso é o Espiar. Fica com F5 e ao voltar para a janela; some ao sair da pasta. Só pastas do disco.
  - **Como:** duas listas têm de concordar. A do mod: `ShellVisibilityPolicy::lvFilter`, mais uma regra de "item visível" (e a cópia
    guardada da pasta já compara a política, então uma lista filtrada nunca é reusada). A do Explorer (que manda na seleção):
    `IShellFolderView::RemoveObject`/`AddObject` (3.000 itens: 9 ms). `LvFilterRows` lê a vista de verdade a cada vez
    (`IEnumIDList`, 1,2 ms; `GetObject`/`Item` um a um levam 420 ms) e acerta só a diferença. **Nenhum arquivo é tocado.**
  - **Armadilhas:** `Items()` de uma vista vazia devolve erro, não lista vazia; um item recém-chegado não traz o
    `SHGDFIL_FINDDATA`; o Explorer põe um arquivo novo na vista até ~1,5 s depois (por isso duas conferências, 0,3 e 2 s); a
    releitura entra na fila **antes** de mexer na vista, senão o mod vê "lista vazia, vista cheia" e recomeça a pasta.
  - **Colar imagem:** só com imagem e sem arquivos nem texto copiados, e com o teclado na lista (não numa caixa de texto). Na
    pasta ou na área de trabalho. O PNG nasce em `%TEMP%\lv-colar` e é **movido** por `IFileOperation`: por isso o Ctrl+Z
    desfaz. `Gestures.pasteImage`.
  - **Medido:** `powershell -File tools/test/filtro.ps1` (321 → 21 → 11 → 0 → de volta) e `-Colar` (cria, seleciona, Ctrl+Z tira).
- **1.2.3-lv.19 (23/12): o filtro não deixa mais itens dobrados nem fantasmas (P-058).** Ao limpar o filtro, o `LvFilter` fica mais ~2 s (`ending`) e confere a
  lista do Explorer duas vezes (300 ms e 2 s, e mais até três de 1 s enquanto ainda houver o que acertar): `extra` = repetidos, `check` = o que o Explorer
  ainda mostra e já não está no disco. Digitar de novo nesse meio tempo reaproveita o mesmo filtro. Se a listagem do disco falhar, ninguém é dado como
  apagado. Teste: `filtro.ps1 -Voltas 12` (relista a pasta com `SHCNE_UPDATEDIR` no meio): antes 5 de 12 com um fantasma para sempre, agora 0.
- **lv.20 (23/12):**
  - Tirar o mouse de um vídeo não trava mais a janela: `LvVideoStop` não espera a linha da prévia, guarda em `g_lvVideoEnding`; quem espera é o `LvVideoShutdown`
    (P-063: 270 → 2,7 ms na pior saída).
  - Descarregar com a pergunta das abas aberta ou uma imagem sendo colada (P-062). `LvKeepLoaded`: a DLL fica na memória se algo não termina.
  - Conferido e sem defeito: a prévia, o cartão do filtro e a pergunta das abas devolvem a placa de vídeo inteira (0 referências; 250 linhas do driver antes e
    depois de 6 filtros).
- **lv.21 (23/12): ao voltar para a pasta, o foco volta para a lista (P-072).** Depois de Alt+Tab, clique na janela ou restaurar, o foco ficava na moldura: setas, Ctrl+C,
  F2 e Delete funcionavam, mas Ctrl+A e Ctrl+Z não, até clicar na lista. O Explorer tenta devolver o foco à lista dele, que este mod esconde. Agora o `WM_ACTIVATE`
  da saída guarda se o foco era da lista (`lvListHadFocus`) e a volta usa o `ReturnListInputFocus`. Teste: `python tools/test/foco_pasta.py`.
