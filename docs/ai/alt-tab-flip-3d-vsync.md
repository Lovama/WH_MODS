# Flip 3D Alt+Tab (lv) (`alt-tab-flip-3d-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (9354 linhas) · versão 1.8.0-vsync.7 · roda em `windhawk.exe`
- **O que faz:** Alt+Tab com janelas ao vivo em 3D, travado no vsync do monitor, sem flashes ao trocar de janela
- **Configurações** (237): `style`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `monitor`, `cursor`, `activeWindow`, `cursor`, `activeWindow`, `currentMonitorOnly`, `allMonitorsKey`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `shortcut`, `altTab`, `winTab`, `both`, `altTab`, `winTab`, `both`, `winTabStyle`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `stickyShortcut`, `extraShortcuts`, `animationDuration`, `flipSpeed`, `showDelay`, `showOnSecondTab`, `tiltAngle`
- **Ganchos e escutas** (8):
  - 1585: `SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_module, 0);`
  - 1587: `Wh_Log(L"SetWindowsHookEx(WH_KEYBOARD_LL) failed: %u",`
  - 1651: `SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_module, 0);`
  - 1788: `SetWindowsHookExW(WH_GETMESSAGE, GetMessageProc, nullptr, threadId);`
  - 1790: `Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());`
  - 3399: `} else if (!RegisterHotKey(m_hwnd, shift,`
  - 3403: `Wh_Log(L"RegisterHotKey failed: %u", GetLastError());`
  - 9254: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (225 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp`): 1581 UpdateKeyboardHook · 1596 HookThreadProc · 1777 HookAltTabThread · 2353 LvThemeValue · 9176 EntryPoint_Hook · 9181 Wh_ModInit · 9266 Wh_ModAfterInit · 9327 Wh_ModSettingsChanged · 9341 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/alt-tab-flip-3d`): 655 linhas novas ou trocadas, em 31 trechos. Os maiores:
  - 3051–3222 (172): MarkMotionSkip()
  - 5895–6016 (122): Switcher::ResolveTaskbarPoints()
  - 7890–8009 (120): Switcher::WaitForVsyncSlot()
  - 1221–1290 (70): QpcFrequency()
  - 2–31 (30): @id              alt-tab-flip-3d-vsync
  - 5535–5564 (30): NowSeconds()
  - 5490–5511 (22): while they move (a double image when frames come slowly).
  - 8191–8210 (20): See LogFrameStats. Gaps count only between frames drawn one 
  - 8047–8063 (17): lv: EaseInOut cubic towards the target, by the frame's time 
  - 2351–2365 (15): LvThemeValue()
  - 2823–2836 (14): Frames locked to the refreshes (see WaitForVsyncSlot): wheth
  - 3662–3675 (14): The exact rate first (see GetExactRefreshRate).
  - 3702–3714 (13): Without a lower limit, frames are locked to the refreshes th
  - 5449–5458 (10): While the switcher animates, its frames come before Explorer
  - 2712–2720 (9): enum class
  - 2598–2604 (7): vsync: where a minimized window comes from and goes back to:
  - 535–539 (5): - vsyncLock: true
  - 2933–2936 (4): vsync: the minimized window switched to, restored under (or,
  - 2952–2955 (4): lv: the flip is EaseInOut (no spring): the offset m_scroll -
  - 667–669 (3): D2D1_SHADOW_OPTIMIZATION_QUALITY: a true Gaussian at full re
  - 3928–3930 (3): RestoreMinimizeAnimation();
  - 8120–8122 (3): Locked to the refreshes, the next call waits for the next on
  - 385–386 (2): $description: Speed of the animation when flipping between w
  - 861–862 (2): One frame per refresh, at a fixed point of it (see WaitForVs
  - 4238–4239 (2): vsync: buttons that appeared since the last session (see Fla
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
