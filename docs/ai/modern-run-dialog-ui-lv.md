# Run Dialog (lv) (`modern-run-dialog-ui-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp` (18727 linhas) · versão 7.0.1.0-lv.7 · roda em `explorer.exe`
- **O que faz:** Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios
- **Configurações** (43): `appearanceGroup`, `themePreset`, `colorMode`, `customBgColor`, `customCornerRadius`, `innerCornerRadius`, `customBackgroundPath`, `backgroundOpacityPercent`, `language`, `windowBordersGroup`, `customBorderColor`, `windowBorderMode`, `layoutGroup`, `dialogPosition`, `rememberPosition`, `dialogLayout`, `dialogWidthPreset`, `customDialogWidth`, `customBarHeight`, `customFontSize`, `uiScalePercent`, `actionButtonsGroup`, `hideBrowse`, `hideRun`, `hideClose`, `hideSettings`, `historyBehaviorGroup`, `maxHistoryItems`, `visibleHistoryRows`, `showTimestamp`, `clearInitialInput`, `clearStoredHistory`, `taskbarClickAction`, `closeOnClickOutside`, `runAsAdmin`, `adminIndicatorPlacement`, `ctrlEnterSwitchesPrivileges`, `customAliases`, `experimentalGroup`, `macOsUi`, `macOsTheme`, `macOsGlassTint`, `uiFontFamily`
- **Ganchos e escutas** (4):
  - 18449: `WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Orig);`
  - 18450: `WindhawkUtils::SetFunctionHook(SetForegroundWindow, SetForegroundWindow_Hook, &SetForegroundWindow_O`
  - 18451: `WindhawkUtils::SetFunctionHook(SwitchToThisWindow, SwitchToThisWindow_Hook, &SwitchToThisWindow_Orig`
  - 18625: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (409 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp`): 3076 LvGpuFor · 3081 LvGpuDetach · 3093 LvGpuShow · 3097 LvGpuAttach · 11120 RunWindowsFluentMenu · 11199 RunFluentPopupMenu · 15541 LvDrawIconCached · 17006 RunDlgSubclassProc · 18258 ShowWindow_Hook · 18282 SwitchToThisWindow_Hook · 18306 SetForegroundWindow_Hook · 18425 RunDialogModInit · 18456 RunDialogAfterInitEnumProc · 18466 RunDialogModAfterInit · 18470 RunDialogModSettingsChanged · 18477 RunDialogModBeforeUninit · 18483 RunDialogModUninit · 18519 Wh_ModBeforeUninit · 18542 EntryPoint_Hook · 18547 Wh_ModInit · 18637 Wh_ModAfterInit · 18702 Wh_ModSettingsChanged · 18715 Wh_ModUninit
- **Citado em:** `docs/TESTES-antigos.md`: 81 (modern-run-dialog-ui-lv 7.0.1.0-lv.5 (op)

<!-- /auto -->

## Notas

- **Decisões do dono:** o mesmo visual do original instalado, com o motor na GPU. Janela hospedeira com DComp sobre o diálogo, que mantém uma máscara de clique invisível (ULW alfa 1). Abrir com EaseInOut e leve fade; fechar é o inverso, um pouco mais rápido. **Nunca mola.**
- **Cara do Explorer carvão:** `themePreset custom`, `customBgColor #151515` opaco, borda #222222, cantos 8. Sem translucidez e sem a luz que segue o mouse ("ofusca"). Hover instantâneo. A seleção só desliza com as setas. A roda rola suave (ease-out 0,18 s, sem mola).
- **Armadilha:** "continua translúcido" vinha da opacidade guardada (LocalStorage `InAppCfg_backgroundOpacityPercent_<SID>` e a configuração `backgroundOpacityPercent`). O código força alfa 1 com cor própria.
- **Não feito:** a altura da lista mudar suave.
- **lv.6 (20/12): medidor de quadros** no laço do vidro (`meter.Begin` depois da espera, `End` depois do commit,
  `Report("vidro")` quando a animação termina). Medido: 117 quadros, 169 fps, trabalho 0,28 ms. Abrir e fechar animam por animações declarativas do DComp, sem laço próprio.
- **lv.7 (21/12):**
  - O vidro tem a própria captura (não é a peça `lv-vidro`). Ganhou o mesmo: `MinUpdateInterval(1 ms)` (parava em 60 fps) e
    `DirtyRegionMode(ReportOnly)`; `Engine::SameBackdrop` compara o fundo e não redesenha um quadro igual. Medido com a
    janela sendo arrastada: 1130 quadros, 179 fps, 2 atrasados.
  - O processo de ferramenta espera o velho sair ao reinstalar (P-016).
