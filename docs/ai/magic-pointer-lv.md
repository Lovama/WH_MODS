# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (16163 linhas) · versão 1.0.5-lv.4 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (95): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 14903: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 14946: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 15243: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 15298: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 15437: `g_foregroundHook = SetWinEventHook(`
  - 15467: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 15985: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (622 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 15913 EntryPoint_Hook · 15918 Wh_ModInit · 15997 Wh_ModAfterInit · 16058 Wh_ModSettingsChanged · 16066 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 733 linhas novas ou trocadas, em 57 trechos. Os maiores:
  - 11363–11542 (180): class SelectionFlight
  - 8606–8665 (60): AssistantText()
  - 2–58 (57): @id              magic-pointer-lv
  - 14130–14186 (57): const bool flashing = flashHit_ == id;
  - 11732–11778 (47): Tick()
  - 12115–12160 (46): FinishFlash()
  - 7875–7912 (38): StripScheme()
  - 13577–13613 (37): lv: no "add an API key" hint: the questions are asked in the
  - 15269–15301 (33): CloseCardOnClickOutside()
  - 8751–8780 (30): BrowserKeysAllowed()
  - 12235–12263 (29): ResetChips()
  - 14055–14083 (29): CascadeAlpha()
  - 3352–3377 (26): DrawAssistantMark()
  - 8025–8050 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 12665–12685 (21): lv: with no question box, the keys pick an option: arrows or
  - 13728–13746 (19): DrawAssistantButton()
  - 14637–14654 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 15051–15068 (18): lv: the selection flies into its thumbnail.
  - 11694–11710 (17): FlyInto()
  - 11656–11670 (15): flashHit_ = -1;
  - 14807–14820 (14): ArrangeLayers()
  - 12425–12437 (13): lv: no status line: the option flashes, then it runs and the
  - 11946–11957 (12): enum Hit
  - 8690–8697 (8): lv: an app shows its new chat page in a window that may alre
  - 15695–15702 (8): {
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
