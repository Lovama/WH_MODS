# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (43593 linhas) · versão 1.1.1-lv.8 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `enableLogging`
- **Ganchos e escutas** (24):
  - 26261: `IShellView::SelectItem(NULL)`
  - 26272: `IFolderView2::SelectAndPositionItems(0)`
  - 31573: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 31583: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 33037: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 33119: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 33784: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 40477: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 40484: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 40491: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 40497: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 40500: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 43496: `if (!WindhawkUtils::SetFunctionHook(ShowWindow, NativeShowWindowHook, &g_showWindowOriginal) ||`
  - 43497: `!WindhawkUtils::SetFunctionHook(ShowWindowAsync, NativeShowWindowAsyncHook, &g_showWindowAsyncOrigin`
  - 43498: `!WindhawkUtils::SetFunctionHook(SetWindowPos, NativeSetWindowPosHook, &g_setWindowPosOriginal) ||`
  - 43499: `!WindhawkUtils::SetFunctionHook(DeferWindowPos, NativeDeferWindowPosHook, &g_deferWindowPosOriginal)`
  - 43501: `if (!WindhawkUtils::SetFunctionHook(DispatchMessageW,DispatchHook,&g_dispatchOriginal))`
  - 43506: `WindhawkUtils::SetFunctionHook(TranslateAcceleratorW,`
  - 43510: `const bool getDcHooked = WindhawkUtils::SetFunctionHook(GetDC, GetDcHook, &g_getDcOriginal);`
  - 43512: `WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDcHook, &g_releaseDcOriginal);`
  - 43516: `WindhawkUtils::SetFunctionHook(reinterpret_cast<NewMenuInvoke_t>(invoke),`
  - 43519: `WindhawkUtils::SetFunctionHook(CreateWindowExW, LvCreateWindowExWHook, &g_lvCreateWindowExWOriginal)`
  - 43522: `WindhawkUtils::SetFunctionHook(reinterpret_cast<LvCreateViewWindow3_t>(createView),`
  - 43531: `if(!structureEvent || !WindhawkUtils::SetFunctionHook(structureEvent,RaiseStructureEventHook,&g_rais`
- **Mapa** (1286 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1239 RegisterFrameHookReleaseMessage · 1385 LvParseHex · 1397 LvRefreshDarkApps · 3073 GetDcHook · 3078 ReleaseDcHook · 6858 NativeShowWindowHook · 6866 NativeShowWindowAsyncHook · 6875 NativeSetWindowPosHook · 6883 NativeDeferWindowPosHook · 7042 RaiseStructureEventHook · 7732 LvThemeValue · 23768 LvEaseAnimation · 23784 LvClearRootEffect · 23793 LvPrimeRootHidden · 23803 LvAnimateRoot · 23821 LvBeginFramePolicies · 23841 LvEntranceAmount · 23855 LvEnsureListBackground · 23901 LvOnPresented · 23917 LvDriveSpaceText · 32990 ColdAttachGetMessageHook · 33242 FrameHookCleanupSubclass · 33257 ReleaseFrameHookResources · 33358 ReleaseFrameShellViewHook · 33378 ReleaseAllFrameShellViewHooks · 33389 ClearFrameShellViewHooks · 41413 NewMenuInvokeHook · 41736 TranslateAcceleratorHook · 41805 DispatchHook · 42864 LvAccentColor · 42877 LvSheetElapsedMs · 42881 LvSheetAnimating · 42884 LvSheetAmount · 42890 LvSheetHit · 42898 LvSheetChoose · 42914 LvSheetRender · 42981 LvSheetProc · 43044 LvRegisterSheetClass · 43060 LvSheetCaptureBackdrop · 43108 LvSheetBuildShadow · 43135 LvSheetCreateGraphics · 43184 LvRunCloseSheet · 43253 LvCountExplorerTabs · 43264 LvConfirmCloseFallback · 43284 LvApplyFrameColor · 43298 LvConfirmCloseSubclass · 43325 LvNavTreeSubclass · 43345 LvIsExplorerNavTree · 43351 LvAttachNavTree · 43359 LvDetachNavTree · 43365 LvNavEnumChildren · 43370 LvCreateWindowExWHook · 43386 LvConfirmEnumFrames · 43404 LvNewestFirstApplies · 43423 LvSortNewestFirst · 43441 LvCreateViewWindow3Hook · 43457 LvCreateViewWindow3Address · 43474 Wh_ModInit · 43536 Wh_ModAfterInit · 43540 Wh_ModSettingsChanged · 43551 Wh_ModBeforeUninit · 43558 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1062 linhas novas ou trocadas, em 41 trechos. Os maiores:
  - 42822–43473 (652): struct LvSheet
  - 23755–23935 (181): LvClearRootEffect()
  - 2–44 (43): @id              explorer-gpu-lv
  - 153–194 (42): - newestFirst: true
  - 35886–35919 (34): struct Query
  - 1378–1401 (24): LvParseHex()
  - 7730–7747 (18): LvThemeValue()
  - 24539–24554 (16): int lvRank = 0; // lv: on-screen order for the entrance casc
  - 72–84 (13): - zebraStripes: false
  - 5011–5020 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 8111–8120 (10): g_animateHover.store(false); // lv: hover snaps on the frame
  - 5821–5829 (9): EaseInOutCubic()
  - 24741–24748 (8): lv: free space, size and percentage under each drive's bar.
  - 38774–38780 (7): if (!PresentationVisible(state)) {
  - 20558–20563 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 43518–43523 (6): lv: confirm closing several tabs (optional; Explorer works w
  - 43537–43542 (6): Wh_ModSettingsChanged()
  - 21629–21632 (4): lv: zero start tangent = smoothstep (slow-fast-slow); repeat
  - 43560–43562 (3): EnumWindows(LvConfirmEnumFrames, 0);
  - 6068–6069 (2): return state.lvEntranceActive || state.lvRootEffect ||
  - 7997–7998 (2): static const UINT themeChanged = RegisterWindowMessageW(L"Lv
  - 1522–1522 (1): std::atomic<bool> g_lvNewestFirst{true};  // lv: folders ope
  - 5289–5289 (1): X()
  - 5890–5890 (1): group.fraction = group.from + (group.to-group.from)*EaseInOu
  - 8094–8094 (1): g_lvNewestFirst.store(intSetting(L"Columns.newestFirst") != 
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 86 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 221 (Conexões (2026-12-12): Tema, Espiar com ), 585 (Explorer GPU (lv) lv.8: pastas do mais n)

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

