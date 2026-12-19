# Barra de downloads (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (1737 linhas) · versão 1.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 1692: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 1694: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (63 funções): 63 LvHandlerFailed · 90 LvThreadJob · 96 LvThreadStart · 112 LvThread · 161 capture · 162 directx · 163 direct3d11 · 169 ProgressSlot · 176 ProgressTable · 182 Job · 210 PidAlive · 219 ClaimSlot · 250 ReleaseSlot · 255 Copy · 261 Remaining · 272 Visible · 282 Publish · 337 JobFor · 344 OnState · 370 OnValue · 392 SetProgressValue_Hook · 398 SetProgressState_Hook · 405 ScanDownloads · 441 FormatSpeed · 454 WatchThread · 498 FindMethods · 517 LoadSettings · 552 IGraphicsCaptureItemInterop · 556 IDirect3DDxgiInterfaceAccess · 562 Gfx · 576 FamilyExists · 587 EnsureGfx · 639 Rgba · 644 LvThemeValue · 652 ThemeGlass · 657 RefreshTheme · 670 Capture · 691 RequestBorderless · 714 OnFrame · 752 StopCapture · 777 StartCapture · 844 NowMs · 855 SinceMs · 866 EaseInOut · 873 Ease · 884 TargetBitmap · 893 Present · 909 Phase · 913 BarJob · 923 IconPixels · 928 Bar · 957 SetBarStage · 965 ReadBarJob · 1035 JobIcon · 1090 Glass · 1093 JobLines · 1104 DrawTextIn · 1125 RenderChrome · 1232 RenderHover · 1249 RenderBack · 1282 ReleaseVisuals · 1292 BuildVisuals · 1380 CurrentOpacity · 1387 AnimateOpacity · 1398 TaskbarMonitor · 1405 PlaceWindow · 1420 FullScreenBusy · 1426 JobKey · 1434 Show · 1462 Close · 1474 Poll · 1497 OnBarTimer · 1513 OpenJob · 1548 InCard · 1555 BarWndProc · 1608 BarThread · 1668 Wh_ModInit · 1708 Wh_ModUninit · 1733 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 63 (Progresso do conversor — Barra de downlo), 114 (Barra de downloads — a mesma tabela do c) · `docs/TESTES.md`: 375 (Progresso na ilha 1.0 e capa ampliada (2), 574 (Barra de downloads flutuante (taskbar-pr) · `docs/HISTORICO.md`: 159 (Grupo F: Media Island — pronto)

<!-- /auto -->

## Notas

- **Como pega o progresso:** cria um TaskbarList pelo `DllGetClassObject` do ExplorerFrame e engancha `SetProgressValue`/`SetProgressState` (posições 9 e 10 da tabela de métodos). Roda no Explorer e nos navegadores (chrome, msedge, firefox, brave, opera, vivaldi), mas não nos processos filhos deles.
- Publica na tabela `Local\lv-convert-progress` (o contrato que a [Media Island](island-media-controls-lv.md) já lê): "Copiando arquivos" (OperationStatusWindow) ou "Baixando · <navegador>".
- **Falta:** o dono ver um download de verdade (com o Opera reaberto) e a barra flutuante.

- **1.1 (19/12):** nome e velocidade do download pelo arquivo parcial mais novo na pasta Downloads
  (`.crdownload`, `.opdownload`, `.part`, `.partial`; "Unconfirmed …" ainda sem nome), medido a cada 1 s
  na linha de vigia (média móvel). Download que termina acima de 90% mostra "Pronto" por 4 s; erro
  mostra "Falhou" por 6 s e some (o "Erro · 100%" do Opera ficava preso para sempre). Pausado continua.
  Downloads em outra pasta ficam sem nome e sem velocidade (aparece o nome do app).
  Armadilha: o Windhawk não recarrega o mod num navegador já aberto; vale depois de reabrir o navegador.
- **1.2 (19/12), Barra de downloads:** o dono não gostou do contador dentro da ilha e pediu uma coisa
  separada, "flutuando acima" da barra, **sem janela expandida**. Uma pílula de vidro ao vivo (a peça
  `lv-vidro`, molde do Avisos de vidro) de 240×40, 12 px acima da barra de tarefas e 12 px da borda
  direita, só no `explorer.exe` (linha `BarThread`). Lê a tabela a cada 200 ms (dados; a animação é do
  DWM): a linha que mudou por último, "+N" com outras. Layout: ícone do programa (pelo pid,
  `IShellItemImageFactory`) | porcentagem 14 px | divisória | velocidade / "faltam X". Pronto = ✓ na cor do
  Tema, falhou = ícone de erro. Entra e sai com fade e deslize de 8 px (`Ease`, 200/240 ms). Hover
  instantâneo. Esquerdo: a pasta Downloads com o arquivo selecionado (pronto: abre o arquivo); do meio:
  esconde até a tabela esvaziar; direito: nada. Não aparece com jogo/apresentação em tela cheia
  (`SHQueryUserNotificationState`). Conversões do lv-convert também aparecem aqui (a ilha ficou só com
  música). Nome do mod mudou para "Barra de downloads (lv)"; o id continua `taskbar-progress-lv`.
  Teste: `python tools/test/ilha-contador.py 3` (a janela `LvDownloadBar` fica visível e some no fim; o
  vidro não sai em fotos, `WDA_EXCLUDEFROMCAPTURE`).
