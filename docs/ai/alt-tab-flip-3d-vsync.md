# Flip 3D Alt+Tab (lv) (`alt-tab-flip-3d-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (9476 linhas) · versão 1.8.0-vsync.10 · roda em `windhawk.exe`
- **O que faz:** Alt+Tab com janelas ao vivo em 3D, travado no vsync do monitor, sem flashes ao trocar de janela
- **Configurações** (237): `style`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `monitor`, `cursor`, `activeWindow`, `cursor`, `activeWindow`, `currentMonitorOnly`, `allMonitorsKey`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `shortcut`, `altTab`, `winTab`, `both`, `altTab`, `winTab`, `both`, `winTabStyle`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `stickyShortcut`, `sameAppCtrlAltTab`, `extraShortcuts`, `animationDuration`, `flipSpeed`, `showDelay`, `showOnSecondTab`
- **Ganchos e escutas** (8):
  - 1687: `SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_module, 0);`
  - 1689: `Wh_Log(L"SetWindowsHookEx(WH_KEYBOARD_LL) failed: %u",`
  - 1753: `SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_module, 0);`
  - 1890: `SetWindowsHookExW(WH_GETMESSAGE, GetMessageProc, nullptr, threadId);`
  - 1892: `Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());`
  - 3501: `} else if (!RegisterHotKey(m_hwnd, shift,`
  - 3505: `Wh_Log(L"RegisterHotKey failed: %u", GetLastError());`
  - 9376: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (230 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp`): 1683 UpdateKeyboardHook · 1698 HookThreadProc · 1879 HookAltTabThread · 2455 LvThemeValue · 9292 EntryPoint_Hook · 9297 Wh_ModInit · 9388 Wh_ModAfterInit · 9449 Wh_ModSettingsChanged · 9463 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/alt-tab-flip-3d`): 779 linhas novas ou trocadas, em 39 trechos. Os maiores:
  - 3153–3324 (172): MarkMotionSkip()
  - 6008–6129 (122): Switcher::ResolveTaskbarPoints()
  - 8003–8123 (121): Switcher::WaitForVsyncSlot()
  - 603–700 (98): struct LvFrameMeter
  - 1323–1392 (70): QpcFrequency()
  - 2–31 (30): @id              alt-tab-flip-3d-vsync
  - 5648–5677 (30): NowSeconds()
  - 5603–5624 (22): while they move (a double image when frames come slowly).
  - 8306–8326 (21): See LogFrameStats. Gaps count only between frames drawn one 
  - 8160–8176 (17): lv: EaseInOut cubic towards the target, by the frame's time 
  - 2453–2467 (15): LvThemeValue()
  - 2925–2938 (14): Frames locked to the refreshes (see WaitForVsyncSlot): wheth
  - 3764–3777 (14): The exact rate first (see GetExactRefreshRate).
  - 8233–8246 (14): Locked to the refreshes, the next call waits for the next on
  - 3804–3816 (13): Without a lower limit, frames are locked to the refreshes th
  - 4934–4944 (11): std::erase_if()
  - 5562–5571 (10): While the switcher animates, its frames come before Explorer
  - 2814–2822 (9): enum class
  - 9354–9361 (8): lv: on a reload this process can be born before the old one 
  - 2700–2706 (7): vsync: where a minimized window comes from and goes back to:
  - 306–310 (5): - sameAppCtrlAltTab: true
  - 540–544 (5): - vsyncLock: true
  - 3035–3038 (4): vsync: the minimized window switched to, restored under (or,
  - 3054–3057 (4): lv: the flip is EaseInOut (no spring): the offset m_scroll -
  - 762–764 (3): D2D1_SHADOW_OPTIMIZATION_QUALITY: a true Gaussian at full re
- **Citado em:** `docs/TESTES.md`: 90 (alt-tab-flip-3d-vsync 1.8.0-vsync.5 (jan), 222 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Por que existe:** a animação do original dava enjoo ao dono. O original já desenha na GPU (D3D11 + D2D + WGC + DComp); o problema era um timer solto, fora do vsync. O fork prende cada quadro ao vsync (`qpcVBlank` do DWM + fase `kVsyncPhase` 0,2) e usa a taxa exata do `QueryDisplayConfig`.
- **Onde roda:** processo de ferramenta do `windhawk.exe` (32 bits!). A janela é `WS_EX_NOACTIVATE`, então o driver da NVIDIA a trata como fundo (30 fps). A solução foi uma exceção para o `windhawk.exe` no painel da NVIDIA, não código.
- **Log:** linhas "Session:" com os fps de cada abertura. Se o dono falar de engasgo, peça essas linhas primeiro.
- **Janelas minimizadas (vsync.3–5):** são restauradas cedo, atrás do overlay (`SPI_SETANIMATION` só na sessão, devolvido no fim). O cartão voa do botão da barra: UIA `Taskbar.TaskListButtonAutomationPeer` (~17 ms, em linha de execução própria; o resultado só entra com os cartões parados). O casamento é pelo AUMID, depois pelo exe. A barra do dono fica oculta: o ponto é preso dentro do monitor.
- **vsync.7 (19/12): sem mola.** A troca entre janelas (Tab, roda, setas) era uma mola criticamente amortecida;
  agora é EaseInOut cúbico pelo tempo do quadro, 260 ms a 100 % (÷ 1,6 no estilo radial). O deslocamento
  `m_scroll - m_target` vai do valor de quando o alvo mudou até 0; mexidas que movem os dois juntos (volta da
  roda, janela fechada) não reiniciam. Um Tab no meio de uma troca começa outra do ponto em que está.
  Não medido na tela (precisa abrir o Alt+Tab de verdade): em TESTES.
- **vsync.8 (20/12): medidor de quadros** (linha "Flip 3D" no `lv-quadros.log`). Atenção ao ler: o Flip 3D não
  redesenha parado, então o "ritmo" fica em ~80 fps; o que vale é o log "Session" (20/12: 152 quadros, 27 vsyncs
  perdidos em 1,8 s, pior intervalo 11 ms, Present 1,9 ms).
- **vsync.9 (20/12): Ctrl+Alt+Tab = janelas do mesmo app** (opção `sameAppCtrlAltTab`, ligada; o dono escolheu
  Ctrl+Alt+Tab no lugar de Alt+`). Liga o atalho Ctrl+Alt+Tab mesmo sem o `stickyShortcut`; `FindWindows` deixa só
  as janelas com o mesmo `.exe` (caminho, sem caixa) da janela que estava na frente (`m_previousForeground`, raiz
  dona); `HoldKeyFor` devolve `HoldKey::Alt`, então soltar o Alt troca (não fica aberto). Desligada, volta o
  comportamento antigo. Para abrir com teclas simuladas: `tools/test/flip3d.py`.
- **Armadilha (20/12, PROBLEMAS P-016):** depois de instalar a vsync.9, o processo de ferramenta
  (`windhawk.exe -tool-mod "local@alt-tab-flip-3d-vsync"`) não estava rodando e o Alt+Tab caiu no do Windows. O
  `verify.sh` dizia OK porque achava a DLL no `explorer.exe`. Reinstalar trouxe de volta (overlay "Flip 3D (ready)").
  O `verify.sh` agora confere o processo de ferramenta de todo mod com `@include windhawk.exe`.
- **vsync.10 (21/12):**
  - **Causa do P-016 achada e corrigida:** ao reinstalar, o processo novo nascia antes de o velho fechar, via a trava
    ocupada e desistia; o velho fechava e não sobrava nenhum. Agora espera o velho por até 10 s. Provado: sumiu ao instalar
    sem a espera; com ela, 4 instalações seguidas e o processo voltou nas 4.
  - Medidor: o quadro acaba antes do `Present` (que espera o vsync) e o ritmo zera em repouso; o número agora é o ritmo de
    verdade, não a média com as pausas.
- **Medido (21/12, vsync.9, `tools/test/flip3d.py`):** 171, 178, 180, 173 e 180 fps em cinco aberturas. Teclas simuladas
  **abrem** o Flip 3D por essa ferramenta (ela também sempre fecha com Esc: enquanto o Flip 3D está aberto, o gancho dele
  engole todas as teclas).
