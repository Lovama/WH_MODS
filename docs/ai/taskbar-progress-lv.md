# Barra de downloads (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (2073 linhas) · versão 1.3 · roda em `explorer.exe` · x86-64
- **O que faz:** Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 2022: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 2024: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (74 funções): 65 LvFullScreen · 81 LvOnlyOne · 105 LvHandlerFailed · 132 LvThreadJob · 138 LvThreadStart · 154 LvThread · 205 capture · 206 directx · 207 direct3d11 · 213 ProgressSlot · 220 ProgressTable · 226 Job · 256 PidAlive · 265 ClaimSlot · 296 ReleaseSlot · 301 Copy · 307 Remaining · 318 Visible · 328 Publish · 384 JobFor · 392 OnState · 424 OnValue · 446 SetProgressValue_Hook · 452 SetProgressState_Hook · 459 ScanDownloads · 495 FormatSpeed · 508 WatchThread · 563 FindMethods · 582 LoadSettings · 621 IGraphicsCaptureItemInterop · 625 IDirect3DDxgiInterfaceAccess · 631 Gfx · 649 LvGfxNew · 654 FamilyExists · 665 EnsureGfx · 718 Rgba · 723 LvThemeValue · 731 ThemeGlass · 736 RefreshTheme · 750 LvGlassArea · 755 Capture · 783 LvGlassUse · 808 RequestBorderless · 838 LvGlassScreen · 851 LvGlassWatchScreen · 881 LvGlassJoinAccess · 895 LvLook · 897 LvGlassLook · 931 LvGlassProbe · 965 LvGlassDiffers · 988 OnFrame · 1035 StopCapture · 1062 StartCapture · 1148 LvGlassFrame · 1167 NowMs · 1178 SinceMs · 1189 EaseInOut · 1196 Ease · 1207 TargetBitmap · 1216 Present · 1232 Phase · 1236 BarJob · 1246 IconPixels · 1251 Bar · 1281 SetBarStage · 1288 SetBarPoll · 1298 ReadBarJob · 1368 JobIcon · 1423 Glass · 1426 JobLines · 1437 DrawTextIn · 1458 RenderChrome · 1565 RenderHover · 1582 RenderBack · 1616 ReleaseVisuals · 1626 BuildVisuals · 1714 CurrentOpacity · 1721 AnimateOpacity · 1732 TaskbarMonitor · 1739 PlaceWindow · 1753 JobKey · 1761 Show · 1790 Close · 1802 Poll · 1827 OnBarTimer · 1843 OpenJob · 1878 InCard · 1885 BarWndProc · 1936 BarThread · 1998 Wh_ModInit · 2040 Wh_ModUninit · 2069 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 66 (Progresso do conversor — Barra de downlo), 117 (Barra de downloads — a mesma tabela do c), 267 (Quem é o único — vários `explorer.exe` () · `docs/TESTES.md`: 119 (Barra de downloads flutuante (taskbar-pr) · `docs/TESTES-antigos.md`: 378 (Progresso na ilha 1.0 e capa ampliada (2) · `docs/HISTORICO.md`: 171 (Grupo F: Media Island — pronto)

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
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
- **1.3 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - **Dorme sem tarefa:** a barra lia a tabela 5 vezes por segundo para sempre, e a linha de vigia acordava 1 vez por
    segundo em cada navegador. Agora as duas dormem até o evento `Local\lv-convert-progress-changed` (quem escreve na
    tabela avisa: este mod e o conversor); por garantia a barra confere a cada 3 s (`kIdleMs`).
  - Só um Explorer mostra a barra (`LvOnlyOne`, `Local\lv-taskbar-progress-bar`). Tela cheia pela peça `lv-tela-cheia`.
