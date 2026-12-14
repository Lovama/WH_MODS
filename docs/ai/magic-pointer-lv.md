# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (16161 linhas) · versão 1.0.5-lv.5 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (95): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 14901: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 14944: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 15241: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 15296: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 15435: `g_foregroundHook = SetWinEventHook(`
  - 15465: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 15983: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (622 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 15911 EntryPoint_Hook · 15916 Wh_ModInit · 15995 Wh_ModAfterInit · 16056 Wh_ModSettingsChanged · 16064 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 737 linhas novas ou trocadas, em 59 trechos. Os maiores:
  - 11361–11540 (180): class SelectionFlight
  - 8604–8663 (60): AssistantText()
  - 2–58 (57): @id              magic-pointer-lv
  - 14128–14184 (57): const bool flashing = flashHit_ == id;
  - 11730–11776 (47): Tick()
  - 12113–12158 (46): FinishFlash()
  - 7873–7910 (38): StripScheme()
  - 13575–13611 (37): lv: no "add an API key" hint: the questions are asked in the
  - 15267–15299 (33): CloseCardOnClickOutside()
  - 8749–8778 (30): BrowserKeysAllowed()
  - 12233–12261 (29): ResetChips()
  - 14053–14081 (29): CascadeAlpha()
  - 3350–3375 (26): DrawAssistantMark()
  - 8023–8048 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 12663–12683 (21): lv: with no question box, the keys pick an option: arrows or
  - 13726–13744 (19): DrawAssistantButton()
  - 14635–14652 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 15049–15066 (18): lv: the selection flies into its thumbnail.
  - 11692–11708 (17): FlyInto()
  - 11654–11668 (15): flashHit_ = -1;
  - 14805–14818 (14): ArrangeLayers()
  - 12423–12435 (13): lv: no status line: the option flashes, then it runs and the
  - 11944–11955 (12): enum Hit
  - 8688–8695 (8): lv: an app shows its new chat page in a window that may alre
  - 15693–15700 (8): {
- **Citado em:** `docs/TESTES.md`: 114 (magic-pointer-lv 1.0.5-lv.2 (cartão limp), 125 (magic-pointer-lv 1.0.5-lv.3 (voo da sele), 136 (magic-pointer-lv 1.0.5-lv.4 (só pt-BR/in)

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
