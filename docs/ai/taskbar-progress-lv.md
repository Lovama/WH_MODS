# Barra de downloads (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (1743 linhas) · versão 1.2.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 1698: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 1700: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (63 funções): 63 LvHandlerFailed · 90 LvThreadJob · 96 LvThreadStart · 112 LvThread · 161 capture · 162 directx · 163 direct3d11 · 169 ProgressSlot · 176 ProgressTable · 182 Job · 210 PidAlive · 219 ClaimSlot · 250 ReleaseSlot · 255 Copy · 261 Remaining · 272 Visible · 282 Publish · 337 JobFor · 344 OnState · 376 OnValue · 398 SetProgressValue_Hook · 404 SetProgressState_Hook · 411 ScanDownloads · 447 FormatSpeed · 460 WatchThread · 504 FindMethods · 523 LoadSettings · 558 IGraphicsCaptureItemInterop · 562 IDirect3DDxgiInterfaceAccess · 568 Gfx · 582 FamilyExists · 593 EnsureGfx · 645 Rgba · 650 LvThemeValue · 658 ThemeGlass · 663 RefreshTheme · 676 Capture · 697 RequestBorderless · 720 OnFrame · 758 StopCapture · 783 StartCapture · 850 NowMs · 861 SinceMs · 872 EaseInOut · 879 Ease · 890 TargetBitmap · 899 Present · 915 Phase · 919 BarJob · 929 IconPixels · 934 Bar · 963 SetBarStage · 971 ReadBarJob · 1041 JobIcon · 1096 Glass · 1099 JobLines · 1110 DrawTextIn · 1131 RenderChrome · 1238 RenderHover · 1255 RenderBack · 1288 ReleaseVisuals · 1298 BuildVisuals · 1386 CurrentOpacity · 1393 AnimateOpacity · 1404 TaskbarMonitor · 1411 PlaceWindow · 1426 FullScreenBusy · 1432 JobKey · 1440 Show · 1468 Close · 1480 Poll · 1503 OnBarTimer · 1519 OpenJob · 1554 InCard · 1561 BarWndProc · 1614 BarThread · 1674 Wh_ModInit · 1714 Wh_ModUninit · 1739 Wh_ModSettingsChanged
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
- **1.2.1 (19/12):** o Opera põe o botão em `TBPF_ERROR` ao chegar a 100% (é o "terminou" dele); a barra
  mostrava "Falhou". Erro com progresso ≥ 99% agora é "Pronto", e um valor de 100% depois do fim não
  desfaz o "Pronto". Falha de verdade (erro no meio) continua "Falhou".
