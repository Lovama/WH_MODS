# Explorer GPU (lv) (`explorer-gpu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/explorer-gpu/explorer-gpu-lv.wh.cpp` (43508 linhas) · versão 1.1.1-lv.7 · roda em `explorer.exe` · x86-64
- **O que faz:** Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas
- **Configurações** (11): `Appearance`, `Selection`, `Hover`, `Navigation`, `Gestures`, `Columns`, `Motion`, `Colors`, `ConfirmClose`, `theme`, `enableLogging`
- **Ganchos e escutas** (23):
  - 26254: `IShellView::SelectItem(NULL)`
  - 26265: `IFolderView2::SelectAndPositionItems(0)`
  - 31566: `mouseHook_=SetWindowsHookExW(WH_MOUSE,TrackMouse,nullptr,GetCurrentThreadId());`
  - 31576: `nativeVisualHook_=SetWinEventHook(EVENT_OBJECT_DESTROY,EVENT_OBJECT_HIDE,nullptr,NativePreviewVisibi`
  - 33030: `subscription->hook = SetWindowsHookExW(WH_GETMESSAGE,`
  - 33112: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 33777: `state.clipboardListenerInstalled = AddClipboardFormatListener(hwnd) != FALSE;`
  - 40470: `candidatePresentationHook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_PARENTCHANGE,`
  - 40477: `candidatePresentationMessages=SetWindowsHookExW(WH_CALLWNDPROC,NativeSurfaceMessages,nullptr,`
  - 40484: `candidateHook = SetWinEventHook(EVENT_OBJECT_CREATE,`
  - 40490: `candidateSelectionHook = SetWinEventHook(EVENT_OBJECT_FOCUS,`
  - 40493: `candidateForegroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,`
  - 43415: `if (!WindhawkUtils::SetFunctionHook(ShowWindow, NativeShowWindowHook, &g_showWindowOriginal) ||`
  - 43416: `!WindhawkUtils::SetFunctionHook(ShowWindowAsync, NativeShowWindowAsyncHook, &g_showWindowAsyncOrigin`
  - 43417: `!WindhawkUtils::SetFunctionHook(SetWindowPos, NativeSetWindowPosHook, &g_setWindowPosOriginal) ||`
  - 43418: `!WindhawkUtils::SetFunctionHook(DeferWindowPos, NativeDeferWindowPosHook, &g_deferWindowPosOriginal)`
  - 43420: `if (!WindhawkUtils::SetFunctionHook(DispatchMessageW,DispatchHook,&g_dispatchOriginal))`
  - 43425: `WindhawkUtils::SetFunctionHook(TranslateAcceleratorW,`
  - 43429: `const bool getDcHooked = WindhawkUtils::SetFunctionHook(GetDC, GetDcHook, &g_getDcOriginal);`
  - 43431: `WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDcHook, &g_releaseDcOriginal);`
  - 43435: `WindhawkUtils::SetFunctionHook(reinterpret_cast<NewMenuInvoke_t>(invoke),`
  - 43438: `WindhawkUtils::SetFunctionHook(CreateWindowExW, LvCreateWindowExWHook, &g_lvCreateWindowExWOriginal)`
  - 43446: `if(!structureEvent || !WindhawkUtils::SetFunctionHook(structureEvent,RaiseStructureEventHook,&g_rais`
- **Mapa** (1282 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/explorer-gpu/explorer-gpu-lv.wh.cpp`): 1234 RegisterFrameHookReleaseMessage · 1380 LvParseHex · 1392 LvRefreshDarkApps · 3067 GetDcHook · 3072 ReleaseDcHook · 6852 NativeShowWindowHook · 6860 NativeShowWindowAsyncHook · 6869 NativeSetWindowPosHook · 6877 NativeDeferWindowPosHook · 7036 RaiseStructureEventHook · 7726 LvThemeValue · 23761 LvEaseAnimation · 23777 LvClearRootEffect · 23786 LvPrimeRootHidden · 23796 LvAnimateRoot · 23814 LvBeginFramePolicies · 23834 LvEntranceAmount · 23848 LvEnsureListBackground · 23894 LvOnPresented · 23910 LvDriveSpaceText · 32983 ColdAttachGetMessageHook · 33235 FrameHookCleanupSubclass · 33250 ReleaseFrameHookResources · 33351 ReleaseFrameShellViewHook · 33371 ReleaseAllFrameShellViewHooks · 33382 ClearFrameShellViewHooks · 41406 NewMenuInvokeHook · 41729 TranslateAcceleratorHook · 41798 DispatchHook · 42857 LvAccentColor · 42870 LvSheetElapsedMs · 42874 LvSheetAnimating · 42877 LvSheetAmount · 42883 LvSheetHit · 42891 LvSheetChoose · 42907 LvSheetRender · 42974 LvSheetProc · 43037 LvRegisterSheetClass · 43053 LvSheetCaptureBackdrop · 43101 LvSheetBuildShadow · 43128 LvSheetCreateGraphics · 43177 LvRunCloseSheet · 43246 LvCountExplorerTabs · 43257 LvConfirmCloseFallback · 43277 LvApplyFrameColor · 43291 LvConfirmCloseSubclass · 43318 LvNavTreeSubclass · 43338 LvIsExplorerNavTree · 43344 LvAttachNavTree · 43352 LvDetachNavTree · 43358 LvNavEnumChildren · 43363 LvCreateWindowExWHook · 43379 LvConfirmEnumFrames · 43393 Wh_ModInit · 43451 Wh_ModAfterInit · 43455 Wh_ModSettingsChanged · 43466 Wh_ModBeforeUninit · 43473 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/gpu-accelerated-explorer-view, file-explorer-content-animation-pro, confirm-closing-multiple-explorer-tabs`): 977 linhas novas ou trocadas, em 39 trechos. Os maiores:
  - 42815–43392 (578): struct LvSheet
  - 23748–23928 (181): LvClearRootEffect()
  - 2–44 (43): @id              explorer-gpu-lv
  - 35879–35912 (34): struct Query
  - 157–189 (33): - Motion:
  - 1373–1396 (24): LvParseHex()
  - 7724–7741 (18): LvThemeValue()
  - 24532–24547 (16): int lvRank = 0; // lv: on-screen order for the entrance casc
  - 72–84 (13): - zebraStripes: false
  - 5005–5014 (10): lv: folder entrance and tab fade. Only lvTabFadeSerial cross
  - 8104–8113 (10): g_animateHover.store(false); // lv: hover snaps on the frame
  - 5815–5823 (9): EaseInOutCubic()
  - 24734–24741 (8): lv: free space, size and percentage under each drive's bar.
  - 38767–38773 (7): if (!PresentationVisible(state)) {
  - 20551–20556 (6): lv: pointer feedback is instant; the thumb snaps to its hove
  - 43452–43457 (6): Wh_ModSettingsChanged()
  - 21622–21625 (4): lv: zero start tangent = smoothstep (slow-fast-slow); repeat
  - 43475–43477 (3): EnumWindows(LvConfirmEnumFrames, 0);
  - 6062–6063 (2): return state.lvEntranceActive || state.lvRootEffect ||
  - 7991–7992 (2): static const UINT themeChanged = RegisterWindowMessageW(L"Lv
  - 43437–43438 (2): lv: confirm closing several tabs (optional; Explorer works w
  - 5283–5283 (1): X()
  - 5884–5884 (1): group.fraction = group.from + (group.to-group.from)*EaseInOu
  - 15217–15217 (1): return progress >= 1.f ? to : state.checkboxRevealFrom + (to
  - 15954–15954 (1): const float eased = EaseInOutCubic(UiTransitionProgress(stat
- **Citado em:** `docs/CONEXOES.md`: 41 (Posição exata de um item — Explorer GPU), 86 (Vidro próprio — Translucent Windows) · `docs/TESTES.md`: 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 221 (Conexões (2026-12-12): Tema, Espiar com )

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
- **Desligado em 14/12 para teste:** suspeito do travamento ao ligar e das quedas do XAML da barra (começaram 6 min depois de ele ser instalado, 10/12 21:14). Ver o item no PLANO.
