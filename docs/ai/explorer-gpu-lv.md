# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (44223 linhas) · versão 1.1.1-lv.10 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `enableLogging`
- **Ganchos e escutas** (25):
  - 26281: `IShellView::SelectItem(NULL)`
  - 26292: `IFolderView2::SelectAndPositionItems(0)`
  - 31593: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 31603: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 33458: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 33540: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 34205: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 40904: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 40911: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 40918: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 40924: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 40927: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 43867: `HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, LvReopenKeyHook, nullptr, threadId);`
  - 44123: `if (!WindhawkUtils::SetFunctionHook(ShowWindow, NativeShowWindowHook, &g_showWindowOriginal) ||`
  - 44124: `!WindhawkUtils::SetFunctionHook(ShowWindowAsync, NativeShowWindowAsyncHook, &g_showWindowAsyncOrigin`
  - 44125: `!WindhawkUtils::SetFunctionHook(SetWindowPos, NativeSetWindowPosHook, &g_setWindowPosOriginal) ||`
  - 44126: `!WindhawkUtils::SetFunctionHook(DeferWindowPos, NativeDeferWindowPosHook, &g_deferWindowPosOriginal)`
  - 44128: `if (!WindhawkUtils::SetFunctionHook(DispatchMessageW,DispatchHook,&g_dispatchOriginal))`
  - 44133: `WindhawkUtils::SetFunctionHook(TranslateAcceleratorW,`
  - 44137: `const bool getDcHooked = WindhawkUtils::SetFunctionHook(GetDC, GetDcHook, &g_getDcOriginal);`
  - 44139: `WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDcHook, &g_releaseDcOriginal);`
  - 44143: `WindhawkUtils::SetFunctionHook(reinterpret_cast<NewMenuInvoke_t>(invoke),`
  - 44146: `WindhawkUtils::SetFunctionHook(CreateWindowExW, LvCreateWindowExWHook, &g_lvCreateWindowExWOriginal)`
  - 44149: `WindhawkUtils::SetFunctionHook(reinterpret_cast<LvCreateViewWindow3_t>(createView),`
  - 44158: `if(!structureEvent || !WindhawkUtils::SetFunctionHook(structureEvent,RaiseStructureEventHook,&g_rais`
- **Mapa** (1305 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1255 RegisterFrameHookReleaseMessage · 1401 LvParseHex · 1413 LvRefreshDarkApps · 3091 GetDcHook · 3096 ReleaseDcHook · 6876 NativeShowWindowHook · 6884 NativeShowWindowAsyncHook · 6893 NativeSetWindowPosHook · 6901 NativeDeferWindowPosHook · 7060 RaiseStructureEventHook · 7750 LvThemeValue · 23788 LvEaseAnimation · 23804 LvClearRootEffect · 23813 LvPrimeRootHidden · 23823 LvAnimateRoot · 23841 LvBeginFramePolicies · 23861 LvEntranceAmount · 23875 LvEnsureListBackground · 23921 LvOnPresented · 23937 LvDriveSpaceText · 31910 LvIsVideoPath · 31922 LvVideoFade · 31932 LvVideoRun · 32163 LvVideoStop · 32184 LvVideoPlaying · 32192 LvVideoStopFor · 32196 LvVideoHover · 33411 ColdAttachGetMessageHook · 33663 FrameHookCleanupSubclass · 33678 ReleaseFrameHookResources · 33779 ReleaseFrameShellViewHook · 33799 ReleaseAllFrameShellViewHooks · 33810 ClearFrameShellViewHooks · 41840 NewMenuInvokeHook · 42163 TranslateAcceleratorHook · 42232 DispatchHook · 43291 LvAccentColor · 43304 LvSheetElapsedMs · 43308 LvSheetAnimating · 43311 LvSheetAmount · 43317 LvSheetHit · 43325 LvSheetChoose · 43341 LvSheetRender · 43408 LvSheetProc · 43471 LvRegisterSheetClass · 43487 LvSheetCaptureBackdrop · 43535 LvSheetBuildShadow · 43562 LvSheetCreateGraphics · 43611 LvRunCloseSheet · 43680 LvCountExplorerTabs · 43691 LvConfirmCloseFallback · 43711 LvApplyFrameColor · 43740 LvIsTabHost · 43746 LvTabBrowser · 43750 LvTabFolder · 43763 LvReopenRemember · 43771 LvReopenTabClosed · 43795 LvReopenLast · 43816 LvReopenArrived · 43835 LvReopenKeyHook · 43857 LvReopenHookThread · 43875 LvTabSubclass · 43889 LvReopenEnumTabs · 43897 LvReopenShutdown · 43910 LvConfirmCloseSubclass · 43947 LvNavTreeSubclass · 43967 LvIsExplorerNavTree · 43973 LvAttachNavTree · 43981 LvDetachNavTree · 43987 LvNavEnumChildren · 43992 LvCreateWindowExWHook · 44011 LvConfirmEnumFrames · 44031 LvNewestFirstApplies · 44050 LvSortNewestFirst · 44068 LvCreateViewWindow3Hook · 44084 LvCreateViewWindow3Address · 44101 Wh_ModInit · 44163 Wh_ModAfterInit · 44167 Wh_ModSettingsChanged · 44178 Wh_ModBeforeUninit · 44185 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 1693 linhas novas ou trocadas, em 45 trechos. Os maiores:
  - 43249–44100 (852): struct LvSheet
  - 31875–32282 (408): ItemTipHoverMoved()
  - 23775–23955 (181): LvClearRootEffect()
  - 146–204 (59): - reopenClosedTab: true
  - 2–44 (43): @id              explorer-gpu-lv
  - 36307–36340 (34): struct Query
  - 1394–1417 (24): LvParseHex()
  - 7748–7765 (18): LvThemeValue()
  - 24559–24574 (16): int lvRank = 0; // lv: on-screen order for the entrance casc
  - 72–84 (13): - zebraStripes: false
  - 8130–8141 (12): g_animateHover.store(false); // lv: hover snaps on the frame
  - 5029–5038 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 5839–5847 (9): EaseInOutCubic()
  - 24761–24768 (8): lv: free space, size and percentage under each drive's bar.
  - 39201–39207 (7): if (!PresentationVisible(state)) {
  - 264–269 (6): #include <d3d11_4.h>
  - 20578–20583 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 36368–36373 (6): lv: apertar, rolar, digitar, esconder ou fechar a lista para
  - 44145–44150 (6): lv: confirm closing several tabs (optional; Explorer works w
  - 44164–44169 (6): Wh_ModSettingsChanged()
  - 44187–44192 (6): LvVideoStop();  // lv
  - 117–121 (5): - videoPreview: true
  - 21649–21652 (4): lv: zero start tangent = smoothstep (slow-fast-slow); repeat
  - 1538–1540 (3): std::atomic<bool> g_lvNewestFirst{true};  // lv: folders ope
  - 6086–6087 (2): return state.lvEntranceActive || state.lvRootEffect ||
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 88 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 221 (Conexões (2026-12-12): Tema, Espiar com ), 591 (Explorer GPU (lv) lv.8: pastas do mais n), 616 (Explorer GPU (lv) lv.9: reabrir aba fech), 635 (Explorer GPU (lv) lv.10: vídeo na miniat)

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

