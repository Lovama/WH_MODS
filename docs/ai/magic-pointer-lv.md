# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (17419 linhas) · versão 1.0.6-lv.12 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (96): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `appActions`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 16114: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 16191: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 16488: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 16543: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 16682: `g_foregroundHook = SetWinEventHook(`
  - 16712: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 17241: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (665 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 306 LvToolAlone · 11976 LvAppActions · 15947 LvWaitVblank · 15948 LvFrameMs · 17179 EntryPoint_Hook · 17184 Wh_ModInit · 17253 Wh_ModAfterInit · 17314 Wh_ModSettingsChanged · 17322 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 1418 linhas novas ou trocadas, em 81 trechos. Os maiores:
  - 6395–6721 (327): struct RippleGpuConstants
  - 12537–12716 (180): class SelectionFlight
  - 399–487 (89): struct LvFrameMeter
  - 11959–12038 (80): enum class
  - 2–75 (74): @id              magic-pointer-lv
  - 300–365 (66): LvToolAlone()
  - 9701–9760 (60): AssistantText()
  - 15304–15361 (58): const bool flashing = flashHit_ == id;
  - 6785–6838 (54): Tick()
  - 13292–13339 (48): FinishFlash()
  - 12906–12952 (47): Tick()
  - 8970–9007 (38): StripScheme()
  - 14751–14787 (37): lv: no "add an API key" hint: the questions are asked in the
  - 13415–13449 (35): ResetChips()
  - 4085–4117 (33): DrawAssistantMark()
  - 15916–15948 (33): struct LvVsync
  - 16514–16546 (33): CloseCardOnClickOutside()
  - 9846–9875 (30): BrowserKeysAllowed()
  - 15229–15257 (29): CascadeAlpha()
  - 9120–9145 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 13838–13858 (21): lv: with no question box, the keys pick an option: arrows or
  - 14902–14920 (19): DrawAssistantButton()
  - 16296–16314 (19): lv: the selection flies into its thumbnail.
  - 15811–15828 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 12868–12884 (17): FlyInto()
- **Citado em:** `docs/TESTES-antigos.md`: 117 (magic-pointer-lv 1.0.5-lv.2 (cartão limp), 128 (magic-pointer-lv 1.0.5-lv.3 (voo da sele), 139 (magic-pointer-lv 1.0.5-lv.4 (só pt-BR/in), 451 (Magic Pointer (lv) 1.0.6-lv.6 (2026-12-1)

<!-- /auto -->

## Notas

- **Por que existe:** fork do Magic Pointer (Rono). Tool mod no `windhawk.exe`. Desenha texto no rasterizador de CPU do original; a apresentação vai para DComp.
- **Decisões do dono:**
  - dois ícones no cartão (Claude e Gemini), lembrando o último (`lastAssistant`);
  - abre o app (`claude://claude.ai/new`, `Gemini.exe` em LOCALAPPDATA), senão a web;
  - **só preenche o rascunho, nunca Enter**;
  - **sem API**: tudo é digitado nos apps (`typeToAsk` desligado);
  - só en e pt-BR (o arquivo caiu de 20,6 mil para 16,3 mil linhas);
  - a opção escolhida fica só em negrito, sem brilho;
  - Copiar mostra um ✓ por 1,4 s.
- **Animações:** `SelectionFlight` (a seleção voa para a miniatura, 420 ms); chips em cascata (35 ms, 200 ms); fechar com fade e 6 px. Esc e clique fora fecham.
- **Claude por UIA:** a caixa é um Edit "Prompt" de classe "tiptap ProseMirror".
- **Segredo:** nunca ler o valor `apiKey` do dono.
- **Configurações do dono:** sensibilidade 1, `pointerSize` 25, dica desligada, brilho na cor de destaque.
- **lv.5 (2026-12-14):** o "pop" da estrela usava `EaseOutBack` (passava do tamanho); agora é EaseInOut cúbico.
- **1.0.6-lv.6 (2026-12-14):** misturado com o original 1.0.6 por `git merge-file` (base
  `upstream/magic-pointer.wh.cpp`, agora a 1.0.6). Três conflitos: cabeçalho e Readme ficaram os
  nossos (pt-BR) e o `WM_INPUT` faz as duas coisas, nesta ordem: `CloseCardOnClickOutside` (nosso)
  e `TrackMiddleClick` (oficial). O original passou a declarar `@license GPL-3.0-only`, e o fork
  também. Novo do original: emoji colorido (D2D/DWrite), texto no Lens, fim da rolagem do clique
  do meio. `Icon::Check` próprio para quando falta a fonte de ícones.
- **lv.7 (20/12): de 60 Hz para ~150 fps.** O medidor (`lv-quadros`, "animação") mostrou 62 fps. Duas causas:
  (1) o temporizador de espera do `windhawk.exe` (processo sem janela na frente) fica nos 15,6 ms mesmo com a
  flag de alta resolução; (2) os componentes devolviam `1000/60` como "próximo quadro". Agora: `LvVsync` (fase
  do vblank pelo `DwmGetCompositionTimingInfo`, relida a cada 500 ms), `LvWaitVblank()` (relógio do compositor;
  `DwmFlush` se voltou em < 3 ms) e, quando o próximo quadro é o seguinte, a linha espera o vblank em vez do
  temporizador (`g_lvVsyncFrame`). Os quatro `1000.0/60.0` dos componentes viraram `0.0` (`// lv: the next
  vblank`); o das `.ani` (jiffies) ficou. Medido: 151–153 fps, trabalho ~1,5 ms. As esperas estão certas (620,
  todas pelo `DwmFlush`): o que falta é o desenho na CPU (`UpdateLayeredWindow`, do original). 180 travado pede
  reescrever o desenho em DComp/GPU (no PLANO, não feito). Atalho para testar: Win+Shift+G.
- **lv.8 (20/12):** `LvWaitVblank()` usa a peça `lv-relogio` (`g_lvClock.Wait()`). Medido de novo: 155 fps (o limite segue sendo o desenho na CPU).
- **lv.9 (20/12): o Ripple na GPU.** Medido por partes (sonda temporária, tirada): o `UpdateLayeredWindow` custa só
  0,1–0,3 ms por quadro; o peso era o **Ripple** (a onda que distorce a tela ao ativar): 4,2 ms de CPU por quadro
  (pior 9 ms), no temporizador de 15,6 ms (~100 fps), na mesma linha das outras animações (elas caíam para 135 fps),
  e o `AdaptQuality` baixava para blocos de 2×2/3×3 px quando ficava lento. Agora `RippleGpu` (antes da `class
  Ripple`): a mesma fórmula num *pixel shader* (`kRippleShader`, compilado com o `D3DCompile` do
  `d3dcompiler_47.dll`) sobre a tela capturada (textura; as faixas da captura sobem conforme chegam), resolução
  cheia, numa janela `WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOREDIRECTIONBITMAP` com swap chain de composição (3
  buffers, latência 2). Roda numa **linha própria** (`RunLoop`, peça `lv-relogio`, medidor "ripple"): o `Present`
  neste processo espera ~3 ms (não é fila cheia: `DO_NOT_WAIT` nunca recusou) e travava a linha principal. A
  janela aparece depois do primeiro quadro (`ShowWindowAsync`). Sem a GPU (shader, dispositivo, perda do
  dispositivo), volta ao caminho de CPU do original; o temporizador próprio do Ripple saiu (o de CPU, se usado,
  anda no `TickAll`). Medido (Win+Shift+G + cursor girando): ripple 179 fps, 1 quadro perdido; o resto 177 fps,
  trabalho 1,8 ms, 21 de 477 atrasados (antes 135 fps, 113 de 388). O que falta para 180 cravado nas outras
  partes (pílula, moldura, cartão) é o desenho delas na CPU, do original.
  - **Armadilha:** o `windhawk.exe` é 32 bits: o `check.sh` compila as duas versões desde 21/12 (antes, só a de 64).
    Uma lambda como função de linha (`CreateThread`) passa no 64 e falha no 32 (precisa `WINAPI`): o install
    falha e a versão velha continua rodando. Conferir a linha "installed".
- **lv.10 (20/12): ações conforme o app** (opção `appActions`, ligada). O dono pediu "ações diferentes em cada
  app" e mandou seguir sem perguntar. Ao chamar o ponteiro (`ActivatePointer`) guarda o `.exe` da janela da frente
  (`g_lvSourceApp`, fora o próprio `windhawk.exe`); `LvAppActions` dá até duas opções por tipo de app (terminal,
  editor de código, navegador, Excel, conversa/e-mail, texto), que entram **antes** das opções de sempre no modo
  sem API (`ResetChips`). Cada uma é um `Chip` com `prompt`: com a caixa vazia, esse pedido é escrito no
  assistente usado por último (ícone dele), como sempre **sem Enter**; com texto digitado, vale o texto. Só en e
  pt-BR. Falta o dono testar (TESTES).
- **lv.11 (21/12):** o processo de ferramenta espera o velho sair ao reinstalar (P-016; era a mesma corrida do Flip 3D).
- **lv.12 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
