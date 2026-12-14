# Run Dialog (lv) (`modern-run-dialog-ui-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp` (18549 linhas) · versão 7.0.1.0-lv.5 · roda em `explorer.exe`
- **O que faz:** Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios
- **Configurações** (43): `appearanceGroup`, `themePreset`, `colorMode`, `customBgColor`, `customCornerRadius`, `innerCornerRadius`, `customBackgroundPath`, `backgroundOpacityPercent`, `language`, `windowBordersGroup`, `customBorderColor`, `windowBorderMode`, `layoutGroup`, `dialogPosition`, `rememberPosition`, `dialogLayout`, `dialogWidthPreset`, `customDialogWidth`, `customBarHeight`, `customFontSize`, `uiScalePercent`, `actionButtonsGroup`, `hideBrowse`, `hideRun`, `hideClose`, `hideSettings`, `historyBehaviorGroup`, `maxHistoryItems`, `visibleHistoryRows`, `showTimestamp`, `clearInitialInput`, `clearStoredHistory`, `taskbarClickAction`, `closeOnClickOutside`, `runAsAdmin`, `adminIndicatorPlacement`, `ctrlEnterSwitchesPrivileges`, `customAliases`, `experimentalGroup`, `macOsUi`, `macOsTheme`, `macOsGlassTint`, `uiFontFamily`
- **Ganchos e escutas** (4):
  - 18277: `WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Orig);`
  - 18278: `WindhawkUtils::SetFunctionHook(SetForegroundWindow, SetForegroundWindow_Hook, &SetForegroundWindow_O`
  - 18279: `WindhawkUtils::SetFunctionHook(SwitchToThisWindow, SwitchToThisWindow_Hook, &SwitchToThisWindow_Orig`
  - 18447: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (403 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp`): 2904 LvGpuFor · 2909 LvGpuDetach · 2921 LvGpuShow · 2925 LvGpuAttach · 10948 RunWindowsFluentMenu · 11027 RunFluentPopupMenu · 15369 LvDrawIconCached · 16834 RunDlgSubclassProc · 18086 ShowWindow_Hook · 18110 SwitchToThisWindow_Hook · 18134 SetForegroundWindow_Hook · 18253 RunDialogModInit · 18284 RunDialogAfterInitEnumProc · 18294 RunDialogModAfterInit · 18298 RunDialogModSettingsChanged · 18305 RunDialogModBeforeUninit · 18311 RunDialogModUninit · 18347 Wh_ModBeforeUninit · 18370 EntryPoint_Hook · 18375 Wh_ModInit · 18459 Wh_ModAfterInit · 18524 Wh_ModSettingsChanged · 18537 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 78 (modern-run-dialog-ui-lv 7.0.1.0-lv.5 (op)

<!-- /auto -->

## Notas

- **Decisões do dono:** o mesmo visual do original instalado, com o motor na GPU. Janela hospedeira com DComp sobre o diálogo, que mantém uma máscara de clique invisível (ULW alfa 1). Abrir com EaseInOut e leve fade; fechar é o inverso, um pouco mais rápido. **Nunca mola.**
- **Cara do Explorer carvão:** `themePreset custom`, `customBgColor #151515` opaco, borda #222222, cantos 8. Sem translucidez e sem a luz que segue o mouse ("ofusca"). Hover instantâneo. A seleção só desliza com as setas. A roda rola suave (ease-out 0,18 s, sem mola).
- **Armadilha:** "continua translúcido" vinha da opacidade guardada (LocalStorage `InAppCfg_backgroundOpacityPercent_<SID>` e a configuração `backgroundOpacityPercent`). O código força alfa 1 com cor própria.
- **Não feito:** a altura da lista mudar suave.
