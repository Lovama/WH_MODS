# Flip 3D Alt+Tab (lv) (`alt-tab-flip-3d-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (9447 linhas) · versão 1.8.0-vsync.8 · roda em `windhawk.exe`
- **O que faz:** Alt+Tab com janelas ao vivo em 3D, travado no vsync do monitor, sem flashes ao trocar de janela
- **Configurações** (237): `style`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `monitor`, `cursor`, `activeWindow`, `cursor`, `activeWindow`, `currentMonitorOnly`, `allMonitorsKey`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `shortcut`, `altTab`, `winTab`, `both`, `altTab`, `winTab`, `both`, `winTabStyle`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `stickyShortcut`, `extraShortcuts`, `animationDuration`, `flipSpeed`, `showDelay`, `showOnSecondTab`, `tiltAngle`
- **Ganchos e escutas** (8):
  - 1675: `SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_module, 0);`
  - 1677: `Wh_Log(L"SetWindowsHookEx(WH_KEYBOARD_LL) failed: %u",`
  - 1741: `SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_module, 0);`
  - 1878: `SetWindowsHookExW(WH_GETMESSAGE, GetMessageProc, nullptr, threadId);`
  - 1880: `Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());`
  - 3489: `} else if (!RegisterHotKey(m_hwnd, shift,`
  - 3493: `Wh_Log(L"RegisterHotKey failed: %u", GetLastError());`
  - 9347: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (230 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp`): 1671 UpdateKeyboardHook · 1686 HookThreadProc · 1867 HookAltTabThread · 2443 LvThemeValue · 9269 EntryPoint_Hook · 9274 Wh_ModInit · 9359 Wh_ModAfterInit · 9420 Wh_ModSettingsChanged · 9434 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/alt-tab-flip-3d`): 748 linhas novas ou trocadas, em 31 trechos. Os maiores:
  - 3141–3312 (172): MarkMotionSkip()
  - 5985–6106 (122): Switcher::ResolveTaskbarPoints()
  - 7980–8100 (121): Switcher::WaitForVsyncSlot()
  - 598–695 (98): struct LvFrameMeter
  - 1311–1380 (70): QpcFrequency()
  - 2–31 (30): @id              alt-tab-flip-3d-vsync
  - 5625–5654 (30): NowSeconds()
  - 5580–5601 (22): while they move (a double image when frames come slowly).
  - 8283–8303 (21): See LogFrameStats. Gaps count only between frames drawn one 
  - 8138–8154 (17): lv: EaseInOut cubic towards the target, by the frame's time 
  - 2441–2455 (15): LvThemeValue()
  - 2913–2926 (14): Frames locked to the refreshes (see WaitForVsyncSlot): wheth
  - 3752–3765 (14): The exact rate first (see GetExactRefreshRate).
  - 3792–3804 (13): Without a lower limit, frames are locked to the refreshes th
  - 8211–8223 (13): Locked to the refreshes, the next call waits for the next on
  - 5539–5548 (10): While the switcher animates, its frames come before Explorer
  - 2802–2810 (9): enum class
  - 2688–2694 (7): vsync: where a minimized window comes from and goes back to:
  - 535–539 (5): - vsyncLock: true
  - 3023–3026 (4): vsync: the minimized window switched to, restored under (or,
  - 3042–3045 (4): lv: the flip is EaseInOut (no spring): the offset m_scroll -
  - 757–759 (3): D2D1_SHADOW_OPTIMIZATION_QUALITY: a true Gaussian at full re
  - 4018–4020 (3): RestoreMinimizeAnimation();
  - 385–386 (2): $description: Speed of the animation when flipping between w
  - 951–952 (2): One frame per refresh, at a fixed point of it (see WaitForVs
- **Citado em:** `docs/TESTES.md`: 90 (alt-tab-flip-3d-vsync 1.8.0-vsync.5 (jan), 222 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Por que existe:** a animação do original dava enjoo ao dono. O original já desenha na GPU (D3D11 + D2D + WGC + DComp); o problema era um timer solto, fora do vsync. O fork prende cada quadro ao vsync (`qpcVBlank` do DWM + fase `kVsyncPhase` 0,2) e usa a taxa exata do `QueryDisplayConfig`.
- **Onde roda:** processo de ferramenta do `windhawk.exe` (32 bits!). A janela é `WS_EX_NOACTIVATE`, então o driver da NVIDIA a trata como fundo (30 fps). A solução foi uma exceção para o `windhawk.exe` no painel da NVIDIA, não código.
- **Log:** linhas "Session:" com os fps de cada abertura. Se o dono falar de engasgo, peça essas linhas primeiro.
- **Janelas minimizadas (vsync.3–5):** são restauradas cedo, atrás do overlay (`SPI_SETANIMATION` só na sessão, devolvido no fim). O cartão voa do botão da barra: UIA `Taskbar.TaskListButtonAutomationPeer` (~17 ms, em linha de execução própria; o resultado só entra com os cartões parados). O casamento é pelo AUMID, depois pelo exe. A barra do dono fica oculta: o ponto é preso dentro do monitor.
- **Ainda tem mola** nos passos do cartão (herança do original); não mudar sem perguntar.
- **vsync.7 (19/12): sem mola.** A troca entre janelas (Tab, roda, setas) era uma mola criticamente amortecida;
  agora é EaseInOut cúbico pelo tempo do quadro, 260 ms a 100 % (÷ 1,6 no estilo radial). O deslocamento
  `m_scroll - m_target` vai do valor de quando o alvo mudou até 0; mexidas que movem os dois juntos (volta da
  roda, janela fechada) não reiniciam. Um Tab no meio de uma troca começa outra do ponto em que está.
  Não medido na tela (precisa abrir o Alt+Tab de verdade): em TESTES.
- **vsync.8 (20/12): medidor de quadros** (linha "Flip 3D" no `lv-quadros.log`). Atenção ao ler: o Flip 3D não
  redesenha parado, então o "ritmo" fica em ~80 fps; o que vale é o log "Session" (20/12: 152 quadros, 27 vsyncs
  perdidos em 1,8 s, pior intervalo 11 ms, Present 1,9 ms).
