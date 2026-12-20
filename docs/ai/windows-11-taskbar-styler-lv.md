# Taskbar Styler (lv) (`windows-11-taskbar-styler-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp` (22243 linhas) · versão 1.11.2-lv.5 · roda em `explorer.exe` · x86-64
- **O que faz:** Temas para a barra de tarefas do Windows 11, com o DockLike ajustado
- **Configurações** (62): `theme`, `TranslucentTaskbar`, `DockLike`, `SimplyTransparent`, `Squircle`, `Matter`, `WinXP`, `WinXP_variant_Zune`, `Bubbles`, `RosePine`, `WinVista`, `CleanSlate`, `Lucent`, `Lucent_variant_Light`, `SunValley`, `21996Taskbar`, `BottomDensy`, `BottomDensy_variant_NoInd`, `TaskbarXII`, `xdark`, `Windows7`, `Aeris`, `Plasma`, `WindowGlass`, `WindowGlass_variant_Split`, `WindowGlass_variant_FullLength`, `Surface`, `Luminosity_variant_Dock`, `Luminosity_variant_Classic`, `Luminosity_variant_Compact`, `LayerMicaUI`, `Fluid`, `TintedGlass`, `TaskbarToStatusbar`, `UltraWideFriendly`, `LiquidGlass2`, `LiquidGlass`, `LiquidGlass_variant_Alternate`, `Borderless`, `Command_Center`, `FluentGlass`, `OS26_Liquid_Glass_variant_ClearMacDock`, `OS26_Liquid_Glass_variant_ClearMacDockCompact`, `OS26_Liquid_Glass_variant_ClearTaskbar`, `OS26_Liquid_Glass_variant_DarkMacDock`, `OS26_Liquid_Glass_variant_DarkMacDockCompact`, `OS26_Liquid_Glass_variant_DarkTaskbar`, `FrostyGlass`, `FrostedAcrylic`, `Pills`, `Blob`, `Minecraft_Hotbar`, `One_UI_8_5_variant_Dock`, `One_UI_8_5_variant_Taskbar`, `styleConstants`, `controlStyles`, `themeResourceVariables`, `clickThroughTaskbar`, `xamlDiagnosticsHandling`, `alert`, `block`, `allow`
- **Ganchos e escutas** (8):
  - 21524: `HHOOK hook = SetWindowsHookEx(`
  - 21789: `return WindhawkUtils::SetFunctionHook(`
  - 22087: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,`
  - 22096: `WindhawkUtils::SetFunctionHook(pCreateWindowInBand,`
  - 22104: `WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,`
  - 22113: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 22119: `WindhawkUtils::SetFunctionHook(pKernelBaseRegOpenKeyExW, RegOpenKeyExW_Hook,`
  - 22124: `WindhawkUtils::SetFunctionHook(pKernelBaseRegQueryValueExW,`
- **Mapa** (273 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp`): 151 LvHandlerFailed · 184 LvThreadStart · 200 LvThread · 21503 RunFromWindowThread · 21772 HookInitializeXamlDiagnosticsExIfNeeded · 21796 LoadLibraryExW_Hook · 22082 Wh_ModInit · 22136 Wh_ModAfterInit · 22162 Wh_ModUninit · 22204 Wh_ModSettingsChanged
- **Citado em:** `docs/HISTORICO.md`: 294 (Ideia 1: Medidor do sistema na barra (20)

<!-- /auto -->

## Notas

- **O que o fork acrescenta ao DockLike:** a bandeja com o mesmo formato do dock (altura toda, cantos de cima redondos), sem mexer na posição dos ícones.
- **Armadilha:** o DockLike pinta os fundos dos botões com `AcrylicBrush`. Nenhum mod pode pôr `BrushTransition` neles (ver [Taskbar Smooth Motion](taskbar-smooth-motion-lv.md)).
- O explorer-styler (outro mod, não este) guarda as cores XAML do Explorer carvão. Nunca `backgroundTranslucentEffect=none` lá.
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- `LvHandlerFailed` vem da peça `shared/lv-base.h` (bloco `// ==lv-shared lv-base==`): mudar lá e rodar `python tools/shared.py`.
