# Taskbar Styler (lv) (`windows-11-taskbar-styler-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp` (22254 linhas) · versão 1.11.2-lv.6 · roda em `explorer.exe` · x86-64
- **O que faz:** Temas para a barra de tarefas do Windows 11, com o DockLike ajustado
- **Configurações** (62): `theme`, `TranslucentTaskbar`, `DockLike`, `SimplyTransparent`, `Squircle`, `Matter`, `WinXP`, `WinXP_variant_Zune`, `Bubbles`, `RosePine`, `WinVista`, `CleanSlate`, `Lucent`, `Lucent_variant_Light`, `SunValley`, `21996Taskbar`, `BottomDensy`, `BottomDensy_variant_NoInd`, `TaskbarXII`, `xdark`, `Windows7`, `Aeris`, `Plasma`, `WindowGlass`, `WindowGlass_variant_Split`, `WindowGlass_variant_FullLength`, `Surface`, `Luminosity_variant_Dock`, `Luminosity_variant_Classic`, `Luminosity_variant_Compact`, `LayerMicaUI`, `Fluid`, `TintedGlass`, `TaskbarToStatusbar`, `UltraWideFriendly`, `LiquidGlass2`, `LiquidGlass`, `LiquidGlass_variant_Alternate`, `Borderless`, `Command_Center`, `FluentGlass`, `OS26_Liquid_Glass_variant_ClearMacDock`, `OS26_Liquid_Glass_variant_ClearMacDockCompact`, `OS26_Liquid_Glass_variant_ClearTaskbar`, `OS26_Liquid_Glass_variant_DarkMacDock`, `OS26_Liquid_Glass_variant_DarkMacDockCompact`, `OS26_Liquid_Glass_variant_DarkTaskbar`, `FrostyGlass`, `FrostedAcrylic`, `Pills`, `Blob`, `Minecraft_Hotbar`, `One_UI_8_5_variant_Dock`, `One_UI_8_5_variant_Taskbar`, `styleConstants`, `controlStyles`, `themeResourceVariables`, `clickThroughTaskbar`, `xamlDiagnosticsHandling`, `alert`, `block`, `allow`
- **Ganchos e escutas** (8):
  - 21535: `HHOOK hook = SetWindowsHookEx(`
  - 21800: `return WindhawkUtils::SetFunctionHook(`
  - 22098: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,`
  - 22107: `WindhawkUtils::SetFunctionHook(pCreateWindowInBand,`
  - 22115: `WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,`
  - 22124: `WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,`
  - 22130: `WindhawkUtils::SetFunctionHook(pKernelBaseRegOpenKeyExW, RegOpenKeyExW_Hook,`
  - 22135: `WindhawkUtils::SetFunctionHook(pKernelBaseRegQueryValueExW,`
- **Mapa** (273 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp`): 151 LvHandlerFailed · 184 LvThreadStart · 200 LvThread · 21514 RunFromWindowThread · 21783 HookInitializeXamlDiagnosticsExIfNeeded · 21807 LoadLibraryExW_Hook · 22093 Wh_ModInit · 22147 Wh_ModAfterInit · 22173 Wh_ModUninit · 22215 Wh_ModSettingsChanged
- **Citado em:** `docs/HISTORICO.md`: 294 (Ideia 1: Medidor do sistema na barra (20)

<!-- /auto -->

## Notas

- **O que o fork acrescenta ao DockLike:** a bandeja com o mesmo formato do dock (altura toda, cantos de cima redondos), sem mexer na posição dos ícones.
- **Armadilha:** o DockLike pinta os fundos dos botões com `AcrylicBrush`. Nenhum mod pode pôr `BrushTransition` neles (ver [Taskbar Smooth Motion](taskbar-smooth-motion-lv.md)).
- O explorer-styler (outro mod, não este) guarda as cores XAML do Explorer carvão. Nunca `backgroundTranslucentEffect=none` lá.
- **Tratadores XAML protegidos (2026-12-14):** todo tratador e `TryEnqueue` começa com `try {` e termina em `catch (...) { LvHandlerFailed(...) }` (grava `%LOCALAPPDATA%\lv-erros.log`). Tratador novo segue o mesmo molde; o fiscal (`tools/regras.py`) acusa os que faltarem.
- `LvHandlerFailed` vem da peça `shared/lv-base.h` (bloco `// ==lv-shared lv-base==`): mudar lá e rodar `python tools/shared.py`.
- **lv.6 (21/12): dicas (tooltips) de vidro na barra (ideia 56).** No tema DockLike do fork (o do dono), duas
  regras: `ToolTip` transparente e sem borda; `ToolTip > ContentPresenter#LayoutRoot` com
  `<WindhawkBlur BlurAmount="18" TintColor="#B8161616"/>` (desfoque ao vivo do que está atrás, véu escuro, nada
  clareia), `CornerRadius=8` e a borda em degradê claro em cima (#26→#12→#0B FFFFFF, como os cartões). Texto no
  tamanho nativo. Conferido com o `hoverat.exe` sobre o ícone de volume (foto): cantos e borda novos.
  **O atraso não mudou:** o XAML do sistema não tem propriedade para o tempo da dica (o `ToolTipService` do UWP
  não expõe `InitialShowDelay`); os botões de apps já mostram a miniatura na hora (Instant Thumbnail Previews).
  Para mudar o visual: as regras ficam no fim de `g_themeDockLike` (`lv.6 (ideia 56)`).
