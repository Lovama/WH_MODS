# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (60659 linhas) · versão 1.2.3-lv.15 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `logVerbosity`
- **Ganchos e escutas** (76):
  - 36201: `IShellView::SelectItem(NULL)`
  - 36212: `IFolderView2::SelectAndPositionItems(0)`
  - 44426: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 44436: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 46567: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 46574: `subscription->paint=SetWindowsHookExW(WH_CALLWNDPROC,ColdAttachPaintHook,nullptr,thread);`
  - 46652: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 47434: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 55359: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 55366: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 55373: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 55379: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 55382: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 56742: `if (ShellImplementation(slots[0])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetItemObject`
  - 56744: `if (ShellImplementation(slots[1])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItemCount_t>(`
  - 56746: `if (ShellImplementation(slots[2])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItems_t>(slot`
  - 56748: `if (ShellImplementation(slots[3])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetSelection_`
  - 56750: `if (ShellImplementation(slots[4])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewSelectItem_t>`
  - 56752: `if (ShellImplementation(slots[5])) WindhawkUtils::SetFunctionHook(reinterpret_cast<FolderSelectItem_`
  - 56754: `if (ShellImplementation(slots[6])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewDoRename_t>(s`
  - 56756: `if (ShellImplementation(slots[7])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetFolder_t>(`
  - 56806: `if (const HHOOK hook = SetWindowsHookExW(WH_CBT, MissingSymbolsDialogHook, nullptr, GetCurrentThread`
  - 58002: `public: virtual long __cdecl CDefView::OnBackgroundContextMenu(struct tagPOINT const *)`
  - 58004: `public: virtual long __cdecl CDefView::OnSelectionContextMenu(struct tagPOINT const *)`
  - 58006: `private: long __cdecl CDefView::_GetItems(unsigned int,int,struct _GUID const &,void * *)`
  - 58008: `public: virtual long __cdecl CDefView::SelectAndEditItem(struct _ITEMIDLIST_ABSOLUTE const *,int)`
  - 58010: `private: long __cdecl CDefView::_DoContextMenuPopup(struct IUnknown *,unsigned int,struct tagPOINT,e`
  - 58012: `private: void __cdecl CDefView::CleanupAfterContextMenu(void)`
  - 58014: `public: virtual long __cdecl CNewItemSubCommand::Invoke(struct IShellItemArray *,struct IBindCtx *)`
  - 58018: `public: static long __cdecl CEnumNewItemSubCommands::s_CreateInstance(struct _ITEMIDLIST_ABSOLUTE co`
  - … e mais 46 (`grep -n "Wh_SetFunctionHook\|::" mods/explorer-gpu/explorer-gpu-lv.wh.cpp`)
- **Mapa** (1883 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1936 RegisterFrameHookReleaseMessage · 2101 LvParseHex · 2113 LvRefreshDarkApps · 4199 GetDcHook · 4204 ReleaseDcHook · 9509 NativeShowWindowHook · 9517 NativeShowWindowAsyncHook · 9526 NativeSetWindowPosHook · 9534 NativeDeferWindowPosHook · 9693 RaiseStructureEventHook · 10450 LvThemeValue · 33156 LvEaseAnimation · 33172 LvClearRootEffect · 33181 LvPrimeRootHidden · 33191 LvAnimateRoot · 33209 LvBeginFramePolicies · 33229 LvEntranceAmount · 33243 LvEnsureListBackground · 33289 LvOnPresented · 33305 LvDriveSpaceText · 44826 LvIsVideoPath · 44838 LvVideoFade · 44848 LvVideoRun · 45079 LvVideoStop · 45100 LvVideoPlaying · 45108 LvVideoStopFor · 45112 LvVideoHover · 46502 ColdAttachPaintHook · 46516 ColdAttachGetMessageHook · 46778 FrameHookCleanupSubclass · 46793 ReleaseFrameHookResources · 46907 ReleaseFrameShellViewHook · 46927 ReleaseAllFrameShellViewHooks · 46938 ClearFrameShellViewHooks · 56406 SelectionMenuInvokeHook · 56580 ViewGetItemObjectHook · 56601 ViewGetFolderHook · 56609 ViewItemCountHook · 56628 ViewItemsHook · 56637 ViewGetSelectionHook · 56694 ViewDoRenameHook · 56699 ViewSelectItemHook · 56704 FolderSelectItemHook · 56783 MissingSymbolsDialogHook · 56880 DefViewGetItemsHook · 56904 DefViewBackgroundMenuHook · 56915 DefViewSelectionMenuHook · 56951 NewMenuInitializeHook · 56962 NewItemInvokeHook · 57154 DefViewPopupHook · 57258 DefViewSelectAndEditHook · 57624 TargetReadOnlyHook · 57631 NewItemSubCommandsCreateHook · 57641 CommandBarNavigatedHook · 57691 BarVoidHook · 57697 BarShellViewChangedHook · 57700 BarCommandStateInvalidatedHook · 57703 BarUpdateCommandsHook · 57706 BarInvalidateCommandsHook · 57712 BarNavigationStateHook · 57718 NavBarNavigationStateHook · 57724 BarConnectToViewHook · 57738 BarItemSetEnabledHook · 57776 AnyFolderMenuHook · 57790 FolderMenuCreateHook · 57825 ViewSettingsGetSortHook · 57841 ViewSettingsGetGroupByHook · 57859 DefViewApplyArrangeByHook · 57877 DefViewSetGroupByHook · 57891 InvokeMenuPresenterHook · 57900 DefViewInvokeMenuHook · 57965 StatusViewItemsHook · 57995 InstallSymbolHooks · 58575 TranslateAcceleratorHook · 58644 DispatchHook · 59708 LvAccentColor · 59721 LvSheetElapsedMs · 59725 LvSheetAnimating · 59728 LvSheetAmount · 59734 LvSheetHit · 59742 LvSheetChoose · 59758 LvSheetRender · 59825 LvSheetProc · 59888 LvRegisterSheetClass · 59904 LvSheetCaptureBackdrop · 59952 LvSheetBuildShadow · 59979 LvSheetCreateGraphics · 60028 LvRunCloseSheet · 60097 LvCountExplorerTabs · 60108 LvConfirmCloseFallback · 60128 LvApplyFrameColor · 60157 LvIsTabHost · 60163 LvTabBrowser · 60167 LvTabFolder · 60180 LvReopenRemember · 60188 LvReopenTabClosed · 60212 LvReopenLast · 60233 LvReopenArrived · 60252 LvReopenKeyHook · 60274 LvReopenHookThread · 60292 LvTabSubclass · 60306 LvReopenEnumTabs · 60314 LvReopenShutdown · 60327 LvConfirmCloseSubclass · 60364 LvNavTreeSubclass · 60384 LvIsExplorerNavTree · 60390 LvAttachNavTree · 60398 LvDetachNavTree · 60404 LvNavEnumChildren · 60409 LvCreateWindowExWHook · 60428 LvConfirmEnumFrames · 60448 LvNewestFirstApplies · 60467 LvSortNewestFirst · 60485 LvCreateViewWindow3Hook · 60501 LvCreateViewWindow3Address · 60519 ReleaseHookedModules · 60523 Wh_ModInit · 60594 Wh_ModAfterInit · 60601 Wh_ModSettingsChanged · 60612 Wh_ModBeforeUninit · … e mais 1
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1844 linhas novas ou trocadas, em 54 trechos. Os maiores:
  - 59666–60517 (852): struct LvSheet
  - 44800–45198 (399): struct LvVideoJob
  - 33143–33325 (183): LvClearRootEffect()
  - 314–406 (93): struct LvFrameMeter
  - 168–215 (48): - newestFirst: true
  - 2–45 (44): @id              explorer-gpu-lv
  - 50283–50316 (34): struct Query
  - 32781–32805 (25): SwipeCurve()
  - 2094–2117 (24): LvParseHex()
  - 8268–8284 (17): EaseScrollSmoothing()
  - 24030–24044 (15): struct SelectionAxisMotion
  - 76–87 (12): - zebraStripes: false
  - 11070–11081 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 10499–10509 (11): if()
  - 6813–6822 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 10448–10457 (10): LvThemeValue()
  - 60595–60603 (9): Wh_ModSettingsChanged()
  - 2409–2416 (8): lv: the owner's curve everywhere (slow-fast-slow cubic, no o
  - 34115–34122 (8): if (state.lvEntranceActive && !compositionFrame.Rows()) {
  - 34388–34395 (8): lv: free space, size and percentage under each drive's bar.
  - 34829–34836 (8): LvOnPresented(state);
  - 53599–53605 (7): if (!PresentationVisible(state)) {
  - 116–121 (6): $description: Higher = stronger highlight; lower = subtler h
  - 276–281 (6): #include <d3d11_4.h>
  - 29367–29372 (6): lv: pointer feedback is instant; the thumb snaps to its hove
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
