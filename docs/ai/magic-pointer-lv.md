# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (16772 linhas) · versão 1.0.6-lv.6 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (95): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 15476: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 15546: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 15843: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 15898: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 16037: `g_foregroundHook = SetWinEventHook(`
  - 16067: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 16594: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (637 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 16522 EntryPoint_Hook · 16527 Wh_ModInit · 16606 Wh_ModAfterInit · 16667 Wh_ModSettingsChanged · 16675 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 745 linhas novas ou trocadas, em 61 trechos. Os maiores:
  - 11943–12122 (180): class SelectionFlight
  - 9177–9236 (60): AssistantText()
  - 2–59 (58): @id              magic-pointer-lv
  - 14702–14758 (57): const bool flashing = flashHit_ == id;
  - 12312–12358 (47): Tick()
  - 12698–12743 (46): FinishFlash()
  - 8446–8483 (38): StripScheme()
  - 14149–14185 (37): lv: no "add an API key" hint: the questions are asked in the
  - 15869–15901 (33): CloseCardOnClickOutside()
  - 3918–3948 (31): DrawAssistantMark()
  - 9322–9351 (30): BrowserKeysAllowed()
  - 12819–12847 (29): ResetChips()
  - 14627–14655 (29): CascadeAlpha()
  - 8596–8621 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 13236–13256 (21): lv: with no question box, the keys pick an option: arrows or
  - 14300–14318 (19): DrawAssistantButton()
  - 15209–15226 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 15651–15668 (18): lv: the selection flies into its thumbnail.
  - 12274–12290 (17): FlyInto()
  - 12236–12250 (15): flashHit_ = -1;
  - 15380–15393 (14): ArrangeLayers()
  - 13009–13021 (13): lv: no status line: the option flashes, then it runs and the
  - 12526–12537 (12): enum Hit
  - 9261–9268 (8): lv: an app shows its new chat page in a window that may alre
  - 16303–16310 (8): {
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
