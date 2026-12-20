# Run Dialog (lv) (`modern-run-dialog-ui-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp` (18644 linhas) · versão 7.0.1.0-lv.6 · roda em `explorer.exe`
- **O que faz:** Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios
- **Configurações** (43): `appearanceGroup`, `themePreset`, `colorMode`, `customBgColor`, `customCornerRadius`, `innerCornerRadius`, `customBackgroundPath`, `backgroundOpacityPercent`, `language`, `windowBordersGroup`, `customBorderColor`, `windowBorderMode`, `layoutGroup`, `dialogPosition`, `rememberPosition`, `dialogLayout`, `dialogWidthPreset`, `customDialogWidth`, `customBarHeight`, `customFontSize`, `uiScalePercent`, `actionButtonsGroup`, `hideBrowse`, `hideRun`, `hideClose`, `hideSettings`, `historyBehaviorGroup`, `maxHistoryItems`, `visibleHistoryRows`, `showTimestamp`, `clearInitialInput`, `clearStoredHistory`, `taskbarClickAction`, `closeOnClickOutside`, `runAsAdmin`, `adminIndicatorPlacement`, `ctrlEnterSwitchesPrivileges`, `customAliases`, `experimentalGroup`, `macOsUi`, `macOsTheme`, `macOsGlassTint`, `uiFontFamily`
- **Ganchos e escutas** (4):
  - 18372: `WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Orig);`
  - 18373: `WindhawkUtils::SetFunctionHook(SetForegroundWindow, SetForegroundWindow_Hook, &SetForegroundWindow_O`
  - 18374: `WindhawkUtils::SetFunctionHook(SwitchToThisWindow, SwitchToThisWindow_Hook, &SwitchToThisWindow_Orig`
  - 18542: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (408 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp`): 2999 LvGpuFor · 3004 LvGpuDetach · 3016 LvGpuShow · 3020 LvGpuAttach · 11043 RunWindowsFluentMenu · 11122 RunFluentPopupMenu · 15464 LvDrawIconCached · 16929 RunDlgSubclassProc · 18181 ShowWindow_Hook · 18205 SwitchToThisWindow_Hook · 18229 SetForegroundWindow_Hook · 18348 RunDialogModInit · 18379 RunDialogAfterInitEnumProc · 18389 RunDialogModAfterInit · 18393 RunDialogModSettingsChanged · 18400 RunDialogModBeforeUninit · 18406 RunDialogModUninit · 18442 Wh_ModBeforeUninit · 18465 EntryPoint_Hook · 18470 Wh_ModInit · 18554 Wh_ModAfterInit · 18619 Wh_ModSettingsChanged · 18632 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 78 (modern-run-dialog-ui-lv 7.0.1.0-lv.5 (op)

<!-- /auto -->

## Notas

- **Decisões do dono:** o mesmo visual do original instalado, com o motor na GPU. Janela hospedeira com DComp sobre o diálogo, que mantém uma máscara de clique invisível (ULW alfa 1). Abrir com EaseInOut e leve fade; fechar é o inverso, um pouco mais rápido. **Nunca mola.**
- **Cara do Explorer carvão:** `themePreset custom`, `customBgColor #151515` opaco, borda #222222, cantos 8. Sem translucidez e sem a luz que segue o mouse ("ofusca"). Hover instantâneo. A seleção só desliza com as setas. A roda rola suave (ease-out 0,18 s, sem mola).
- **Armadilha:** "continua translúcido" vinha da opacidade guardada (LocalStorage `InAppCfg_backgroundOpacityPercent_<SID>` e a configuração `backgroundOpacityPercent`). O código força alfa 1 com cor própria.
- **Não feito:** a altura da lista mudar suave.
- **lv.6 (20/12): medidor de quadros** no laço do vidro (`meter.Begin` depois da espera, `End` depois do commit,
  `Report("vidro")` quando a animação termina). Medido: 117 quadros, 169 fps, trabalho 0,28 ms (o ritmo é o da
  captura do fundo). Abrir e fechar animam por animações declarativas do DComp, sem laço próprio.
