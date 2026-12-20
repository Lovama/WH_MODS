# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (60547 linhas) · versão 1.2.3-lv.13 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `logVerbosity`
- **Ganchos e escutas** (76):
  - 36089: `IShellView::SelectItem(NULL)`
  - 36100: `IFolderView2::SelectAndPositionItems(0)`
  - 44314: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 44324: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 46455: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 46462: `subscription->paint=SetWindowsHookExW(WH_CALLWNDPROC,ColdAttachPaintHook,nullptr,thread);`
  - 46540: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 47322: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 55247: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 55254: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 55261: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 55267: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 55270: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 56630: `if (ShellImplementation(slots[0])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetItemObject`
  - 56632: `if (ShellImplementation(slots[1])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItemCount_t>(`
  - 56634: `if (ShellImplementation(slots[2])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItems_t>(slot`
  - 56636: `if (ShellImplementation(slots[3])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetSelection_`
  - 56638: `if (ShellImplementation(slots[4])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewSelectItem_t>`
  - 56640: `if (ShellImplementation(slots[5])) WindhawkUtils::SetFunctionHook(reinterpret_cast<FolderSelectItem_`
  - 56642: `if (ShellImplementation(slots[6])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewDoRename_t>(s`
  - 56644: `if (ShellImplementation(slots[7])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetFolder_t>(`
  - 56694: `if (const HHOOK hook = SetWindowsHookExW(WH_CBT, MissingSymbolsDialogHook, nullptr, GetCurrentThread`
  - 57890: `public: virtual long __cdecl CDefView::OnBackgroundContextMenu(struct tagPOINT const *)`
  - 57892: `public: virtual long __cdecl CDefView::OnSelectionContextMenu(struct tagPOINT const *)`
  - 57894: `private: long __cdecl CDefView::_GetItems(unsigned int,int,struct _GUID const &,void * *)`
  - 57896: `public: virtual long __cdecl CDefView::SelectAndEditItem(struct _ITEMIDLIST_ABSOLUTE const *,int)`
  - 57898: `private: long __cdecl CDefView::_DoContextMenuPopup(struct IUnknown *,unsigned int,struct tagPOINT,e`
  - 57900: `private: void __cdecl CDefView::CleanupAfterContextMenu(void)`
  - 57902: `public: virtual long __cdecl CNewItemSubCommand::Invoke(struct IShellItemArray *,struct IBindCtx *)`
  - 57906: `public: static long __cdecl CEnumNewItemSubCommands::s_CreateInstance(struct _ITEMIDLIST_ABSOLUTE co`
  - … e mais 46 (`grep -n "Wh_SetFunctionHook\|::" mods/explorer-gpu/explorer-gpu-lv.wh.cpp`)
- **Mapa** (1878 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1843 RegisterFrameHookReleaseMessage · 2008 LvParseHex · 2020 LvRefreshDarkApps · 4098 GetDcHook · 4103 ReleaseDcHook · 9405 NativeShowWindowHook · 9413 NativeShowWindowAsyncHook · 9422 NativeSetWindowPosHook · 9430 NativeDeferWindowPosHook · 9589 RaiseStructureEventHook · 10346 LvThemeValue · 33052 LvEaseAnimation · 33068 LvClearRootEffect · 33077 LvPrimeRootHidden · 33087 LvAnimateRoot · 33105 LvBeginFramePolicies · 33125 LvEntranceAmount · 33139 LvEnsureListBackground · 33185 LvOnPresented · 33201 LvDriveSpaceText · 44714 LvIsVideoPath · 44726 LvVideoFade · 44736 LvVideoRun · 44967 LvVideoStop · 44988 LvVideoPlaying · 44996 LvVideoStopFor · 45000 LvVideoHover · 46390 ColdAttachPaintHook · 46404 ColdAttachGetMessageHook · 46666 FrameHookCleanupSubclass · 46681 ReleaseFrameHookResources · 46795 ReleaseFrameShellViewHook · 46815 ReleaseAllFrameShellViewHooks · 46826 ClearFrameShellViewHooks · 56294 SelectionMenuInvokeHook · 56468 ViewGetItemObjectHook · 56489 ViewGetFolderHook · 56497 ViewItemCountHook · 56516 ViewItemsHook · 56525 ViewGetSelectionHook · 56582 ViewDoRenameHook · 56587 ViewSelectItemHook · 56592 FolderSelectItemHook · 56671 MissingSymbolsDialogHook · 56768 DefViewGetItemsHook · 56792 DefViewBackgroundMenuHook · 56803 DefViewSelectionMenuHook · 56839 NewMenuInitializeHook · 56850 NewItemInvokeHook · 57042 DefViewPopupHook · 57146 DefViewSelectAndEditHook · 57512 TargetReadOnlyHook · 57519 NewItemSubCommandsCreateHook · 57529 CommandBarNavigatedHook · 57579 BarVoidHook · 57585 BarShellViewChangedHook · 57588 BarCommandStateInvalidatedHook · 57591 BarUpdateCommandsHook · 57594 BarInvalidateCommandsHook · 57600 BarNavigationStateHook · 57606 NavBarNavigationStateHook · 57612 BarConnectToViewHook · 57626 BarItemSetEnabledHook · 57664 AnyFolderMenuHook · 57678 FolderMenuCreateHook · 57713 ViewSettingsGetSortHook · 57729 ViewSettingsGetGroupByHook · 57747 DefViewApplyArrangeByHook · 57765 DefViewSetGroupByHook · 57779 InvokeMenuPresenterHook · 57788 DefViewInvokeMenuHook · 57853 StatusViewItemsHook · 57883 InstallSymbolHooks · 58463 TranslateAcceleratorHook · 58532 DispatchHook · 59596 LvAccentColor · 59609 LvSheetElapsedMs · 59613 LvSheetAnimating · 59616 LvSheetAmount · 59622 LvSheetHit · 59630 LvSheetChoose · 59646 LvSheetRender · 59713 LvSheetProc · 59776 LvRegisterSheetClass · 59792 LvSheetCaptureBackdrop · 59840 LvSheetBuildShadow · 59867 LvSheetCreateGraphics · 59916 LvRunCloseSheet · 59985 LvCountExplorerTabs · 59996 LvConfirmCloseFallback · 60016 LvApplyFrameColor · 60045 LvIsTabHost · 60051 LvTabBrowser · 60055 LvTabFolder · 60068 LvReopenRemember · 60076 LvReopenTabClosed · 60100 LvReopenLast · 60121 LvReopenArrived · 60140 LvReopenKeyHook · 60162 LvReopenHookThread · 60180 LvTabSubclass · 60194 LvReopenEnumTabs · 60202 LvReopenShutdown · 60215 LvConfirmCloseSubclass · 60252 LvNavTreeSubclass · 60272 LvIsExplorerNavTree · 60278 LvAttachNavTree · 60286 LvDetachNavTree · 60292 LvNavEnumChildren · 60297 LvCreateWindowExWHook · 60316 LvConfirmEnumFrames · 60336 LvNewestFirstApplies · 60355 LvSortNewestFirst · 60373 LvCreateViewWindow3Hook · 60389 LvCreateViewWindow3Address · 60407 ReleaseHookedModules · 60411 Wh_ModInit · 60482 Wh_ModAfterInit · 60489 Wh_ModSettingsChanged · 60500 Wh_ModBeforeUninit · … e mais 1
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1729 linhas novas ou trocadas, em 50 trechos. Os maiores:
  - 59554–60405 (852): struct LvSheet
  - 44688–45086 (399): struct LvVideoJob
  - 33039–33219 (181): LvClearRootEffect()
  - 168–215 (48): - newestFirst: true
  - 2–45 (44): @id              explorer-gpu-lv
  - 50171–50204 (34): struct Query
  - 32677–32701 (25): SwipeCurve()
  - 2001–2024 (24): LvParseHex()
  - 23926–23940 (15): struct SelectionAxisMotion
  - 76–87 (12): - zebraStripes: false
  - 10966–10977 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 10395–10405 (11): if()
  - 6712–6721 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 10344–10353 (10): LvThemeValue()
  - 8173–8181 (9): EaseInOutCubic()
  - 60483–60491 (9): Wh_ModSettingsChanged()
  - 34010–34017 (8): if (state.lvEntranceActive && !compositionFrame.Rows()) {
  - 34283–34290 (8): lv: free space, size and percentage under each drive's bar.
  - 53487–53493 (7): if (!PresentationVisible(state)) {
  - 116–121 (6): $description: Higher = stronger highlight; lower = subtler h
  - 276–281 (6): #include <d3d11_4.h>
  - 29263–29268 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 50243–50248 (6): lv: apertar, rolar, digitar, esconder ou fechar a lista para
  - 60450–60455 (6): lv: confirm closing several tabs (optional; Explorer works w
  - 60510–60515 (6): LvVideoStop();  // lv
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
