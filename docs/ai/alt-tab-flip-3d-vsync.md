# Flip 3D Alt+Tab (lv) (`alt-tab-flip-3d-vsync`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (9776 linhas) · versão 1.8.0-vsync.14 · roda em `windhawk.exe`
- **O que faz:** Alt+Tab com janelas ao vivo em 3D, travado no vsync do monitor, sem flashes ao trocar de janela
- **Configurações** (237): `style`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `native`, `monitor`, `cursor`, `activeWindow`, `cursor`, `activeWindow`, `currentMonitorOnly`, `allMonitorsKey`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `leftOf1`, `keyA`, `keyB`, `keyC`, `keyD`, `keyE`, `keyF`, `keyG`, `keyH`, `keyI`, `keyJ`, `keyK`, `keyL`, `keyM`, `keyN`, `keyO`, `keyP`, `keyQ`, `keyR`, `keyS`, `keyT`, `keyU`, `keyV`, `keyW`, `keyX`, `keyY`, `keyZ`, `digit0`, `digit1`, `digit2`, `digit3`, `digit4`, `digit5`, `digit6`, `digit7`, `digit8`, `digit9`, `f1`, `f2`, `f3`, `f4`, `f5`, `f6`, `f7`, `f8`, `f9`, `f10`, `f11`, `f12`, `backspace`, `insert`, `delete`, `home`, `end`, `pageUp`, `pageDown`, `none`, `shortcut`, `altTab`, `winTab`, `both`, `altTab`, `winTab`, `both`, `winTabStyle`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `same`, `flip3d`, `cascade`, `coverflow`, `itab`, `itabTitle`, `itabBackground`, `itabBackgroundTitle`, `carousel`, `grid`, `helix`, `fan`, `panorama`, `tunnel`, `rolodex`, `cube`, `sphere`, `shuffle`, `domino`, `windows11`, `thumbnails`, `icons`, `list`, `classic`, `radial`, `stickyShortcut`, `sameAppCtrlAltTab`, `extraShortcuts`, `animationDuration`, `flipSpeed`, `showDelay`, `showOnSecondTab`
- **Ganchos e escutas** (8):
  - 1848: `SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_module, 0);`
  - 1850: `Wh_Log(L"SetWindowsHookEx(WH_KEYBOARD_LL) failed: %u",`
  - 1914: `SetWindowsHookExW(WH_MOUSE_LL, MouseProc, g_module, 0);`
  - 2051: `SetWindowsHookExW(WH_GETMESSAGE, GetMessageProc, nullptr, threadId);`
  - 2053: `Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());`
  - 3720: `} else if (!RegisterHotKey(m_hwnd, shift,`
  - 3724: `Wh_Log(L"RegisterHotKey failed: %u", GetLastError());`
  - 9676: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (241 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp`): 581 LvToolAlone · 599 LvIsGameWindow · 656 LvHandlerFailed · 689 LvThreadStart · 705 LvThread · 740 LvCaptureClose · 752 LvCaptureStuck · 756 LvToolReborn · 1844 UpdateKeyboardHook · 1859 HookThreadProc · 2040 HookAltTabThread · 2616 LvThemeValue · 9608 EntryPoint_Hook · 9613 Wh_ModInit · 9688 Wh_ModAfterInit · 9749 Wh_ModSettingsChanged · 9763 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/alt-tab-flip-3d`): 1103 linhas novas ou trocadas, em 50 trechos. Os maiores:
  - 646–860 (215): LvHandlerFailed()
  - 3366–3537 (172): MarkMotionSkip()
  - 6321–6442 (122): Switcher::ResolveTaskbarPoints()
  - 8316–8436 (121): Switcher::WaitForVsyncSlot()
  - 1484–1553 (70): QpcFrequency()
  - 5164–5228 (65): std::erase_if()
  - 2785–2833 (49): IsAwayGame()
  - 5918–5965 (48): NowSeconds()
  - 575–617 (43): LvToolAlone()
  - 2–31 (30): @id              alt-tab-flip-3d-vsync
  - 5873–5899 (27): while they move (a double image when frames come slowly).
  - 3246–3269 (24): vsync: the minimized window switched to, restored under (or,
  - 6017–6038 (22): lv: the way the taskbar does it (SC_RESTORE), once. Restored
  - 8619–8639 (21): See LogFrameStats. Gaps count only between frames drawn one 
  - 8473–8489 (17): lv: EaseInOut cubic towards the target, by the frame's time 
  - 2614–2628 (15): LvThemeValue()
  - 6060–6074 (15): lv: the request is lost while another game lets go of the sc
  - 3135–3148 (14): Frames locked to the refreshes (see WaitForVsyncSlot): wheth
  - 3983–3996 (14): The exact rate first (see GetExactRefreshRate).
  - 8546–8559 (14): Locked to the refreshes, the next call waits for the next on
  - 4023–4035 (13): Without a lower limit, frames are locked to the refreshes th
  - 5832–5841 (10): While the switcher animates, its frames come before Explorer
  - 3024–3032 (9): enum class
  - 4626–4634 (9): lv: and also from the desktop, which isn't in the list.
  - 2910–2916 (7): vsync: where a minimized window comes from and goes back to:
- **Citado em:** `docs/TESTES-antigos.md`: 93 (alt-tab-flip-3d-vsync 1.8.0-vsync.5 (jan), 225 (Conexões (2026-12-12): Tema, Espiar com )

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
- **vsync.11 (21/12): voltar para um jogo em tela cheia (P-028).** Um jogo minimizado (`IsAwayGame`, peça `lv-jogo`) não é
  restaurado cedo atrás do overlay: o cartão pousa, o overlay some e só então `SwitchToThisWindow(hwnd, TRUE)`, o mesmo que a
  barra de tarefas faz. Com `ShowWindowAsync(SW_RESTORE)` o World of Tanks ficava na tela 1 vez em 5; assim, 5 em 5.
- **vsync.12 (21/12): de onde o Alt+Tab parte.**
  - Da área de trabalho (Win+D ou Win+M) ele começava na **segunda** janela; agora começa na que estava na frente antes.
  - Um jogo que saiu da frente vai para o fim da ordem Z (ele se minimiza) e o Win+D inverte a ordem de todas: por isso a
    ordem sai da memória das últimas janelas ativadas (`g_recentFronts`), alimentada pelo *shell hook*
    (`RegisterShellHookWindow`), não pelo `EVENT_SYSTEM_FOREGROUND`, que às vezes falta quando um jogo toma a tela.
  - Se o pedido de volta se perde (outro jogo ainda largando a tela), pede de novo até 3 vezes, a cada 400 ms, e só enquanto
    ele estiver minimizado e fora da frente: pedir no meio da volta tira a tela dele.
- **Medido (21/12):** World of Tanks: 12 voltas de 12 (barra, Alt+Tab, ida e volta rápidas, Win+D → Alt+Tab); 26 aberturas
  a 181 fps na mediana, 0,6% de quadros atrasados. Teste com o jogo de mentira: `python tools/test/foco.py --teste`.
- **vsync.13 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
- **vsync.14 (23/12): o Alt+Tab não morre mais com o serviço de captura do Windows (P-071).** O `Close()` das capturas das janelas saiu da linha principal
  (peça `lv-captura`): se o serviço não responde em 1 s, a troca termina como sempre e um processo novo toma o lugar deste. O descarregamento também não
  espera mais para sempre (5 s). Teste: `python tools/test/captura_presa.py`; ritmo igual (181 fps).
