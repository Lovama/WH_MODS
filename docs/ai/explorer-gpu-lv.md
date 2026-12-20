# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (60544 linhas) · versão 1.2.3-lv.12 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `logVerbosity`
- **Ganchos e escutas** (76):
  - 36086: `IShellView::SelectItem(NULL)`
  - 36097: `IFolderView2::SelectAndPositionItems(0)`
  - 44311: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 44321: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 46452: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 46459: `subscription->paint=SetWindowsHookExW(WH_CALLWNDPROC,ColdAttachPaintHook,nullptr,thread);`
  - 46537: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 47319: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 55244: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 55251: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 55258: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 55264: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 55267: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 56627: `if (ShellImplementation(slots[0])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetItemObject`
  - 56629: `if (ShellImplementation(slots[1])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItemCount_t>(`
  - 56631: `if (ShellImplementation(slots[2])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewItems_t>(slot`
  - 56633: `if (ShellImplementation(slots[3])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetSelection_`
  - 56635: `if (ShellImplementation(slots[4])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewSelectItem_t>`
  - 56637: `if (ShellImplementation(slots[5])) WindhawkUtils::SetFunctionHook(reinterpret_cast<FolderSelectItem_`
  - 56639: `if (ShellImplementation(slots[6])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewDoRename_t>(s`
  - 56641: `if (ShellImplementation(slots[7])) WindhawkUtils::SetFunctionHook(reinterpret_cast<ViewGetFolder_t>(`
  - 56691: `if (const HHOOK hook = SetWindowsHookExW(WH_CBT, MissingSymbolsDialogHook, nullptr, GetCurrentThread`
  - 57887: `public: virtual long __cdecl CDefView::OnBackgroundContextMenu(struct tagPOINT const *)`
  - 57889: `public: virtual long __cdecl CDefView::OnSelectionContextMenu(struct tagPOINT const *)`
  - 57891: `private: long __cdecl CDefView::_GetItems(unsigned int,int,struct _GUID const &,void * *)`
  - 57893: `public: virtual long __cdecl CDefView::SelectAndEditItem(struct _ITEMIDLIST_ABSOLUTE const *,int)`
  - 57895: `private: long __cdecl CDefView::_DoContextMenuPopup(struct IUnknown *,unsigned int,struct tagPOINT,e`
  - 57897: `private: void __cdecl CDefView::CleanupAfterContextMenu(void)`
  - 57899: `public: virtual long __cdecl CNewItemSubCommand::Invoke(struct IShellItemArray *,struct IBindCtx *)`
  - 57903: `public: static long __cdecl CEnumNewItemSubCommands::s_CreateInstance(struct _ITEMIDLIST_ABSOLUTE co`
  - … e mais 46 (`grep -n "Wh_SetFunctionHook\|::" mods/explorer-gpu/explorer-gpu-lv.wh.cpp`)
- **Mapa** (1878 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1843 RegisterFrameHookReleaseMessage · 2008 LvParseHex · 2020 LvRefreshDarkApps · 4098 GetDcHook · 4103 ReleaseDcHook · 9405 NativeShowWindowHook · 9413 NativeShowWindowAsyncHook · 9422 NativeSetWindowPosHook · 9430 NativeDeferWindowPosHook · 9589 RaiseStructureEventHook · 10346 LvThemeValue · 33049 LvEaseAnimation · 33065 LvClearRootEffect · 33074 LvPrimeRootHidden · 33084 LvAnimateRoot · 33102 LvBeginFramePolicies · 33122 LvEntranceAmount · 33136 LvEnsureListBackground · 33182 LvOnPresented · 33198 LvDriveSpaceText · 44711 LvIsVideoPath · 44723 LvVideoFade · 44733 LvVideoRun · 44964 LvVideoStop · 44985 LvVideoPlaying · 44993 LvVideoStopFor · 44997 LvVideoHover · 46387 ColdAttachPaintHook · 46401 ColdAttachGetMessageHook · 46663 FrameHookCleanupSubclass · 46678 ReleaseFrameHookResources · 46792 ReleaseFrameShellViewHook · 46812 ReleaseAllFrameShellViewHooks · 46823 ClearFrameShellViewHooks · 56291 SelectionMenuInvokeHook · 56465 ViewGetItemObjectHook · 56486 ViewGetFolderHook · 56494 ViewItemCountHook · 56513 ViewItemsHook · 56522 ViewGetSelectionHook · 56579 ViewDoRenameHook · 56584 ViewSelectItemHook · 56589 FolderSelectItemHook · 56668 MissingSymbolsDialogHook · 56765 DefViewGetItemsHook · 56789 DefViewBackgroundMenuHook · 56800 DefViewSelectionMenuHook · 56836 NewMenuInitializeHook · 56847 NewItemInvokeHook · 57039 DefViewPopupHook · 57143 DefViewSelectAndEditHook · 57509 TargetReadOnlyHook · 57516 NewItemSubCommandsCreateHook · 57526 CommandBarNavigatedHook · 57576 BarVoidHook · 57582 BarShellViewChangedHook · 57585 BarCommandStateInvalidatedHook · 57588 BarUpdateCommandsHook · 57591 BarInvalidateCommandsHook · 57597 BarNavigationStateHook · 57603 NavBarNavigationStateHook · 57609 BarConnectToViewHook · 57623 BarItemSetEnabledHook · 57661 AnyFolderMenuHook · 57675 FolderMenuCreateHook · 57710 ViewSettingsGetSortHook · 57726 ViewSettingsGetGroupByHook · 57744 DefViewApplyArrangeByHook · 57762 DefViewSetGroupByHook · 57776 InvokeMenuPresenterHook · 57785 DefViewInvokeMenuHook · 57850 StatusViewItemsHook · 57880 InstallSymbolHooks · 58460 TranslateAcceleratorHook · 58529 DispatchHook · 59593 LvAccentColor · 59606 LvSheetElapsedMs · 59610 LvSheetAnimating · 59613 LvSheetAmount · 59619 LvSheetHit · 59627 LvSheetChoose · 59643 LvSheetRender · 59710 LvSheetProc · 59773 LvRegisterSheetClass · 59789 LvSheetCaptureBackdrop · 59837 LvSheetBuildShadow · 59864 LvSheetCreateGraphics · 59913 LvRunCloseSheet · 59982 LvCountExplorerTabs · 59993 LvConfirmCloseFallback · 60013 LvApplyFrameColor · 60042 LvIsTabHost · 60048 LvTabBrowser · 60052 LvTabFolder · 60065 LvReopenRemember · 60073 LvReopenTabClosed · 60097 LvReopenLast · 60118 LvReopenArrived · 60137 LvReopenKeyHook · 60159 LvReopenHookThread · 60177 LvTabSubclass · 60191 LvReopenEnumTabs · 60199 LvReopenShutdown · 60212 LvConfirmCloseSubclass · 60249 LvNavTreeSubclass · 60269 LvIsExplorerNavTree · 60275 LvAttachNavTree · 60283 LvDetachNavTree · 60289 LvNavEnumChildren · 60294 LvCreateWindowExWHook · 60313 LvConfirmEnumFrames · 60333 LvNewestFirstApplies · 60352 LvSortNewestFirst · 60370 LvCreateViewWindow3Hook · 60386 LvCreateViewWindow3Address · 60404 ReleaseHookedModules · 60408 Wh_ModInit · 60479 Wh_ModAfterInit · 60486 Wh_ModSettingsChanged · 60497 Wh_ModBeforeUninit · … e mais 1
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1725 linhas novas ou trocadas, em 49 trechos. Os maiores:
  - 59551–60402 (852): struct LvSheet
  - 44685–45083 (399): struct LvVideoJob
  - 33036–33216 (181): LvClearRootEffect()
  - 168–215 (48): - newestFirst: true
  - 2–45 (44): @id              explorer-gpu-lv
  - 50168–50201 (34): struct Query
  - 32674–32698 (25): SwipeCurve()
  - 2001–2024 (24): LvParseHex()
  - 23923–23937 (15): struct SelectionAxisMotion
  - 76–87 (12): - zebraStripes: false
  - 10966–10977 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 10395–10405 (11): if()
  - 6712–6721 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 10344–10353 (10): LvThemeValue()
  - 8173–8181 (9): EaseInOutCubic()
  - 60480–60488 (9): Wh_ModSettingsChanged()
  - 34007–34014 (8): if (state.lvEntranceActive && !compositionFrame.Rows()) {
  - 34280–34287 (8): lv: free space, size and percentage under each drive's bar.
  - 53484–53490 (7): if (!PresentationVisible(state)) {
  - 116–121 (6): $description: Higher = stronger highlight; lower = subtler h
  - 276–281 (6): #include <d3d11_4.h>
  - 29260–29265 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 50240–50245 (6): lv: apertar, rolar, digitar, esconder ou fechar a lista para
  - 60447–60452 (6): lv: confirm closing several tabs (optional; Explorer works w
  - 60507–60512 (6): LvVideoStop();  // lv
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
