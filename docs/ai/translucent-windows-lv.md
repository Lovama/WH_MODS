# Translucent Windows (lv) (`translucent-windows-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/translucent-windows/translucent-windows-lv.wh.cpp` (7066 linhas) · versão 1.8.2-lv.2 · roda em `*`
- **O que faz:** Efeitos translúcidos nativos do Windows 11, com diálogos clássicos limpos e um modo de fundo sólido
- **Configurações** (4): `RenderingMod`, `BackgroundEffects`, `FlyoutsEffects`, `RuledPrograms`
- **Ganchos e escutas** (39):
  - 1373: `public: void __cdecl DirectUI::Element::PaintBackground(struct HDC__ *,class DirectUI::Value *,struc`
  - 1382: `WindhawkUtils::HookSymbols(hDui, dui70dll_hooks, ARRAYSIZE(dui70dll_hooks));`
  - 5491: `WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, HookedDwmExtendFrameIntoClientArea, &Dw`
  - 5495: `WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, HookedDwmSetWindowAttribute, &DwmSetWindowAttr`
  - 5633: `protected: static __int64 __cdecl CThemeMenu::MenuKeyboardMsgProc(int,unsigned __int64,__int64)`
  - 5651: `if (!WindhawkUtils::HookSymbols(hUxTheme, uxtheme_dll_hooks, !isFlyoutEffectEnabled ? ARRAYSIZE(uxth`
  - 6078: `if (!WindhawkUtils::HookSymbols(hUser32, user32_dll_hooks, areSysColorsApplied ? 2 : ARRAYSIZE(user3`
  - 6274: `if (!WindhawkUtils::HookSymbols(hComCtl32, comctl32_dll_hooks, ARRAYSIZE(comctl32_dll_hooks))) {`
  - 6357: `private: void __cdecl CNscTree::DrawDivider(struct HDC__ *,struct _TREEITEM *)`
  - 6370: `public: virtual long __cdecl CNscTree::GetWindowsDDT(struct HWND__ * *,struct HWND__ * *)`
  - 6387: `if (!WindhawkUtils::HookSymbols(hExplorerFrame, explorerframe_dll_hooks, ARRAYSIZE(explorerframe_dll`
  - 6482: `if (!WindhawkUtils::HookSymbols(hWinbrand , winbrand_dll_hooks, ARRAYSIZE(winbrand_dll_hooks))) {`
  - 6572: `private: static __int64 __cdecl CFileNameComboBox::s_ComboBoxRootSubclass(struct HWND__ *,unsigned i`
  - 6585: `public: virtual long __cdecl CComboBoxExBase::OnWinEvent(struct HWND__ *,unsigned int,unsigned __int`
  - 6603: `if (!WindhawkUtils::HookSymbols(hComDlg32 , comdlg32_dll_hooks, ARRAYSIZE(comdlg32_dll_hooks))) {`
  - 6756: `WindhawkUtils::SetFunctionHook(DefWindowProc, HookedDefWindowProcW, &DefWindowProc_orig);`
  - 6757: `WindhawkUtils::SetFunctionHook(GetThemeColor, HookedGetColorTheme, &GetThemeColor_orig);`
  - 6758: `WindhawkUtils::SetFunctionHook(DrawThemeBackground, HookedDrawThemeBackground, &DrawThemeBackground_`
  - 6759: `WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx, HookedDrawThemeBackgroundEx, &DrawThemeBackgro`
  - 6760: `WindhawkUtils::SetFunctionHook(DrawThemeEdge, HookedDrawThemeEdge, &DrawThemeEdge_orig);`
  - 6768: `WindhawkUtils::SetFunctionHook(FillRect, HookedFillRect, &FillRect_orig);`
  - 6769: `WindhawkUtils::SetFunctionHook(GetSysColor, HookedGetSysColor, &GetSysColor_orig);`
  - 6770: `WindhawkUtils::SetFunctionHook(GetSysColorBrush, HookedGetSysColorBrush, &GetSysColorBrush_orig);`
  - 6771: `WindhawkUtils::SetFunctionHook(DrawEdge, HookedDrawEdge, &DrawEdge_orig);`
  - 6773: `WindhawkUtils::SetFunctionHook(DrawTextWithGlow, HookedDrawTextWithGlow, &DrawTextWithGlow);`
  - 6774: `WindhawkUtils::SetFunctionHook(DrawTextW, HookedDrawTextW, &DrawTextW_orig);`
  - 6775: `WindhawkUtils::SetFunctionHook(ExtTextOutW, HookedExtTextOutW, &ExtTextOutW_orig);`
  - 6776: `WindhawkUtils::SetFunctionHook(DrawThemeText, HookedDrawThemeText, &DrawThemeText_orig);`
  - 6777: `WindhawkUtils::SetFunctionHook(DrawThemeTextEx, HookedDrawThemeTextEx, &DrawThemeTextEx_orig);`
  - 6780: `WindhawkUtils::SetFunctionHook(GetThemeMargins, HookedGetThemeMargins, &GetThemeMargins_orig);`
  - … e mais 9 (`grep -n "Wh_SetFunctionHook\|::" mods/translucent-windows/translucent-windows-lv.wh.cpp`)
- **Mapa** (192 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/translucent-windows/translucent-windows-lv.wh.cpp`): 853 HookedSetWindowLongW · 865 HookedSetWindowLongPtrW · 876 HookedDwmSetWindowAttribute · 916 HookedDwmExtendFrameIntoClientArea · 969 HookedNtUserShowWindow · 1247 HookedDrawTextWithGlow · 1274 HookedDrawTextW · 1305 HookedDrawThemeTextEx · 1328 HookedDrawThemeText · 1344 Element_PaintBgHook · 1367 CplDuiHook · 1524 HookedGetSysColor · 1533 HookedGetSysColorBrush · 1583 HookedGetColorTheme · 5246 HookedDrawThemeEdge · 5259 HookedGetThemeMargins · 5297 HookedGetThemeFont · 5377 HookedDefWindowProcW · 5490 DwmExpandFrameIntoClientAreaHook · 5494 DwmSetWindowAttributeHook · 5498 HookedGetThemeTransitionDuration · 5513 HookedCThemeMenu_MenuKeyboardMsgProc_orig · 5534 Hooked_GetBrushesForPart · 5550 Hooked_BorderRect · 5597 UxThemeHooks · 5899 Hooked_MB_DlgProc · 5909 Hooked_DrawCommandRectangle · 5943 HookedRenderTooltip · 6015 User32Hooks · 6086 HookedDrawShadowTextEx · 6098 Hooked_SHThemeDrawText · 6111 HookedSHThemeFillTextRect · 6134 HookedFillRectClr · 6161 HookedListBox_GetBrush · 6173 HookedComboEx_OnDrawItem · 6186 Comctl32Hooks · 6312 Hooked_CNscTree_DrawDivider · 6350 ExplorerFrameHooks · 6447 HookedBrandingLoadImage · 6458 WinbrandHooks · 6489 HookedFillRect · 6501 HookedSetDarkThemeColors · 6513 HookedCFileNameComboBox_s_ComboBoxRootSubclass · 6530 HookedCComboBoxExBase_OnWinEvent · 6551 Comdlg32Hooks · 6629 HookedDrawEdge · 6750 CustomRenderingHooks · 6785 ApplyHooks · 6989 Wh_ModInit · 7021 Wh_ModAfterInit · 7033 Wh_ModUninit · 7062 Wh_ModSettingsChanged
- **Mudanças em relação ao original** (`upstream/translucent-windows`): 493 linhas novas ou trocadas, em 49 trechos. Os maiores:
  - 6609–6749 (141): TwEdgeRing()
  - 223–327 (105): enum BACKGROUNDTYPE
  - 834–903 (70): TwReassertAccent()
  - 952–986 (35): HookedNtUserShowWindow()
  - 2–31 (30): @id              translucent-windows-lv
  - 5419–5448 (30): HandleEffects()
  - 544–569 (26): IsLvOwnedWindow()
  - 6089–6114 (26): Hooked_SHThemeDrawText()
  - 6491–6515 (25): HookedSetDarkThemeColors()
  - 1024–1040 (17): TwIsHighlightColor()
  - 5248–5261 (14): HookedGetThemeMargins()
  - 6163–6175 (13): HookedComboEx_OnDrawItem()
  - 107–118 (12): - solid: Sólido (cor opaca do campo abaixo)
  - 5901–5911 (11): Hooked_DrawCommandRectangle()
  - 1526–1535 (10): HookedGetSysColorBrush()
  - 5359–5367 (9): lv: opaque solid fill without the acrylic luminosity layer. 
  - 5474–5482 (9): if (g_settings.DialogsOnly) {
  - 7009–7016 (8): if (g_settings.DialogsOnly) {
  - 5659–5664 (6): if()
  - 6792–6797 (6): }
  - 6937–6942 (6): if()
  - 511–513 (3): VOID EnableBlurBehind(HWND hWnd);
  - 134–135 (2): #include <vector>
  - 5851–5852 (2): if (!TwInScope())
  - 5875–5876 (2): if (!TwInScope())
- **Citado em:** `docs/TESTES.md`: 223 (Conexões (2026-12-12): Tema, Espiar com )

<!-- /auto -->

## Notas

- **Configuração do dono (no registro, com backups em `backups/`):** `SysColors` desligado. Ligado, chama `SetSysColors` no sistema todo e deixa os diálogos meio pretos. A regra do `explorer.exe` usa `BackgroundEffects.type=none`, `ThemeBackground=0`, `AccentColorControls=0`. Os diálogos do Explorer ficam carvão #151515 sólido; os de outros apps, vidro mais escuro (~B4101010).
- **Armadilha das regras:** o laço para no primeiro alvo vazio. Uma regra vazia no meio mata todas as de depois. As regras antigas usam a chave `type`, que o código não lê mais (lê `BackgroundEffects.type`).
- **O que o fork acrescenta:** a opção "Sólido", "Apenas diálogos clássicos" por regra (Executar e janelas de cópia ficam de fora), e separadores e listas escuras sem `SysColors`.
- Também engancha `GetSysColor` no Explorer: o Desktop Marquee depende de olhar a pilha por causa disso.
- **Decisão do dono (2026-12-12):** remover a regra vazia [17], para que as regras de Taskmgr, mmc, WmiPrvSE e MSI_util voltem a valer. Conferir no registro se já foi feito antes de mexer.
- **Aparece em dumps de queda e é inocente:** `HookedRealDefWindowProcWorker` (+0x16edc no lv.2) está na pilha de toda mensagem que passa pelo `DefWindowProc` do Explorer. Ele só muda as mensagens `WM_CTLCOLOR*`.
- **Desligado em 14/12 para teste:** suspeito das janelas roxas (cor de destaque) e do travamento nos primeiros ~40 s depois de ligar o PC. Está em `*` (115 de 205 processos). Ver o item no PLANO antes de religar ou mexer.
