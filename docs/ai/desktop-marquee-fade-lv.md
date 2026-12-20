# Desktop Marquee (lv) (`desktop-marquee-fade-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (860 linhas) · versão 1.0.0-lv.8 · roda em `explorer.exe`
- **O que faz:** Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
- **Configurações** (10): `speed`, `duration`, `delay`, `initial_alpha`, `auto_calc_opacity`, `accelerate_if_covered`, `single_instance`, `use_custom_color`, `custom_fill_color`, `custom_border_color`
- **Ganchos e escutas** (3):
  - 723: `g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,`
  - 816: `WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,`
  - 818: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,`
- **Mapa** (31 funções): 77 AnimPayload · 126 AnimState · 137 FadeNowMs · 144 EaseInOutCubic · 152 FadeTickerProc · 178 StepFades · 237 LvThemeValue · 245 ReadAccentColor · 262 IsComctlCaller · 294 IsComctlCallStack · 307 IsSelectionColor · 311 GetSysColor_hook · 319 GetSysColorBrush_hook · 331 RefreshListViewColors · 342 UpdateAccentColor · 355 GetTargetFillColor · 363 GetTargetBorderColor · 375 CalculateSmartAlpha · 391 ParseHexColor · 400 ParseHexColorOrDefault · 407 LoadSettings · 440 PaintMarqueeDIB · 508 OverlayWndProc · 517 GetRealDesktopListView · 544 ManagerWndProc · 686 MouseHookProc · 722 HookThreadProc · 738 WorkerThreadProc · 797 Wh_ModInit · 828 Wh_ModAfterInit · 834 Wh_ModBeforeUninit · 839 Wh_ModSettingsChanged · 843 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/desktop-marquee-fade`): 332 linhas novas ou trocadas, em 10 trechos. Os maiores:
  - 56–368 (313): struct AnimPayload
  - 2–41 (40): @id              desktop-marquee-fade-lv
  - 815–850 (36): Wh_ModAfterInit()
  - 750–768 (19): WaitForSingleObject()
  - 603–618 (16): if (msg == WM_FADE_TICK) {
  - 670–683 (14): 
  - 722–733 (12): HookThreadProc()
  - 650–652 (3): lv.6: the fade starts after the delay (until then the time i
  - 548–549 (2): lv: a changed accent is taken before this drag draws anythin
  - 414–414 (1): g_settingDelay.store(std::max(0, std::min(2000, Wh_GetIntSet
- **Citado em:** `docs/TESTES.md`: 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 223 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Como pinta de roxo:** o retângulo vivo é do `SysListView32` da área de trabalho (comctl32). O fork engancha `GetSysColor` e `GetSysColorBrush` e devolve a cor de destaque (`DwmGetColorizationColor`, #680081 aqui; Tema (lv) pode trocar) para `COLOR_HIGHLIGHT`/`COLOR_HOTLIGHT`. Faz isso só quando quem chama é o comctl32: olha até 5 quadros da pilha (`RtlCaptureStackBackTrace`), porque o Translucent Windows também engancha `GetSysColor` por cima. Depois manda `WM_SYSCOLORCHANGE` para a lista reler as cores.
- **Armadilha:** qualquer mod novo que embrulhe `GetSysColor` no Explorer pode quebrar isso de novo (lv.2: piscava azul e depois roxo).
- **lv.4 (2026-12-14):** o fade segue o relógio do compositor (`FadeTickerProc` com `DCompositionWaitForCompositorClock`, uma linha de execução própria, porque a linha das janelas também tem o gancho de mouse de baixo nível e não pode esperar). A opacidade vem do tempo, com EaseInOut cúbico. "Acelerar se coberto" termina em ~5 quadros.
- **lv.5 (2026-12-15):** o gancho de mouse de baixo nível (`WH_MOUSE_LL`) tem uma linha só dele (`HookThreadProc`), que só anota o ponto e posta para a janela gerente. Antes, a mesma linha também tinha as janelas do fade e o pré-teste do clique (`LVM_HITTEST` com até 50 ms e `WM_SYSCOLORCHANGE` com até 200 ms), e enquanto a linha de um gancho desses não responde o Windows segura **todo** evento de mouse do sistema. Ao descarregar, a linha do gancho para primeiro (ela posta na gerente); o `WM_QUIT` é postado de novo até pegar, porque a linha pode ainda não ter fila logo depois de criada. Medido: cursor 0,1–0,3 ms; o fade aparece 2 ms depois de soltar o arraste.
- **Armadilha:** não pôr nada que espere (SendMessage, WindowFromPoint, criar janela) na linha do gancho.
- **lv.6 (19/12):** configuração `delay` (padrão 300 ms, pedido do dono): depois de soltar o mouse o retângulo
  fica parado esse tempo e só então começa o fade. Feito adiantando o início (`startQpc` = agora + atraso; o
  tempo negativo dá opacidade cheia). Se outra janela vier para frente durante o atraso, ele é cancelado e o
  fade acelerado começa na hora.
- **lv.7 (19/12).** Pedido do dono: fica parado **150 ms** e depois esmaece de verdade (não some de vez, não
  esmaece desde o 0 ms). Dois defeitos: durante o atraso `t` era negativo e `1 - EaseInOutCubic(t)` passava
  muito de 1, o BYTE da opacidade estourava (opacidade aleatória desde o começo); e duração 64 com velocidade
  150 dava um fade de 42 ms. Agora `t` preso em 0 no atraso; registro: delay 150, duration 300 (÷ velocidade
  150 % = fade de 200 ms, EaseInOut).
- **lv.8 (19/12).** A lv.7 entendeu o pedido errado (150 ms parado + 200 ms de fade). O certo: **300 ms parado
  (o atraso que o dono escolheu), depois fade de 150 ms**. Registro: speed 100, duration 150, delay 300.
  Medido pelo log de opacidade por quadro (gatilho de teste temporário, `accelerate_if_covered` desligado
  durante a medição): 255 de -295 a +5 ms, depois 244 → 187 → 70 → 12 → 0 em ~145 ms (EaseInOut).
  Armadilha do teste: com outra janela na frente (o terminal), a aceleração pula o atraso e acaba em 28 ms;
  e o retângulo não é topmost, então fica atrás das janelas (a gravação da tela não o vê).

