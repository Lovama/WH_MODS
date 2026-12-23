# Run Dialog (lv) (`modern-run-dialog-ui-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp` (18748 linhas) · versão 7.0.1.0-lv.10 · roda em `explorer.exe`
- **O que faz:** Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios
- **Configurações** (43): `appearanceGroup`, `themePreset`, `colorMode`, `customBgColor`, `customCornerRadius`, `innerCornerRadius`, `customBackgroundPath`, `backgroundOpacityPercent`, `language`, `windowBordersGroup`, `customBorderColor`, `windowBorderMode`, `layoutGroup`, `dialogPosition`, `rememberPosition`, `dialogLayout`, `dialogWidthPreset`, `customDialogWidth`, `customBarHeight`, `customFontSize`, `uiScalePercent`, `actionButtonsGroup`, `hideBrowse`, `hideRun`, `hideClose`, `hideSettings`, `historyBehaviorGroup`, `maxHistoryItems`, `visibleHistoryRows`, `showTimestamp`, `clearInitialInput`, `clearStoredHistory`, `taskbarClickAction`, `closeOnClickOutside`, `runAsAdmin`, `adminIndicatorPlacement`, `ctrlEnterSwitchesPrivileges`, `customAliases`, `experimentalGroup`, `macOsUi`, `macOsTheme`, `macOsGlassTint`, `uiFontFamily`
- **Ganchos e escutas** (4):
  - 18483: `WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Orig);`
  - 18484: `WindhawkUtils::SetFunctionHook(SetForegroundWindow, SetForegroundWindow_Hook, &SetForegroundWindow_O`
  - 18485: `WindhawkUtils::SetFunctionHook(SwitchToThisWindow, SwitchToThisWindow_Hook, &SwitchToThisWindow_Orig`
  - 18646: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (411 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp`): 377 LvToolAlone · 3112 LvGpuFor · 3117 LvGpuDetach · 3128 LvGpuShow · 3132 LvGpuAttach · 11154 RunWindowsFluentMenu · 11233 RunFluentPopupMenu · 15575 LvDrawIconCached · 17040 RunDlgSubclassProc · 18292 ShowWindow_Hook · 18316 SwitchToThisWindow_Hook · 18340 SetForegroundWindow_Hook · 18459 RunDialogModInit · 18490 RunDialogAfterInitEnumProc · 18500 RunDialogModAfterInit · 18504 RunDialogModSettingsChanged · 18511 RunDialogModBeforeUninit · 18517 RunDialogModUninit · 18557 Wh_ModBeforeUninit · 18579 EntryPoint_Hook · 18584 Wh_ModInit · 18658 Wh_ModAfterInit · 18723 Wh_ModSettingsChanged · 18736 Wh_ModUninit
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
- **lv.8 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061).
- **lv.9 (23/12):** o descarregamento espera o pedido de permissão da captura, que era uma linha solta (P-062).
- **lv.10 (23/12):** se a linha do vidro não parasse em 3 s, o objeto era apagado com ela ainda desenhando; agora ele e o código ficam (P-062).
  Teste novo: `python tools/test/executar.py` (abre em ~120 ms, some em ~255 ms, nada sobra). O diálogo do próprio Windows deixa 3 objetos GDI por
  abertura, medido num processo sem o mod: não é nosso. Conhecido: com fundo opaco a captura ainda roda, só para medir a claridade.
