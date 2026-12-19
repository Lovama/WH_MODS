# Centralizar Novas Janelas (lv) (`center-new-windows-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/center-new-windows/center-new-windows-lv.wh.cpp` (1201 linhas) · versão 1.0.1.1-lv.1 · roda em `*`
- **O que faz:** Janelas novas abrem maximizadas quando podem ser maximizadas; as outras abrem centralizadas
- **Configurações** (11): `maximizeResizable`, `fadeTrickEnabled`, `fadeDelayMs`, `resizeEnabled`, `resizeWidth`, `resizeHeight`, `centerDialogs`, `centerUWP`, `centerOffsetY`, `excludeClasses`, `excludeProcesses`
- **Ganchos e escutas** (3):
  - 894: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHook,`
  - 1132: `if (!Wh_SetFunctionHook(`
  - 1143: `if (!Wh_SetFunctionHook(`
- **Mapa** (35 funções): 211 UwpTrackedFrame · 224 UwpIsTracked · 235 UwpClaimFrame · 256 UwpSetCentered · 272 UwpGraceTarget · 328 Settings · 344 ToLower · 350 LoadSettings · 383 GetSettingsSnapshot · 410 IsInternallyExcluded · 432 IsCoreWindow · 438 IsAppFrame · 444 FindParentFrame · 455 IsBlocklisted · 472 IsTopLevelDialogWindow · 478 ShouldHandleWindow · 501 CanResizeWindow · 524 CallRealSetWindowPos · 531 ResizeWindow · 538 CenterWindow · 623 CenterWindowWithGrace · 636 CenterFrameUWP · 658 IsFrameMaximized · 667 FadeRestoreData · 676 TrackFadeThread · 689 FadeRestoreThread · 708 HookedSetWindowPos · 812 UwpPendingFrame · 818 UwpTimerDone · 830 UwpCenterTimerProc · 845 UwpStartTimers · 869 RunFromWindowThreadParam · 874 RunFromWindowThreadHook · 886 RunFromWindowThread · 904 UwpKillTimers · 916 HookedShowWindow · 1092 CacheExeName · 1101 Wh_ModInit · 1159 Wh_ModSettingsChanged · 1164 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/center-new-windows`): 55 linhas novas ou trocadas, em 8 trechos. Os maiores:
  - 2–24 (23): @id              center-new-windows-lv
  - 942–954 (13): lv: maximize when the frame can be maximized (the
  - 154–165 (12): # Centralizar Novas Janelas (lv)
  - 1011–1021 (11): lv: a new window that can be maximized opens maximized, from
  - 775–778 (4): lv: a maximized window is never moved by the grace period.
  - 329–329 (1): bool maximizeResizable = true;  // lv: abrir maximizada quan
  - 353–353 (1): fresh.maximizeResizable = Wh_GetIntSetting(L"maximizeResizab
  - 756–756 (1): } else if (!(uFlags & SWP_NOMOVE) && !IsFrameMaximized(hWnd)
- **Citado em:** `docs/TESTES.md`: 566 (Centralizar Novas Janelas (lv) 1.0.1.1-l)

<!-- /auto -->

## Notas

- **Por que existe:** ideia 37 (19/12). O dono quer todo app aberto maximizado quando a janela
  permite (botão maximizar + borda redimensionável, o `CanResizeWindow` do original), não F11; se
  não permite, só centralizar. **Substitui o oficial `center-new-windows`**, desligado (backup da
  chave em `backups/`); as configurações do original eram todas as padrão.
- **Mudanças (`// lv:`):** opção `maximizeResizable` (padrão ligada). No `HookedShowWindow`, janela
  nova (sem a marca de "já centralizada") com `SW_SHOW`/`SW_SHOWNORMAL`/`SW_SHOWDEFAULT`: centraliza
  ainda escondida (a posição de restaurar fica no centro) e mostra com `SW_SHOWMAXIMIZED`, sem o
  período de graça nem o fade. UWP/WinUI: depois de centralizar o quadro, `SW_MAXIMIZE` se puder.
  O período de graça nunca move uma janela maximizada (regular e UWP).
- **Armadilhas:** `SW_SHOWNA` e `SW_RESTORE` ficam como no original (não roubar o foco). Apps
  que lembram o próprio tamanho (Chrome, Claude) podem restaurar o tamanho deles depois. Roda em
  todos os processos (`@include *`): só age em janelas novas com título e borda; jogos em tela
  cheia sem moldura não são tocados. Versão nova do original: `python tools/upstream-merge.py center-new-windows-lv`.
