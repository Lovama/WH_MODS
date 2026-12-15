# Cartão de cópia (lv) (`copy-card-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/copy-card/copy-card-lv.wh.cpp` (1594 linhas) · versão 1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho
- **Configurações** (1): `enabled`
- **Ganchos e escutas** (1):
  - 1559: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (57 funções): 75 LvHandlerFailed · 102 LvThreadJob · 108 LvThreadStart · 124 LvThread · 137 capture · 138 directx · 139 direct3d11 · 148 LoadSettings · 177 LvFrameMeter · 274 IGraphicsCaptureItemInterop · 278 IDirect3DDxgiInterfaceAccess · 284 Gfx · 298 FamilyExists · 309 EnsureGfx · 361 Rgba · 366 LvThemeValue · 374 ThemeGlass · 379 RefreshTheme · 392 Capture · 413 RequestBorderless · 436 OnFrame · 474 StopCapture · 499 StartCapture · 566 NowMs · 577 SinceMs · 588 EaseInOut · 595 Ease · 606 TargetBitmap · 615 Present · 642 OpInfo · 648 Watched · 657 Command · 667 SetCloak · 695 Name · 703 Id · 711 Invoke · 717 Trim · 726 KnownId · 740 ReaderThread · 909 Phase · 914 Section · 925 Card · 949 Glass · 951 SectionRect · 957 ButtonRect · 964 BarRect · 971 DrawShadowAndVeil · 1022 RenderContent · 1083 RenderBack · 1116 RenderFill · 1134 AnimateBar · 1148 ReleaseVisuals · 1156 BuildVisuals · 1274 CurrentOpacity · 1280 AnimateOpacity · 1292 PlaceWindow · 1308 SetWaitable · 1315 OnUpdate · 1387 HitButton · 1397 CardWndProc · 1462 UiThread · 1513 Watch · 1531 CreateWindowExW_Hook · 1542 FindCopyWindows · 1553 Wh_ModInit · 1563 Wh_ModAfterInit · 1568 Wh_ModUninit · 1592 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Por que existe:** ideia 12 (14/12). Decisão do dono: "Cartão por cima do Windows": o
  Windows continua copiando (Ctrl+Z na pasta, conflitos, progresso na barra), o mod só troca a
  janela de progresso por um cartão de vidro ao vivo no canto, acima da barra, com velocidade,
  tempo que falta, pausar e cancelar. O progresso na ilha continua vindo do
  [taskbar-progress-lv](taskbar-progress-lv.md) (`SetProgressValue`), que não depende da janela.
- **Como lê a janela:** o Windows 11 não usa mais `IOperationsProgressDialog` (testado com um
  gancho na tabela: nenhuma chamada). A janela `OperationStatusWindow` é lida por UI Automation
  numa linha própria ("Cópia: leitura", 4 vezes por segundo enquanto há cópia): um bloco
  `eltTile<N>` por operação, com `eltStartText`/`eltFirstLocation`/`eltMiddleText`/
  `eltSecondLocation` (título), `eltSummary` ("41% concluído"), `eltRateChart_New` (nome traz
  "Velocidade: 46,9 MB por segundo"), `eltItemName`, `eltTimeRemaining`, `eltItemsRemaining`,
  `eltPauseButton`/`eltCancelButton` (InvokePattern). Os detalhes só existem na vista "Mais
  detalhes": o mod aperta esse botão uma vez se a janela estiver na vista curta.
- **Esconder sem `DWMWA_CLOAK`:** com a janela "cloaked" o DirectUI não monta o conteúdo (a
  automação só vê a moldura). Por isso ela fica mostrada, com `WS_EX_LAYERED` alfa 0,
  `WS_EX_TRANSPARENT` e `WS_EX_TOOLWINDOW` (fora da barra e do Alt+Tab); o estilo original fica na
  propriedade `LvCopyCardEx` e volta ao mostrar.
- **Quando o Windows pergunta algo** (conflito, permissão, erro) aparece um `elt…` que o mod não
  conhece: a janela dele volta sozinha e sai do cartão. O botão ↗ do cartão faz o mesmo.
- **Pausado:** o `eltSummary` não traz número; o cartão mantém a última % e pinta a barra de
  amarelo.
- **Teste:** cópia de 3000 arquivos (200 KB) pelo `Shell.Application.CopyHere` no `pwsh` com um
  build de teste que inclui `pwsh.exe` e sem `WDA_EXCLUDEFROMCAPTURE` (foto por `ImageGrab`);
  pausar, continuar, cancelar e mostrar a janela testados por `WM_LBUTTONUP` na janela do cartão.
  O dono testa no Explorer de verdade.
- **Armadilha (1.1):** a linha de leitura chamava a janela de cópia (UI Automation e
  `ShowWindow`, que esperam a linha da janela) segurando `g_dataMutex`, que a linha da janela
  também pega no `Watch` ao criar outra janela de cópia: as duas podiam esperar para sempre.
  Nenhuma chamada à janela com a trava presa.
- **Vidro compartilhado (15/12):** o núcleo de vidro (D3D11/D2D/DComp, captura WGC, `OnFrame`,
  `Ease`, `Present`) vem da peça `shared/lv-vidro.h`, igual nos 4 mods de vidro novos. Corrigir lá
  (`tools/shared.py` copia); o mod só define antes os nomes e `kLvCaptureWithFrame`.
- **Quadros (15/12):** peça `shared/lv-quadros.h`; cada aparição grava uma linha em
  `%LOCALAPPDATA%\lv-quadros.log` (o `verify.sh` mostra a última).
