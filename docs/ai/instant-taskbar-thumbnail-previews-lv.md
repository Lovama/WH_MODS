# Miniaturas da barra (lv) (`instant-taskbar-thumbnail-previews-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp` (3269 linhas) · versão 1.2.1-lv.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Miniaturas da barra de tarefas sem atraso, com movimento sem mola e vidro do Tema
- **Configurações** (9): `delayMs`, `closeDelayMs`, `thumbnailRemovalDelayMs`, `closeOnOutsideClick`, `closeOnStartButtonHover`, `aimTowardPreviews`, `aimAnchorHeightPercent`, `smoothMotion`, `themeGlass`
- **Ganchos e escutas** (43):
  - 2647: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)cons`
  - 2655: `public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(`
  - 2663: `public: void __cdecl std::_Ref_count_base::_Decref(void)`
  - 2671: `private: void __cdecl TaskbarHost::RegisterLightDismiss(void)`
  - 2679: `private: void __cdecl TaskbarHost::UnregisterLightDismiss(void)`
  - 2687: `public: __cdecl winrt::impl::consume_Windows_UI_Internal_Input_ILightDismissAction<struct winrt::Win`
  - 2688: `public: struct winrt::event_token __cdecl winrt::impl::consume_Windows_UI_Internal_Input_ILightDismi`
  - 2704: `public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation`
  - 2712: `public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation`
  - 2720: `if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,`
  - 2743: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisiblePen`
  - 2744: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisiblePen`
  - 2751: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutDismissPen`
  - 2759: `public: __cdecl winrt::impl::consume_Windows_UI_ViewManagement_IUISettings<struct winrt::Windows::UI`
  - 2760: `public: unsigned int __cdecl winrt::impl::consume_Windows_UI_ViewManagement_IUISettings<struct winrt`
  - 2768: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerEnteredItemWithHove`
  - 2776: `public: void __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::SetTargetItem(struct wi`
  - 2784: `public: virtual __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::~HoverUIItemsCollect`
  - 2792: `public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winrt::Windows::F`
  - 2793: `public: unsigned int __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winr`
  - 2801: `public: void __cdecl winrt::Taskbar::implementation::HoverUIItemsCollection::OnSourceArrayChanged(st`
  - 2809: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::CommitDismissFlyout(voi`
  - 2817: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::UpdateFlyoutWindowPosit`
  - 2825: `public: virtual __cdecl winrt::Taskbar::implementation::HoverFlyoutController::~HoverFlyoutControlle`
  - 2833: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::HideAllHoverFlyouts(voi`
  - 2841: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerEnteredFlyoutFrame(`
  - 2849: `private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::OnPointerExitedFlyoutFrame(v`
  - 2857: `public: virtual __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::~HoverFlyoutModel(void)`
  - 2865: `private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnLightDismissTriggered(str`
  - 2873: `public: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::OnPointerEntere`
  - … e mais 13 (`grep -n "Wh_SetFunctionHook\|::" mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp`)
- **Mapa** (129 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp`): 580 LightDismissActionDismissed_Hook · 604 TaskbarHostRegisterLightDismiss_Hook · 621 TaskbarHostUnregisterLightDismiss_Hook · 633 TaskbarHostDestructor_Hook · 655 HoverFlyoutModelOnPointerEnteredFlyoutFrame_Hook · 666 HoverFlyoutModelOnPointerExitedFlyoutFrame_Hook · 674 HoverFlyoutModelDestructor_Hook · 830 CommitDismissFlyout_Hook · 852 TaskbarModelGetHostWindowID_Hook · 863 TaskbarFlyoutGetWindowID_Hook · 872 UpdateFlyoutWindowPosition_Hook · 940 HideAllHoverFlyouts_Hook · 946 HoverFlyoutControllerDestructor_Hook · 953 TaskbarControllerOnLightDismissTriggered_Hook · 1026 ExperienceToggleButtonOnPointerEntered_Hook · 1066 HoverUIItemsCollectionSetTargetItem_Hook · 1073 HoverUIItemsCollectionDestructor_Hook · 1146 TransitionToFlyoutVisiblePendingState_Hook · 1174 HoverFlyoutModelOnPointerEnteredItemWithHoverFlyout_Hook · 1189 TransitionToFlyoutDismissPendingState_Hook · 1231 MouseHoverTime_Hook · 1427 FlyoutFrameTargets_Hook · 1567 LvEase · 1573 LvMs · 1578 LvElementFromImpl · 1588 LvFrame · 1593 LvGrid · 1601 LvForEachNamed · 1615 LvImplicitFor · 1648 LvRetimeImplicit · 1665 LvInstantHover · 1678 LvReadGlass · 1700 LvApplyGlass · 1724 LvPrepare · 1733 LvPlayEntrance · 1764 LvRememberFrame · 1772 LvStyleFlyout · 1785 LvEntrance_Hook · 1800 LvEntranceNext_Hook · 1806 LvReinvoke_Hook · 2420 LvAppIdOf · 2445 LvTaskbarShows · 2463 LvCloseAllLike · 2479 LvIsClose · 2480 LvMaybeCloseAll · 2495 LvWindowTitled · 2511 LvCloseAllFallback · 2532 LvThumbnailTitle · 2546 LvPostMessageW_Hook · 2553 LvSendMessageTimeoutW_Hook · 2561 LvSendNotifyMessageW_Hook · 2568 LvOnCloseButtonClicked_Hook · 2981 ApplyQueuedTaskbarHooks · 3012 LoadLibraryExW_Hook · 3022 HookLoadLibraryExW · 3067 RunFromWindowThread · 3161 RunTaskbarThreadOperationCallback · 3183 RunOnTaskbarThreads · 3194 Wh_ModInit · 3225 Wh_ModAfterInit · 3241 Wh_ModSettingsChanged · 3257 Wh_ModBeforeUninit · 3265 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/instant-taskbar-thumbnail-previews`): 520 linhas novas ou trocadas, em 9 trechos. Os maiores:
  - 1551–1813 (263): LvMs()
  - 2409–2586 (178): LvAppIdOf()
  - 2–107 (106): @id              instant-taskbar-thumbnail-previews-lv
  - 2903–2907 (5): {{LR"(public: void __cdecl winrt::Taskbar::implementation::F
  - 3037–3041 (5): lv: Shift + X on a thumbnail (see LvOnCloseButtonClicked_Hoo
  - 2387–2390 (4): g_lvMotion.store(Wh_GetIntSetting(L"smoothMotion") != 0,
  - 837–838 (2): void LvStyleFlyout();
  - 3266–3267 (2): lv: a Shift + X fallback still pending must not run after th
  - 879–879 (1): LvStyleFlyout();
- **Citado em:** `docs/TESTES-antigos.md`: 395 (Miniaturas da barra (lv) 1.2.1-lv.1 (202) · `docs/HISTORICO.md`: 199 (Grupo G: Miniaturas da barra em vidro (f)

<!-- /auto -->

## Notas

- **O que o fork muda** (o resto é do original, Alchemy 1.2.1): a entrada vira nossa (ganchos `FlyoutFrame::StartEntranceAnimation` e `PlayReinvokeAnimation`: fade + sobe 8 px, EaseInOut 200 ms, na `HoverFlyoutGrid`). `StartEntranceAnimationOnNextLayout` só guarda o quadro. No `UpdateFlyoutWindowPosition`, o deslize do Windows vira EaseInOut 240 ms. O hover das miniaturas fica instantâneo. O fundo vira `AcrylicBrush` HostBackdrop com `GlassTint`/`GlassVeil` do Tema.
- **A saída fica a do Windows** (~70 ms): pulá-la deixa a janela invisível uns 0,7 s ainda pegando o mouse.
- **Armadilha (derrubou o Explorer):** nada de tratador de evento XAML (`SizeChanged` etc.) num mod que é recarregado. Ao descarregar, o tratador aponta para código que sumiu. Só ganchos e objetos de composição.
- O original fica desligado (`Disabled=1`): os dois mexem nas mesmas funções.
- **Desligado em 14/12 (culpado):** com ele ligado, o mouse fica a ~1 fps e com 500 ms de atraso nos primeiros minutos depois de ligar o PC, até travar tudo. Ver o PLANO. O original (`instant-taskbar-thumbnail-previews`) também fica desligado.
- **15/12:** religado pelo dono depois do Marquee lv.5 (gancho do mouse numa linha só dele); no "Reiniciar o Explorer" o mouse não travou. O travamento de 14/12 era nos primeiros minutos depois de ligar o Windows: ainda falta ver isso.
- **lv.2 (20/12): Shift + X fecha todas as janelas do app** (ideia 50 do dono). Gancho em
  `TaskItemThumbnailView::OnCloseButtonClicked` (Taskbar.View.dll, opcional): com Shift, o X segue normal e
  marca os próximos 0,5 s. Dois caminhos:
  1. O "fechar" que a barra manda à janela (`WM_SYSCOMMAND SC_CLOSE` ou `WM_CLOSE` por `PostMessageW`,
     `SendMessageTimeoutW` ou `SendNotifyMessageW`, enganchados no Explorer; custam uma comparação) dá a janela
     exata; as outras do mesmo app recebem `SC_CLOSE`. O log diz por qual API veio ("o fechar veio por").
  2. Se nada disso aparecer em 0,4 s (temporizador): o título da miniatura (nome de automação do
     `Taskbar.TaskItemThumbnailView`, subindo da árvore a partir do botão) acha a janela na hora do clique, e
     todas as janelas do app ainda abertas recebem `SC_CLOSE` (menos a que está presa num "Salvar?").
  - Mesmo app = mesmo AppUserModelID da janela, ou o mesmo exe quando o app não define um. Só janelas que a
    barra mostra (visíveis, sem dono, sem ser ferramenta, sem cloak: outra área de trabalho fica), nunca
    Progman/WorkerW/barra.
  - **Não testado na tela:** o mouse simulado (SendInput, `hoverat.exe`) não abre a janela das miniaturas nesta
    barra (nenhuma janela nova aparece), então o clique no X fica com o dono. Para ver o caminho usado:
    `LoggingEnabled=1` e `python tools/test/dbwin.py 30 "Shift + X"`.
