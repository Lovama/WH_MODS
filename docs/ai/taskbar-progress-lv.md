# Barra de downloads (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (2143 linhas) · versão 1.4.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 2092: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 2094: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (77 funções): 67 LvFullScreen · 83 LvOnlyOne · 107 LvHandlerFailed · 134 LvThreadJob · 140 LvThreadStart · 156 LvThread · 207 capture · 208 directx · 209 direct3d11 · 215 ProgressSlot · 222 ProgressTable · 228 Job · 258 PidAlive · 267 ClaimSlot · 298 ReleaseSlot · 303 Copy · 309 Remaining · 320 Visible · 330 Publish · 386 JobFor · 394 OnState · 426 OnValue · 448 SetProgressValue_Hook · 454 SetProgressState_Hook · 461 ScanDownloads · 497 FormatSpeed · 510 WatchThread · 565 FindMethods · 584 LoadSettings · 623 IGraphicsCaptureItemInterop · 627 IDirect3DDxgiInterfaceAccess · 633 Gfx · 651 LvGfxNew · 656 FamilyExists · 667 EnsureGfx · 720 Rgba · 725 LvThemeValue · 733 ThemeGlass · 738 RefreshTheme · 752 LvGlassArea · 757 Capture · 785 LvGlassUse · 810 RequestBorderless · 840 LvGlassScreen · 853 LvGlassWatchScreen · 883 LvGlassJoinAccess · 897 LvLook · 899 LvGlassLook · 933 LvGlassProbe · 967 LvGlassDiffers · 990 OnFrame · 1037 StopCapture · 1064 StartCapture · 1150 LvGlassFrame · 1169 NowMs · 1180 SinceMs · 1191 EaseInOut · 1198 Ease · 1209 TargetBitmap · 1218 Present · 1234 Phase · 1238 BarJob · 1248 IconPixels · 1253 Bar · 1285 SetBarStage · 1292 SetBarPoll · 1302 CopyCard · 1314 TellFinished · 1319 Track · 1326 Follow · 1343 ReadBarJob · 1421 JobIcon · 1476 Glass · 1479 JobLines · 1490 DrawTextIn · 1511 RenderChrome · 1618 RenderHover · 1635 RenderBack · 1669 ReleaseVisuals · 1679 BuildVisuals · 1767 CurrentOpacity · 1774 AnimateOpacity · 1785 TaskbarMonitor · 1792 PlaceWindow · 1810 JobKey · 1818 Show · 1847 Close · 1859 Poll · 1891 OnBarTimer · 1907 OpenJob · 1942 InCard · 1949 BarWndProc · 2000 BarThread · 2068 Wh_ModInit · 2110 Wh_ModUninit · 2139 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 66 (Progresso do conversor — Barra de downlo), 118 (Barra de downloads — a mesma tabela do c), 268 (Quem é o único — vários `explorer.exe` () · `docs/TESTES.md`: 181 (Barra de downloads flutuante (taskbar-pr) · `docs/TESTES-antigos.md`: 378 (Progresso na ilha 1.0 e capa ampliada (2) · `docs/HISTORICO.md`: 171 (Grupo F: Media Island — pronto)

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
- **1.4 (22/12): sem a segunda janelinha na cópia (P-034).** Com o Cartão de cópia ligado, as cópias do Explorer ficam só nele;
  downloads e conversões continuam na pílula, que sobe para cima do cartão quando os dois aparecem (medido: 952 → 768). Com o
  Cartão de cópia desligado, a pílula volta a mostrar cópias. Também avisa o Som da partida quando algo termina
  (`WM_APP+0x701`, ver CONEXOES "Som ao terminar").
- **1.4.1 (23/12): devolve a placa de vídeo ao ser desligado ou trocado (P-047).** Faltava aqui o `Commit` depois de soltar os visuais: cada versão nova
  deixava uma placa viva no Explorer até ele reiniciar. Se algo ainda a segura, ela fica de propósito (P-048). Medido: 210 linhas do driver antes e
  depois de instalar.
