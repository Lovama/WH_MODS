# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (43801 linhas) · versão 1.1.1-lv.9 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `enableLogging`
- **Ganchos e escutas** (25):
  - 26268: `IShellView::SelectItem(NULL)`
  - 26279: `IFolderView2::SelectAndPositionItems(0)`
  - 31580: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 31590: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 33044: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 33126: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 33791: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 40484: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 40491: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 40498: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 40504: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 40507: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 43447: `HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, LvReopenKeyHook, nullptr, threadId);`
  - 43703: `if (!WindhawkUtils::SetFunctionHook(ShowWindow, NativeShowWindowHook, &g_showWindowOriginal) ||`
  - 43704: `!WindhawkUtils::SetFunctionHook(ShowWindowAsync, NativeShowWindowAsyncHook, &g_showWindowAsyncOrigin`
  - 43705: `!WindhawkUtils::SetFunctionHook(SetWindowPos, NativeSetWindowPosHook, &g_setWindowPosOriginal) ||`
  - 43706: `!WindhawkUtils::SetFunctionHook(DeferWindowPos, NativeDeferWindowPosHook, &g_deferWindowPosOriginal)`
  - 43708: `if (!WindhawkUtils::SetFunctionHook(DispatchMessageW,DispatchHook,&g_dispatchOriginal))`
  - 43713: `WindhawkUtils::SetFunctionHook(TranslateAcceleratorW,`
  - 43717: `const bool getDcHooked = WindhawkUtils::SetFunctionHook(GetDC, GetDcHook, &g_getDcOriginal);`
  - 43719: `WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDcHook, &g_releaseDcOriginal);`
  - 43723: `WindhawkUtils::SetFunctionHook(reinterpret_cast<NewMenuInvoke_t>(invoke),`
  - 43726: `WindhawkUtils::SetFunctionHook(CreateWindowExW, LvCreateWindowExWHook, &g_lvCreateWindowExWOriginal)`
  - 43729: `WindhawkUtils::SetFunctionHook(reinterpret_cast<LvCreateViewWindow3_t>(createView),`
  - 43738: `if(!structureEvent || !WindhawkUtils::SetFunctionHook(structureEvent,RaiseStructureEventHook,&g_rais`
- **Mapa** (1298 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1244 RegisterFrameHookReleaseMessage · 1390 LvParseHex · 1402 LvRefreshDarkApps · 3079 GetDcHook · 3084 ReleaseDcHook · 6864 NativeShowWindowHook · 6872 NativeShowWindowAsyncHook · 6881 NativeSetWindowPosHook · 6889 NativeDeferWindowPosHook · 7048 RaiseStructureEventHook · 7738 LvThemeValue · 23775 LvEaseAnimation · 23791 LvClearRootEffect · 23800 LvPrimeRootHidden · 23810 LvAnimateRoot · 23828 LvBeginFramePolicies · 23848 LvEntranceAmount · 23862 LvEnsureListBackground · 23908 LvOnPresented · 23924 LvDriveSpaceText · 32997 ColdAttachGetMessageHook · 33249 FrameHookCleanupSubclass · 33264 ReleaseFrameHookResources · 33365 ReleaseFrameShellViewHook · 33385 ReleaseAllFrameShellViewHooks · 33396 ClearFrameShellViewHooks · 41420 NewMenuInvokeHook · 41743 TranslateAcceleratorHook · 41812 DispatchHook · 42871 LvAccentColor · 42884 LvSheetElapsedMs · 42888 LvSheetAnimating · 42891 LvSheetAmount · 42897 LvSheetHit · 42905 LvSheetChoose · 42921 LvSheetRender · 42988 LvSheetProc · 43051 LvRegisterSheetClass · 43067 LvSheetCaptureBackdrop · 43115 LvSheetBuildShadow · 43142 LvSheetCreateGraphics · 43191 LvRunCloseSheet · 43260 LvCountExplorerTabs · 43271 LvConfirmCloseFallback · 43291 LvApplyFrameColor · 43320 LvIsTabHost · 43326 LvTabBrowser · 43330 LvTabFolder · 43343 LvReopenRemember · 43351 LvReopenTabClosed · 43375 LvReopenLast · 43396 LvReopenArrived · 43415 LvReopenKeyHook · 43437 LvReopenHookThread · 43455 LvTabSubclass · 43469 LvReopenEnumTabs · 43477 LvReopenShutdown · 43490 LvConfirmCloseSubclass · 43527 LvNavTreeSubclass · 43547 LvIsExplorerNavTree · 43553 LvAttachNavTree · 43561 LvDetachNavTree · 43567 LvNavEnumChildren · 43572 LvCreateWindowExWHook · 43591 LvConfirmEnumFrames · 43611 LvNewestFirstApplies · 43630 LvSortNewestFirst · 43648 LvCreateViewWindow3Hook · 43664 LvCreateViewWindow3Address · 43681 Wh_ModInit · 43743 Wh_ModAfterInit · 43747 Wh_ModSettingsChanged · 43758 Wh_ModBeforeUninit · 43765 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1270 linhas novas ou trocadas, em 41 trechos. Os maiores:
  - 42829–43680 (852): struct LvSheet
  - 23762–23942 (181): LvClearRootEffect()
  - 141–199 (59): - reopenClosedTab: true
  - 2–44 (43): @id              explorer-gpu-lv
  - 35893–35926 (34): struct Query
  - 1383–1406 (24): LvParseHex()
  - 7736–7753 (18): LvThemeValue()
  - 24546–24561 (16): int lvRank = 0; // lv: on-screen order for the entrance casc
  - 72–84 (13): - zebraStripes: false
  - 5017–5026 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 8118–8127 (10): g_animateHover.store(false); // lv: hover snaps on the frame
  - 5827–5835 (9): EaseInOutCubic()
  - 24748–24755 (8): lv: free space, size and percentage under each drive's bar.
  - 38781–38787 (7): if (!PresentationVisible(state)) {
  - 20565–20570 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 43725–43730 (6): lv: confirm closing several tabs (optional; Explorer works w
  - 43744–43749 (6): Wh_ModSettingsChanged()
  - 21636–21639 (4): lv: zero start tangent = smoothstep (slow-fast-slow); repeat
  - 43767–43770 (4): EnumWindows(LvConfirmEnumFrames, 0);
  - 1527–1528 (2): std::atomic<bool> g_lvNewestFirst{true};  // lv: folders ope
  - 6074–6075 (2): return state.lvEntranceActive || state.lvRootEffect ||
  - 8003–8004 (2): static const UINT themeChanged = RegisterWindowMessageW(L"Lv
  - 8100–8101 (2): g_lvNewestFirst.store(intSetting(L"Columns.newestFirst") != 
  - 5295–5295 (1): X()
  - 5896–5896 (1): group.fraction = group.from + (group.to-group.from)*EaseInOu
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 88 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 221 (Conexões (2026-12-12): Tema, Espiar com ), 591 (Explorer GPU (lv) lv.8: pastas do mais n), 616 (Explorer GPU (lv) lv.9: reabrir aba fech)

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
