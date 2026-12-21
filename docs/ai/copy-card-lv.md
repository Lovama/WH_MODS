# Cartão de cópia (lv) (`copy-card-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/copy-card/copy-card-lv.wh.cpp` (2149 linhas) · versão 1.3 · roda em `explorer.exe` · x86-64
- **O que faz:** As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho; depois de apagar, mover ou renomear, um aviso de desfazer
- **Configurações** (2): `enabled`, `undoToast`
- **Ganchos e escutas** (9):
  - 1091: `WindhawkUtils::SetFunctionHook(reinterpret_cast<SetOperationFlags_t>(vt[5]), SetOperationFlags_Hook,`
  - 1092: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItem_t>(vt[12]), RenameItem_Hook, &RenameItem_`
  - 1093: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItems_t>(vt[13]), RenameItems_Hook, &RenameIte`
  - 1094: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItem_t>(vt[14]), MoveItem_Hook, &MoveItem_Origin`
  - 1095: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItems_t>(vt[15]), MoveItems_Hook, &MoveItems_Ori`
  - 1096: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItem_t>(vt[18]), DeleteItem_Hook, &DeleteItem_`
  - 1097: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItems_t>(vt[19]), DeleteItems_Hook, &DeleteIte`
  - 1098: `WindhawkUtils::SetFunctionHook(reinterpret_cast<PerformOperations_t>(vt[21]), PerformOperations_Hook`
  - 2110: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (80 funções): 84 LvHandlerFailed · 111 LvThreadJob · 117 LvThreadStart · 133 LvThread · 146 capture · 147 directx · 148 direct3d11 · 161 LoadSettings · 190 LvFrameMeter · 290 IGraphicsCaptureItemInterop · 294 IDirect3DDxgiInterfaceAccess · 300 Gfx · 318 LvGfxNew · 323 FamilyExists · 334 EnsureGfx · 387 Rgba · 392 LvThemeValue · 400 ThemeGlass · 405 RefreshTheme · 419 LvGlassArea · 424 Capture · 452 LvGlassUse · 477 RequestBorderless · 507 LvGlassScreen · 520 LvGlassWatchScreen · 550 LvGlassJoinAccess · 564 LvLook · 566 LvGlassLook · 600 LvGlassProbe · 634 LvGlassDiffers · 657 OnFrame · 704 StopCapture · 731 StartCapture · 817 LvGlassFrame · 836 NowMs · 847 SinceMs · 858 EaseInOut · 865 Ease · 876 TargetBitmap · 885 Present · 912 OpInfo · 929 UndoNote · 937 UndoToast · 945 CountItems · 959 DisplayName · 967 Note · 994 SetOperationFlags_Hook · 1002 RenameItem_Hook · 1007 RenameItems_Hook · 1012 MoveItem_Hook · 1018 MoveItems_Hook · 1023 DeleteItem_Hook · 1028 DeleteItems_Hook · 1034 IsFolderWindow · 1041 PerformOperations_Hook · 1085 HookFileOperation · 1113 Watched · 1122 Command · 1132 SetCloak · 1162 Name · 1170 Id · 1178 Invoke · 1184 Trim · 1193 KnownId · 1207 ReaderThread · 1402 Phase · 1407 Section · 1418 Card · 1443 Glass · 1445 SectionRect · 1451 ButtonRect · 1458 BarRect · 1465 DrawShadowAndVeil · 1516 RenderContent · 1589 RenderBack · 1623 RenderFill · 1641 AnimateBar · 1655 ReleaseVisuals · 1664 BuildVisuals · 1782 CurrentOpacity · 1788 AnimateOpacity · 1800 PlaceWindow · 1816 SetWaitable · 1823 OnUpdate · 1905 HitButton · 1917 CardWndProc · 2000 UiThread · 2055 CopyWindowProc · 2063 Watch · 2082 CreateWindowExW_Hook · 2093 FindCopyWindows · 2104 Wh_ModInit · 2115 Wh_ModAfterInit · 2120 Wh_ModUninit · 2147 Wh_ModSettingsChanged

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
- **1.3 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - **Leitura eterna (PROBLEMAS P-023):** o Explorer guarda a janela da cópia escondida depois que ela acaba, e o mod a lia
    4 vezes por segundo para sempre (~820 despertares/s, ~2% de um núcleo, sem nada copiando). Agora só lê a janela
    visível; `CopyWindowProc` (subclasse) acorda a linha quando ela aparece, some ou fecha. Cada leitura é uma chamada só
    (`FindAllBuildCache`), não duas por elemento (~80).
  - **"Desfazer":** com um segundo aviso logo depois do primeiro, o temporizador se perdia e o aviso não sumia
    (`fresh.undoTimer`). Falta ver na tela dois avisos seguidos (TESTES).
