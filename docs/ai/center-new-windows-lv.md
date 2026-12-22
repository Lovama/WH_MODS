# Centralizar Novas Janelas (lv) (`center-new-windows-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/center-new-windows/center-new-windows-lv.wh.cpp` (1226 linhas) · versão 1.0.1.1-lv.2 · roda em `*`
- **O que faz:** Janelas novas abrem maximizadas quando podem ser maximizadas; as outras abrem centralizadas
- **Configurações** (11): `maximizeResizable`, `fadeTrickEnabled`, `fadeDelayMs`, `resizeEnabled`, `resizeWidth`, `resizeHeight`, `centerDialogs`, `centerUWP`, `centerOffsetY`, `excludeClasses`, `excludeProcesses`
- **Ganchos e escutas** (3):
  - 907: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHook,`
  - 1157: `if (!Wh_SetFunctionHook(`
  - 1168: `if (!Wh_SetFunctionHook(`
- **Mapa** (36 funções): 211 UwpTrackedFrame · 224 UwpIsTracked · 235 UwpClaimFrame · 256 UwpSetCentered · 272 UwpGraceTarget · 328 Settings · 344 ToLower · 350 LoadSettings · 383 GetSettingsSnapshot · 410 IsInternallyExcluded · 432 IsCoreWindow · 438 IsAppFrame · 444 FindParentFrame · 455 IsBlocklisted · 472 IsTopLevelDialogWindow · 478 ShouldHandleWindow · 502 ProcessIsYoung · 514 CanResizeWindow · 537 CallRealSetWindowPos · 544 ResizeWindow · 551 CenterWindow · 636 CenterWindowWithGrace · 649 CenterFrameUWP · 671 IsFrameMaximized · 680 FadeRestoreData · 689 TrackFadeThread · 702 FadeRestoreThread · 721 HookedSetWindowPos · 825 UwpPendingFrame · 831 UwpTimerDone · 843 UwpCenterTimerProc · 858 UwpStartTimers · 882 RunFromWindowThreadParam · 887 RunFromWindowThreadHook · 899 RunFromWindowThread · 917 UwpKillTimers · 929 HookedShowWindow · 1117 CacheExeName · 1126 Wh_ModInit · 1184 Wh_ModSettingsChanged · 1189 Wh_ModUninit
- **Mudanças em relação ao original** (`upstream/center-new-windows`): 82 linhas novas ou trocadas, em 11 trechos. Os maiores:
  - 2–24 (23): @id              center-new-windows-lv
  - 1026–1047 (22): lv: a new window that can be maximized opens maximized, from
  - 988–1006 (19): lv: some apps (Paint) create their main window already visib
  - 501–513 (13): ProcessIsYoung()
  - 956–968 (13): lv: maximize when the frame can be maximized (the
  - 154–165 (12): # Centralizar Novas Janelas (lv)
  - 788–791 (4): lv: a maximized window is never moved by the grace period.
  - 329–329 (1): bool maximizeResizable = true;  // lv: abrir maximizada quan
  - 353–353 (1): fresh.maximizeResizable = Wh_GetIntSetting(L"maximizeResizab
  - 769–769 (1): } else if (!(uFlags & SWP_NOMOVE) && !IsFrameMaximized(hWnd)
  - 930–930 (1): bool lateNew = false;  // lv: see the visible-window case be
- **Citado em:** `docs/TESTES.md`: 154 (Centralizar Novas Janelas (lv) 1.0.1.1-l)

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
- **lv.2 (20/12): o Paint não abria maximizado** (achado pelo `tools/test/rede.ps1`). O Paint cria a janela já
  visível e só depois chama `ShowWindow(SW_SHOWNORMAL)`, e o original ignora janela visível. Agora uma janela
  visível, nunca tratada, num processo com menos de 15 s (`ProcessIsYoung`), com `SW_SHOW`/`SHOWNORMAL`/
  `SHOWDEFAULT`, também maximiza (só maximiza; janela visível nunca é movida). Medido: Paint maximizado.
