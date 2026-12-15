# Desktop Marquee (lv) (`desktop-marquee-fade-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (844 linhas) · versão 1.0.0-lv.5 · roda em `explorer.exe`
- **O que faz:** Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
- **Configurações** (9): `speed`, `duration`, `initial_alpha`, `auto_calc_opacity`, `accelerate_if_covered`, `single_instance`, `use_custom_color`, `custom_fill_color`, `custom_border_color`
- **Ganchos e escutas** (3):
  - 707: `g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,`
  - 800: `WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,`
  - 802: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,`
- **Mapa** (31 funções): 72 AnimPayload · 120 AnimState · 131 FadeNowMs · 138 EaseInOutCubic · 146 FadeTickerProc · 172 StepFades · 223 LvThemeValue · 231 ReadAccentColor · 248 IsComctlCaller · 280 IsComctlCallStack · 293 IsSelectionColor · 297 GetSysColor_hook · 305 GetSysColorBrush_hook · 317 RefreshListViewColors · 328 UpdateAccentColor · 341 GetTargetFillColor · 349 GetTargetBorderColor · 361 CalculateSmartAlpha · 377 ParseHexColor · 386 ParseHexColorOrDefault · 393 LoadSettings · 425 PaintMarqueeDIB · 493 OverlayWndProc · 502 GetRealDesktopListView · 529 ManagerWndProc · 670 MouseHookProc · 706 HookThreadProc · 722 WorkerThreadProc · 781 Wh_ModInit · 812 Wh_ModAfterInit · 818 Wh_ModBeforeUninit · 823 Wh_ModSettingsChanged · 827 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/desktop-marquee-fade`): 317 linhas novas ou trocadas, em 10 trechos. Os maiores:
  - 90–354 (265): struct AnimState
  - 799–834 (36): Wh_ModAfterInit()
  - 2–34 (33): @id              desktop-marquee-fade-lv
  - 734–752 (19): WaitForSingleObject()
  - 51–68 (18): ==/WindhawkModSettings
  - 588–603 (16): if (msg == WM_FADE_TICK) {
  - 654–667 (14): 
  - 706–717 (12): HookThreadProc()
  - 533–534 (2): lv: a changed accent is taken before this drag draws anythin
  - 635–636 (2): st.startQpc   = (LONGLONG)(FadeNowMs() * 1000.0);
- **Citado em:** `docs/TESTES.md`: 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 223 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Como pinta de roxo:** o retângulo vivo é do `SysListView32` da área de trabalho (comctl32). O fork engancha `GetSysColor` e `GetSysColorBrush` e devolve a cor de destaque (`DwmGetColorizationColor`, #680081 aqui; Tema (lv) pode trocar) para `COLOR_HIGHLIGHT`/`COLOR_HOTLIGHT`. Faz isso só quando quem chama é o comctl32: olha até 5 quadros da pilha (`RtlCaptureStackBackTrace`), porque o Translucent Windows também engancha `GetSysColor` por cima. Depois manda `WM_SYSCOLORCHANGE` para a lista reler as cores.
- **Armadilha:** qualquer mod novo que embrulhe `GetSysColor` no Explorer pode quebrar isso de novo (lv.2: piscava azul e depois roxo).
- **lv.4 (2026-12-14):** o fade segue o relógio do compositor (`FadeTickerProc` com `DCompositionWaitForCompositorClock`, uma linha de execução própria, porque a linha das janelas também tem o gancho de mouse de baixo nível e não pode esperar). A opacidade vem do tempo, com EaseInOut cúbico. "Acelerar se coberto" termina em ~5 quadros.
- **lv.5 (2026-12-15):** o gancho de mouse de baixo nível (`WH_MOUSE_LL`) tem uma linha só dele (`HookThreadProc`), que só anota o ponto e posta para a janela gerente. Antes, a mesma linha também tinha as janelas do fade e o pré-teste do clique (`LVM_HITTEST` com até 50 ms e `WM_SYSCOLORCHANGE` com até 200 ms), e enquanto a linha de um gancho desses não responde o Windows segura **todo** evento de mouse do sistema. Ao descarregar, a linha do gancho para primeiro (ela posta na gerente); o `WM_QUIT` é postado de novo até pegar, porque a linha pode ainda não ter fila logo depois de criada. Medido: cursor 0,1–0,3 ms; o fade aparece 2 ms depois de soltar o arraste.
- **Armadilha:** não pôr nada que espere (SendMessage, WindowFromPoint, criar janela) na linha do gancho.
