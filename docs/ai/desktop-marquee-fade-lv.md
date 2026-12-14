# Desktop Marquee (lv) (`desktop-marquee-fade-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (811 linhas) · versão 1.0.0-lv.4 · roda em `explorer.exe`
- **O que faz:** Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
- **Configurações** (9): `speed`, `duration`, `initial_alpha`, `auto_calc_opacity`, `accelerate_if_covered`, `single_instance`, `use_custom_color`, `custom_fill_color`, `custom_border_color`
- **Ganchos e escutas** (3):
  - 713: `g_hMouseHook  = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,`
  - 767: `WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,`
  - 769: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,`
- **Mapa** (30 funções): 72 AnimPayload · 112 AnimState · 123 FadeNowMs · 130 EaseInOutCubic · 138 FadeTickerProc · 164 StepFades · 215 LvThemeValue · 223 ReadAccentColor · 240 IsComctlCaller · 272 IsComctlCallStack · 285 IsSelectionColor · 289 GetSysColor_hook · 297 GetSysColorBrush_hook · 309 RefreshListViewColors · 320 UpdateAccentColor · 333 GetTargetFillColor · 341 GetTargetBorderColor · 353 CalculateSmartAlpha · 369 ParseHexColor · 378 ParseHexColorOrDefault · 385 LoadSettings · 417 PaintMarqueeDIB · 485 OverlayWndProc · 494 GetRealDesktopListView · 521 ManagerWndProc · 661 MouseHookProc · 701 WorkerThreadProc · 748 Wh_ModInit · 779 Wh_ModAfterInit · 785 Wh_ModBeforeUninit · 790 Wh_ModSettingsChanged · 794 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/desktop-marquee-fade`): 280 linhas novas ou trocadas, em 8 trechos. Os maiores:
  - 101–346 (246): struct AnimState
  - 766–801 (36): Wh_ModAfterInit()
  - 2–34 (33): @id              desktop-marquee-fade-lv
  - 51–68 (18): ==/WindhawkModSettings
  - 580–595 (16): if (msg == WM_FADE_TICK) {
  - 525–526 (2): lv: a changed accent is taken before this drag draws anythin
  - 627–628 (2): st.startQpc   = (LONGLONG)(FadeNowMs() * 1000.0);
  - 646–647 (2): g_fadeCount.store((int)g_animations.size());
- **Citado em:** `docs/TESTES.md`: 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 223 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Como pinta de roxo:** o retângulo vivo é do `SysListView32` da área de trabalho (comctl32). O fork engancha `GetSysColor` e `GetSysColorBrush` e devolve a cor de destaque (`DwmGetColorizationColor`, #680081 aqui; Tema (lv) pode trocar) para `COLOR_HIGHLIGHT`/`COLOR_HOTLIGHT`. Faz isso só quando quem chama é o comctl32: olha até 5 quadros da pilha (`RtlCaptureStackBackTrace`), porque o Translucent Windows também engancha `GetSysColor` por cima. Depois manda `WM_SYSCOLORCHANGE` para a lista reler as cores.
- **Armadilha:** qualquer mod novo que embrulhe `GetSysColor` no Explorer pode quebrar isso de novo (lv.2: piscava azul e depois roxo).
- **lv.4 (2026-12-14):** o fade segue o relógio do compositor (`FadeTickerProc` com `DCompositionWaitForCompositorClock`, uma linha de execução própria, porque a linha das janelas também tem o gancho de mouse de baixo nível e não pode esperar). A opacidade vem do tempo, com EaseInOut cúbico. "Acelerar se coberto" termina em ~5 quadros.
