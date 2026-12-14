# Desktop Marquee (lv) (`desktop-marquee-fade-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (743 linhas) · versão 1.0.0-lv.3 · roda em `explorer.exe`
- **O que faz:** Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
- **Configurações** (9): `speed`, `duration`, `initial_alpha`, `auto_calc_opacity`, `accelerate_if_covered`, `single_instance`, `use_custom_color`, `custom_fill_color`, `custom_border_color`
- **Ganchos e escutas** (3):
  - 655: `g_hMouseHook  = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,`
  - 709: `WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,`
  - 711: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,`
- **Mapa** (26 funções): 72 AnimPayload · 108 AnimState · 134 LvThemeValue · 142 ReadAccentColor · 159 IsComctlCaller · 191 IsComctlCallStack · 204 IsSelectionColor · 208 GetSysColor_hook · 216 GetSysColorBrush_hook · 228 RefreshListViewColors · 239 UpdateAccentColor · 252 GetTargetFillColor · 260 GetTargetBorderColor · 272 CalculateSmartAlpha · 288 ParseHexColor · 297 ParseHexColorOrDefault · 304 LoadSettings · 336 PaintMarqueeDIB · 404 OverlayWndProc · 444 GetRealDesktopListView · 471 ManagerWndProc · 603 MouseHookProc · 643 WorkerThreadProc · 690 Wh_ModInit · 718 Wh_ModAfterInit · 724 Wh_ModBeforeUninit · 729 Wh_ModSettingsChanged · 733 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/desktop-marquee-fade`): 176 linhas novas ou trocadas, em 5 trechos. Os maiores:
  - 115–265 (151): LvThemeValue()
  - 2–34 (33): @id              desktop-marquee-fade-lv
  - 708–726 (19): Wh_ModAfterInit()
  - 51–68 (18): ==/WindhawkModSettings
  - 475–476 (2): lv: a changed accent is taken before this drag draws anythin
- **Citado em:** `docs/TESTES.md`: 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 223 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Como pinta de roxo:** o retângulo vivo é do `SysListView32` da área de trabalho (comctl32). O fork engancha `GetSysColor` e `GetSysColorBrush` e devolve a cor de destaque (`DwmGetColorizationColor`, #680081 aqui; Tema (lv) pode trocar) para `COLOR_HIGHLIGHT`/`COLOR_HOTLIGHT`. Faz isso só quando quem chama é o comctl32: olha até 5 quadros da pilha (`RtlCaptureStackBackTrace`), porque o Translucent Windows também engancha `GetSysColor` por cima. Depois manda `WM_SYSCOLORCHANGE` para a lista reler as cores.
- **Armadilha:** qualquer mod novo que embrulhe `GetSysColor` no Explorer pode quebrar isso de novo (lv.2: piscava azul e depois roxo).
- **Pendente:** o fade ainda usa um `WM_TIMER` de 16 ms, não o vsync. Perguntar ao dono antes de mudar.
