# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (60677 linhas) · versão 1.2.3-lv.16 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `logVerbosity`
- **Ganchos e escutas** (76):
  - 36203: `IShellView::SelectItem(NULL)`
  - 36214: `IFolderView2::SelectAndPositionItems(0)`
  - 44428: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 44438: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 46569: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 46576: `subscription->paint=SetWindowsHookExW(WH_CALLWNDPROC,ColdAttachPaintHook,nullptr,thread);`
  - 46654: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 47436: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 55377: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 55384: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 55391: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 55397: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 55400: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 56760: `if (ShellImplementation(slots[0])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetItemObject`
  - 56762: `if (ShellImplementation(slots[1])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItemCount_t>(`
  - 56764: `if (ShellImplementation(slots[2])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItems_t>(slot`
  - 56766: `if (ShellImplementation(slots[3])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetSelection_`
  - 56768: `if (ShellImplementation(slots[4])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewSelectItem_t>`
  - 56770: `if (ShellImplementation(slots[5])) WindhawkUtils::SetFunctionHook(reinterpret_cast<FolderSelectItem_`
  - 56772: `if (ShellImplementation(slots[6])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewDoRename_t>(s`
  - 56774: `if (ShellImplementation(slots[7])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetFolder_t>(`
  - 56824: `if (const HHOOK hook = SetWindowsHookExW(WH_CBT, MissingSymbolsDialogHook, nullptr, GetCurrentThread`
  - 58020: `public: virtual long __cdecl CDefView::OnBackgroundContextMenu(struct tagPOINT const *)`
  - 58022: `public: virtual long __cdecl CDefView::OnSelectionContextMenu(struct tagPOINT const *)`
  - 58024: `private: long __cdecl CDefView::_GetItems(unsigned int,int,struct _GUID const &,void * *)`
  - 58026: `public: virtual long __cdecl CDefView::SelectAndEditItem(struct _ITEMIDLIST_ABSOLUTE const *,int)`
  - 58028: `private: long __cdecl CDefView::_DoContextMenuPopup(struct IUnknown *,unsigned int,struct tagPOINT,e`
  - 58030: `private: void __cdecl CDefView::CleanupAfterContextMenu(void)`
  - 58032: `public: virtual long __cdecl CNewItemSubCommand::Invoke(struct IShellItemArray *,struct IBindCtx *)`
  - 58036: `public: static long __cdecl CEnumNewItemSubCommands::s_CreateInstance(struct _ITEMIDLIST_ABSOLUTE co`
  - … e mais 46 (`grep -n "Wh_SetFunctionHook\|::" mods/explorer-gpu/explorer-gpu-lv.wh.cpp`)
- **Mapa** (1883 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1938 RegisterFrameHookReleaseMessage · 2103 LvParseHex · 2115 LvRefreshDarkApps · 4201 GetDcHook · 4206 ReleaseDcHook · 9511 NativeShowWindowHook · 9519 NativeShowWindowAsyncHook · 9528 NativeSetWindowPosHook · 9536 NativeDeferWindowPosHook · 9695 RaiseStructureEventHook · 10452 LvThemeValue · 33158 LvEaseAnimation · 33174 LvClearRootEffect · 33183 LvPrimeRootHidden · 33193 LvAnimateRoot · 33211 LvBeginFramePolicies · 33231 LvEntranceAmount · 33245 LvEnsureListBackground · 33291 LvOnPresented · 33307 LvDriveSpaceText · 44828 LvIsVideoPath · 44840 LvVideoFade · 44850 LvVideoRun · 45081 LvVideoStop · 45102 LvVideoPlaying · 45110 LvVideoStopFor · 45114 LvVideoHover · 46504 ColdAttachPaintHook · 46518 ColdAttachGetMessageHook · 46780 FrameHookCleanupSubclass · 46795 ReleaseFrameHookResources · 46909 ReleaseFrameShellViewHook · 46929 ReleaseAllFrameShellViewHooks · 46940 ClearFrameShellViewHooks · 56424 SelectionMenuInvokeHook · 56598 ViewGetItemObjectHook · 56619 ViewGetFolderHook · 56627 ViewItemCountHook · 56646 ViewItemsHook · 56655 ViewGetSelectionHook · 56712 ViewDoRenameHook · 56717 ViewSelectItemHook · 56722 FolderSelectItemHook · 56801 MissingSymbolsDialogHook · 56898 DefViewGetItemsHook · 56922 DefViewBackgroundMenuHook · 56933 DefViewSelectionMenuHook · 56969 NewMenuInitializeHook · 56980 NewItemInvokeHook · 57172 DefViewPopupHook · 57276 DefViewSelectAndEditHook · 57642 TargetReadOnlyHook · 57649 NewItemSubCommandsCreateHook · 57659 CommandBarNavigatedHook · 57709 BarVoidHook · 57715 BarShellViewChangedHook · 57718 BarCommandStateInvalidatedHook · 57721 BarUpdateCommandsHook · 57724 BarInvalidateCommandsHook · 57730 BarNavigationStateHook · 57736 NavBarNavigationStateHook · 57742 BarConnectToViewHook · 57756 BarItemSetEnabledHook · 57794 AnyFolderMenuHook · 57808 FolderMenuCreateHook · 57843 ViewSettingsGetSortHook · 57859 ViewSettingsGetGroupByHook · 57877 DefViewApplyArrangeByHook · 57895 DefViewSetGroupByHook · 57909 InvokeMenuPresenterHook · 57918 DefViewInvokeMenuHook · 57983 StatusViewItemsHook · 58013 InstallSymbolHooks · 58593 TranslateAcceleratorHook · 58662 DispatchHook · 59726 LvAccentColor · 59739 LvSheetElapsedMs · 59743 LvSheetAnimating · 59746 LvSheetAmount · 59752 LvSheetHit · 59760 LvSheetChoose · 59776 LvSheetRender · 59843 LvSheetProc · 59906 LvRegisterSheetClass · 59922 LvSheetCaptureBackdrop · 59970 LvSheetBuildShadow · 59997 LvSheetCreateGraphics · 60046 LvRunCloseSheet · 60115 LvCountExplorerTabs · 60126 LvConfirmCloseFallback · 60146 LvApplyFrameColor · 60175 LvIsTabHost · 60181 LvTabBrowser · 60185 LvTabFolder · 60198 LvReopenRemember · 60206 LvReopenTabClosed · 60230 LvReopenLast · 60251 LvReopenArrived · 60270 LvReopenKeyHook · 60292 LvReopenHookThread · 60310 LvTabSubclass · 60324 LvReopenEnumTabs · 60332 LvReopenShutdown · 60345 LvConfirmCloseSubclass · 60382 LvNavTreeSubclass · 60402 LvIsExplorerNavTree · 60408 LvAttachNavTree · 60416 LvDetachNavTree · 60422 LvNavEnumChildren · 60427 LvCreateWindowExWHook · 60446 LvConfirmEnumFrames · 60466 LvNewestFirstApplies · 60485 LvSortNewestFirst · 60503 LvCreateViewWindow3Hook · 60519 LvCreateViewWindow3Address · 60537 ReleaseHookedModules · 60541 Wh_ModInit · 60612 Wh_ModAfterInit · 60619 Wh_ModSettingsChanged · 60630 Wh_ModBeforeUninit · … e mais 1
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1866 linhas novas ou trocadas, em 56 trechos. Os maiores:
  - 59684–60535 (852): struct LvSheet
  - 44802–45200 (399): struct LvVideoJob
  - 33145–33327 (183): LvClearRootEffect()
  - 314–408 (95): struct LvFrameMeter
  - 168–215 (48): - newestFirst: true
  - 2–45 (44): @id              explorer-gpu-lv
  - 50301–50334 (34): struct Query
  - 32783–32807 (25): SwipeCurve()
  - 2096–2119 (24): LvParseHex()
  - 48592–48612 (21): if()
  - 8270–8286 (17): EaseScrollSmoothing()
  - 24032–24046 (15): struct SelectionAxisMotion
  - 76–87 (12): - zebraStripes: false
  - 11072–11083 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 10501–10511 (11): if()
  - 6815–6824 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 10450–10459 (10): LvThemeValue()
  - 60613–60621 (9): Wh_ModSettingsChanged()
  - 2411–2418 (8): lv: the owner's curve everywhere (slow-fast-slow cubic, no o
  - 34117–34124 (8): if (state.lvEntranceActive && !compositionFrame.Rows()) {
  - 34390–34397 (8): lv: free space, size and percentage under each drive's bar.
  - 34831–34838 (8): LvOnPresented(state);
  - 53617–53623 (7): if (!PresentationVisible(state)) {
  - 116–121 (6): $description: Higher = stronger highlight; lower = subtler h
  - 276–281 (6): #include <d3d11_4.h>
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 88 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 221 (Conexões (2026-12-12): Tema, Espiar com ), 591 (Explorer GPU (lv) lv.8: pastas do mais n), 616 (Explorer GPU (lv) lv.9: reabrir aba fech), 635 (Explorer GPU (lv) lv.10: vídeo na miniat), 647 (Explorer GPU (lv) 1.2.3-lv.11: original )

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
