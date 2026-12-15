# Miniaturas da barra (lv) (`instant-taskbar-thumbnail-previews-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp` (3079 linhas) · versão 1.2.1-lv.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Miniaturas da barra de tarefas sem atraso, com movimento sem mola e vidro do Tema
- **Configurações** (9): `delayMs`, `closeDelayMs`, `thumbnailRemovalDelayMs`, `closeOnOutsideClick`, `closeOnStartButtonHover`, `aimTowardPreviews`, `aimAnchorHeightPercent`, `smoothMotion`, `themeGlass`
- **Ganchos e escutas** (39):
  - 2466: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 2474: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(`
  - 2482: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 2490: `private: void __cdecl TaskbarHost::RegisterLightDismiss(void)`
  - 2498: `private: void __cdecl TaskbarHost::UnregisterLightDismiss(void)`
  - 2506: `public: __cdecl winrt::impl::consume_Windows_UI_Internal_Input_ILightDismissAction<struct winrt::Win`
  - 2507: `public: struct winrt::event_token __cdecl winrt::impl::consume_Windows_UI_Internal_Input_ILightDismi`
  - 2523: `public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation`
  - 2531: `public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation`
  - 2539: `if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,`
  - 2562: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisiblePen`
  - 2563: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisiblePen`
  - 2570: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutDismissPen`
  - 2578: `public: __cdecl winrt::impl::consume_Windows_UI_ViewManagement_IUISettings<struct winrt::Windows::UI`
  - 2579: `public: unsigned int __cdecl winrt::impl::consume_Windows_UI_ViewManagement_IUISettings<struct winrt`
  - 2587: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerEnteredItemWithHove`
  - 2595: `public: void __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::SetTargetItem(struct wi`
  - 2603: `public: virtual __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::~HoverUIItemsCollect`
  - 2611: `public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winrt::Windows::F`
  - 2612: `public: unsigned int __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winr`
  - 2620: `public: void __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::OnSourceArrayChanged(st`
  - 2628: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::CommitDismissFlyout(voi`
  - 2636: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::UpdateFlyoutWindowPosit`
  - 2644: `public: virtual __cdecl winrt::Taskbar::implementation::HoverFlyoutController::~HoverFlyoutControlle`
  - 2652: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::HideAllHoverFlyouts(voi`
  - 2660: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerEnteredFlyoutFrame(`
  - 2668: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerExitedFlyoutFrame(v`
  - 2676: `public: virtual __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::~HoverFlyoutModel(void)`
  - 2684: `private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnLightDismissTriggered(str`
  - 2692: `public: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::OnPointerEntere`
  - … e mais 9 (`grep -n "Wh_SetFunctionHook\|::" mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp`)
- **Mapa** (117 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp`): 577 LightDismissActionDismissed_Hook · 601 TaskbarHostRegisterLightDismiss_Hook · 618 TaskbarHostUnregisterLightDismiss_Hook · 630 TaskbarHostDestructor_Hook · 652 HoverFlyoutModelOnPointerEnteredFlyoutFrame_Hook · 663 HoverFlyoutModelOnPointerExitedFlyoutFrame_Hook · 671 HoverFlyoutModelDestructor_Hook · 827 CommitDismissFlyout_Hook · 849 TaskbarModelGetHostWindowID_Hook · 860 TaskbarFlyoutGetWindowID_Hook · 869 UpdateFlyoutWindowPosition_Hook · 937 HideAllHoverFlyouts_Hook · 943 HoverFlyoutControllerDestructor_Hook · 950 TaskbarControllerOnLightDismissTriggered_Hook · 1023 ExperienceToggleButtonOnPointerEntered_Hook · 1063 HoverUIItemsCollectionSetTargetItem_Hook · 1070 HoverUIItemsCollectionDestructor_Hook · 1143 TransitionToFlyoutVisiblePendingState_Hook · 1171 HoverFlyoutModelOnPointerEnteredItemWithHoverFlyout_Hook · 1186 TransitionToFlyoutDismissPendingState_Hook · 1228 MouseHoverTime_Hook · 1424 FlyoutFrameTargets_Hook · 1564 LvEase · 1570 LvMs · 1575 LvElementFromImpl · 1585 LvFrame · 1590 LvGrid · 1598 LvForEachNamed · 1612 LvImplicitFor · 1645 LvRetimeImplicit · 1662 LvInstantHover · 1675 LvReadGlass · 1697 LvApplyGlass · 1721 LvPrepare · 1730 LvPlayEntrance · 1761 LvRememberFrame · 1769 LvStyleFlyout · 1782 LvEntrance_Hook · 1797 LvEntranceNext_Hook · 1803 LvReinvoke_Hook · 2798 ApplyQueuedTaskbarHooks · 2829 LoadLibraryExW_Hook · 2839 HookLoadLibraryExW · 2879 RunFromWindowThread · 2973 RunTaskbarThreadOperationCallback · 2995 RunOnTaskbarThreads · 3006 Wh_ModInit · 3037 Wh_ModAfterInit · 3053 Wh_ModSettingsChanged · 3069 Wh_ModBeforeUninit · 3077 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/instant-taskbar-thumbnail-previews`): 329 linhas novas ou trocadas, em 6 trechos. Os maiores:
  - 1548–1810 (263): LvMs()
  - 2–104 (103): @id              instant-taskbar-thumbnail-previews-lv
  - 2384–2387 (4): g_lvMotion.store(Wh_GetIntSetting(L"smoothMotion") != 0,
  - 2722–2724 (3): {{LR"(public: void __cdecl winrt::Taskbar::implementation::F
  - 834–835 (2): void LvStyleFlyout();
  - 876–876 (1): LvStyleFlyout();
- **Citado em:** `docs/TESTES.md`: 392 (Miniaturas da barra (lv) 1.2.1-lv.1 (202) · `docs/HISTORICO.md`: 187 (Grupo G: Miniaturas da barra em vidro (f)

<!-- /auto -->

## Notas

- **O que o fork muda** (o resto é do original, Alchemy 1.2.1): a entrada vira nossa (ganchos `FlyoutFrame::StartEntranceAnimation` e `PlayReinvokeAnimation`: fade + sobe 8 px, EaseInOut 200 ms, na `HoverFlyoutGrid`). `StartEntranceAnimationOnNextLayout` só guarda o quadro. No `UpdateFlyoutWindowPosition`, o deslize do Windows vira EaseInOut 240 ms. O hover das miniaturas fica instantâneo. O fundo vira `AcrylicBrush` HostBackdrop com `GlassTint`/`GlassVeil` do Tema.
- **A saída fica a do Windows** (~70 ms): pulá-la deixa a janela invisível uns 0,7 s ainda pegando o mouse.
- **Armadilha (derrubou o Explorer):** nada de tratador de evento XAML (`SizeChanged` etc.) num mod que é recarregado. Ao descarregar, o tratador aponta para código que sumiu. Só ganchos e objetos de composição.
- O original fica desligado (`Disabled=1`): os dois mexem nas mesmas funções.
- **Desligado em 14/12 (culpado):** com ele ligado, o mouse fica a ~1 fps e com 500 ms de atraso nos primeiros minutos depois de ligar o PC, até travar tudo. Ver o PLANO. O original (`instant-taskbar-thumbnail-previews`) também fica desligado.
- **15/12:** religado pelo dono depois do Marquee lv.5 (gancho do mouse numa linha só dele); no "Reiniciar o Explorer" o mouse não travou. O travamento de 14/12 era nos primeiros minutos depois de ligar o Windows: ainda falta ver isso.
