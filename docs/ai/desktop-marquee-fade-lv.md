# Desktop Marquee (lv) (`desktop-marquee-fade-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (857 linhas) · versão 1.0.0-lv.6 · roda em `explorer.exe`
- **O que faz:** Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
- **Configurações** (10): `speed`, `duration`, `delay`, `initial_alpha`, `auto_calc_opacity`, `accelerate_if_covered`, `single_instance`, `use_custom_color`, `custom_fill_color`, `custom_border_color`
- **Ganchos e escutas** (3):
  - 720: `g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,`
  - 813: `WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,`
  - 815: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,`
- **Mapa** (31 funções): 77 AnimPayload · 126 AnimState · 137 FadeNowMs · 144 EaseInOutCubic · 152 FadeTickerProc · 178 StepFades · 234 LvThemeValue · 242 ReadAccentColor · 259 IsComctlCaller · 291 IsComctlCallStack · 304 IsSelectionColor · 308 GetSysColor_hook · 316 GetSysColorBrush_hook · 328 RefreshListViewColors · 339 UpdateAccentColor · 352 GetTargetFillColor · 360 GetTargetBorderColor · 372 CalculateSmartAlpha · 388 ParseHexColor · 397 ParseHexColorOrDefault · 404 LoadSettings · 437 PaintMarqueeDIB · 505 OverlayWndProc · 514 GetRealDesktopListView · 541 ManagerWndProc · 683 MouseHookProc · 719 HookThreadProc · 735 WorkerThreadProc · 794 Wh_ModInit · 825 Wh_ModAfterInit · 831 Wh_ModBeforeUninit · 836 Wh_ModSettingsChanged · 840 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/desktop-marquee-fade`): 330 linhas novas ou trocadas, em 10 trechos. Os maiores:
  - 56–365 (310): struct AnimPayload
  - 2–41 (40): @id              desktop-marquee-fade-lv
  - 812–847 (36): Wh_ModAfterInit()
  - 747–765 (19): WaitForSingleObject()
  - 600–615 (16): if (msg == WM_FADE_TICK) {
  - 667–680 (14): 
  - 719–730 (12): HookThreadProc()
  - 647–649 (3): lv.6: the fade starts after the delay (until then the time i
  - 545–546 (2): lv: a changed accent is taken before this drag draws anythin
  - 411–411 (1): g_settingDelay.store(std::max(0, std::min(2000, Wh_GetIntSet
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
