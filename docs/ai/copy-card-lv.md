# Cartão de cópia (lv) (`copy-card-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/copy-card/copy-card-lv.wh.cpp` (1858 linhas) · versão 1.2.1 · roda em `explorer.exe` · x86-64
- **O que faz:** As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho; depois de apagar, mover ou renomear, um aviso de desfazer
- **Configurações** (2): `enabled`, `undoToast`
- **Ganchos e escutas** (9):
  - 841: `WindhawkUtils::SetFunctionHook(reinterpret_cast<SetOperationFlags_t>(vt[5]), SetOperationFlags_Hook,`
  - 842: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItem_t>(vt[12]), RenameItem_Hook, &RenameItem_`
  - 843: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItems_t>(vt[13]), RenameItems_Hook, &RenameIte`
  - 844: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItem_t>(vt[14]), MoveItem_Hook, &MoveItem_Origin`
  - 845: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItems_t>(vt[15]), MoveItems_Hook, &MoveItems_Ori`
  - 846: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItem_t>(vt[18]), DeleteItem_Hook, &DeleteItem_`
  - 847: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItems_t>(vt[19]), DeleteItems_Hook, &DeleteIte`
  - 848: `WindhawkUtils::SetFunctionHook(reinterpret_cast<PerformOperations_t>(vt[21]), PerformOperations_Hook`
  - 1821: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (71 funções): 82 LvHandlerFailed · 109 LvThreadJob · 115 LvThreadStart · 131 LvThread · 144 capture · 145 directx · 146 direct3d11 · 159 LoadSettings · 189 LvFrameMeter · 286 IGraphicsCaptureItemInterop · 290 IDirect3DDxgiInterfaceAccess · 296 Gfx · 310 FamilyExists · 321 EnsureGfx · 373 Rgba · 378 LvThemeValue · 386 ThemeGlass · 391 RefreshTheme · 404 Capture · 426 RequestBorderless · 451 LvGlassJoinAccess · 458 OnFrame · 496 StopCapture · 521 StartCapture · 588 NowMs · 599 SinceMs · 610 EaseInOut · 617 Ease · 628 TargetBitmap · 637 Present · 664 OpInfo · 680 UndoNote · 688 UndoToast · 696 CountItems · 710 DisplayName · 718 Note · 745 SetOperationFlags_Hook · 752 RenameItem_Hook · 757 RenameItems_Hook · 762 MoveItem_Hook · 768 MoveItems_Hook · 773 DeleteItem_Hook · 778 DeleteItems_Hook · 784 IsFolderWindow · 791 PerformOperations_Hook · 835 HookFileOperation · 863 Watched · 872 Command · 882 SetCloak · 910 Name · 918 Id · 926 Invoke · 932 Trim · 941 KnownId · 955 ReaderThread · 1124 Phase · 1129 Section · 1140 Card · 1165 Glass · 1167 SectionRect · 1173 ButtonRect · 1180 BarRect · 1187 DrawShadowAndVeil · 1238 RenderContent · 1311 RenderBack · 1344 RenderFill · 1362 AnimateBar · 1376 ReleaseVisuals · 1384 BuildVisuals · 1502 CurrentOpacity · 1508 AnimateOpacity · 1520 PlaceWindow · 1536 SetWaitable · 1543 OnUpdate · 1624 HitButton · 1636 CardWndProc · 1721 UiThread · 1775 Watch · 1793 CreateWindowExW_Hook · 1804 FindCopyWindows · 1815 Wh_ModInit · 1826 Wh_ModAfterInit · 1831 Wh_ModUninit · 1856 Wh_ModSettingsChanged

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
- **1.2 (20/12): aviso de desfazer (ideia 13).** Depois de apagar (para a Lixeira), mover ou renomear no
  Explorador, o cartão mostra por 4 s uma seção "Movido para a Lixeira" / "N itens movidos para X" /
  "Renomeado para X", com o botão Desfazer (glifo E7A7) e a dica "Ctrl+Z na pasta ou o botão desfaz".
  - **Como detecta:** ganchos na tabela do `IFileOperation` (um objeto criado uma vez numa linha STA própria
    no `Wh_ModInit`; todos os objetos usam a mesma tabela): `SetOperationFlags` (5), `RenameItem(s)` (12/13),
    `MoveItem(s)` (14/15), `DeleteItem(s)` (18/19), `PerformOperations` (21). O tipo e os itens ficam por
    objeto; depois de um `PerformOperations` que deu certo, sem nada abortado e com `FOF_ALLOWUNDO`
    (Shift+Delete tira: sem aviso), posta `WM_CC_UPDATE`. Copiar não mostra aviso; mistura de tipos também não.
  - **Desfazer:** a janela da frente na hora da operação (pasta `CabinetWClass` ou área de trabalho) volta para
    a frente e recebe Ctrl+Z por `SendInput` (o desfazer do próprio Explorer). Sem pasta conhecida, o aviso
    fica sem botão.
  - O aviso é a última seção do cartão (as cópias em andamento vêm antes, até 2); temporizador `undoTimer`
    acorda a linha quando os 4 s acabam.
  - **Testado:** Delete de verdade num arquivo de teste numa pasta aberta pelo teste → log `PerformOperations
    tipo=1 itens=1 flags=00000040`, cartão visível, clique real no botão → o arquivo voltou. Mover e renomear
    pelo mesmo caminho, não testados na tela. Armadilha do teste: há um segundo Explorer (de fábrica) com a
    sua própria janela `CopyCardLv` escondida; `FindWindow` pode achar essa.
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
