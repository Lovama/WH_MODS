# Magic Pointer (lv) (`magic-pointer-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/magic-pointer/magic-pointer-lv.wh.cpp` (17316 linhas) · versão 1.0.6-lv.9 · roda em `windhawk.exe`
- **O que faz:** Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
- **Configurações** (95): `shake`, `sensitivity`, `hotkey`, `typeToAsk`, `excludedApps`, `fullscreen`, `glowColor`, `glass`, `ripple`, `theme`, `auto`, `light`, `dark`, `auto`, `light`, `dark`, `language`, `auto`, `en`, `pointerSize`, `customCursor`, `dim`, `hint`, `timeout`, `highlight`, `ocr`, `browser`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `default`, `chrome`, `edge`, `firefox`, `brave`, `zen`, `opera`, `vivaldi`, `librewolf`, `waterfox`, `floorp`, `custom`, `browserPath`, `screenshotFolder`, `apiKey`, `model`, `fast`, `balanced`, `smart`, `fast`, `balanced`, `smart`, `suggestions`, `translateTo`, `auto`, `Arabic`, `Bengali`, `Croatian`, `Czech`, `Danish`, `Dutch`, `English`, `Finnish`, `French`, `German`, `Greek`, `Hebrew`, `Hindi`, `Hungarian`, `Indonesian`, `Italian`, `Japanese`, `Korean`, `Norwegian`, `Persian`, `Polish`, `Portuguese`, `Romanian`, `Russian`, `Spanish`, `Swedish`, `Tamil`, `Thai`, `Turkish`, `Ukrainian`, `Vietnamese`
- **Ganchos e escutas** (7):
  - 16007: `if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {`
  - 16077: `RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);`
  - 16374: `if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {`
  - 16429: `want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE`
  - 16568: `g_foregroundHook = SetWinEventHook(`
  - 16598: `g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,`
  - 17138: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (663 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/magic-pointer/magic-pointer-lv.wh.cpp`): 15840 LvWaitVblank · 15841 LvFrameMs · 17066 EntryPoint_Hook · 17071 Wh_ModInit · 17150 Wh_ModAfterInit · 17211 Wh_ModSettingsChanged · 17219 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/magic-pointer`): 1303 linhas novas ou trocadas, em 77 trechos. Os maiores:
  - 6366–6692 (327): struct RippleGpuConstants
  - 12438–12617 (180): class SelectionFlight
  - 372–460 (89): struct LvFrameMeter
  - 9672–9731 (60): AssistantText()
  - 2–59 (58): @id              magic-pointer-lv
  - 15197–15253 (57): const bool flashing = flashHit_ == id;
  - 6756–6809 (54): Tick()
  - 291–338 (48): struct LvFrameClock
  - 12807–12853 (47): Tick()
  - 13193–13238 (46): FinishFlash()
  - 8941–8978 (38): StripScheme()
  - 14644–14680 (37): lv: no "add an API key" hint: the questions are asked in the
  - 15809–15841 (33): struct LvVsync
  - 16400–16432 (33): CloseCardOnClickOutside()
  - 4056–4086 (31): DrawAssistantMark()
  - 9817–9846 (30): BrowserKeysAllowed()
  - 13314–13342 (29): ResetChips()
  - 15122–15150 (29): CascadeAlpha()
  - 9091–9116 (26): if (IsDraftPageUrl(target, CachedElementString(edit.Get(), U
  - 13731–13751 (21): lv: with no question box, the keys pick an option: arrows or
  - 14795–14813 (19): DrawAssistantButton()
  - 15704–15721 (18): lv: the option picked flashes, bold and glowing, then the ca
  - 16182–16199 (18): lv: the selection flies into its thumbnail.
  - 12769–12785 (17): FlyInto()
  - 12731–12745 (15): flashHit_ = -1;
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
  - **Armadilha:** o `check.sh` compila só 64 bits; o `windhawk.exe` é 32 bits e só o `install.sh` compila a x86.
    Uma lambda como função de linha (`CreateThread`) passa no 64 e falha no 32 (precisa `WINAPI`): o install
    falha e a versão velha continua rodando. Conferir a linha "installed".
