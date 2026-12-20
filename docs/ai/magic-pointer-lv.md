# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (16959 linhas) · versão 1.0.6-lv.8 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (95): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 15650: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 15720: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 16017: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 16072: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 16211: `g_foregroundHook = SetWinEventHook(`
  - 16241: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 16781: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (648 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 15483 LvWaitVblank · 15484 LvFrameMs · 16709 EntryPoint_Hook · 16714 Wh_ModInit · 16793 Wh_ModAfterInit · 16854 Wh_ModSettingsChanged · 16862 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 941 linhas novas ou trocadas, em 72 trechos. Os maiores:
  - 12081–12260 (180): class SelectionFlight
  - 372–460 (89): struct LvFrameMeter
  - 9315–9374 (60): AssistantText()
  - 2–59 (58): @id              magic-pointer-lv
  - 14840–14896 (57): const bool flashing = flashHit_ == id;
  - 291–338 (48): struct LvFrameClock
  - 12450–12496 (47): Tick()
  - 12836–12881 (46): FinishFlash()
  - 8584–8621 (38): StripScheme()
  - 14287–14323 (37): lv: no "add an API key" hint: the questions are asked in the
  - 15452–15484 (33): struct LvVsync
  - 16043–16075 (33): CloseCardOnClickOutside()
  - 4056–4086 (31): DrawAssistantMark()
  - 9460–9489 (30): BrowserKeysAllowed()
  - 12957–12985 (29): ResetChips()
  - 14765–14793 (29): CascadeAlpha()
  - 8734–8759 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 13374–13394 (21): lv: with no question box, the keys pick an option: arrows or
  - 14438–14456 (19): DrawAssistantButton()
  - 15347–15364 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 15825–15842 (18): lv: the selection flies into its thumbnail.
  - 12412–12428 (17): FlyInto()
  - 12374–12388 (15): flashHit_ = -1;
  - 15554–15567 (14): ArrangeLayers()
  - 13147–13159 (13): lv: no status line: the option flashes, then it runs and the
- **Citado em:** `docs/TESTES.md`: 114 (magic-pointer-lv 1.0.5-lv.2 (cartão limp), 125 (magic-pointer-lv 1.0.5-lv.3 (voo da sele), 136 (magic-pointer-lv 1.0.5-lv.4 (só pt-BR/in), 448 (Magic Pointer (lv) 1.0.6-lv.6 (2026-12-1)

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
