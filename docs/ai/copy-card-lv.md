# Cartão de cópia (lv) (`copy-card-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/copy-card/copy-card-lv.wh.cpp` (2242 linhas) · versão 1.4.3 · roda em `explorer.exe` · x86-64
- **O que faz:** As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho; depois de apagar, mover ou renomear, um aviso de desfazer
- **Configurações** (2): `enabled`, `undoToast`
- **Ganchos e escutas** (9):
  - 1144: `WindhawkUtils::SetFunctionHook(reinterpret_cast<SetOperationFlags_t>(vt[5]), SetOperationFlags_Hook,`
  - 1145: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItem_t>(vt[12]), RenameItem_Hook, &RenameItem_`
  - 1146: `WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItems_t>(vt[13]), RenameItems_Hook, &RenameIte`
  - 1147: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItem_t>(vt[14]), MoveItem_Hook, &MoveItem_Origin`
  - 1148: `WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItems_t>(vt[15]), MoveItems_Hook, &MoveItems_Ori`
  - 1149: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItem_t>(vt[18]), DeleteItem_Hook, &DeleteItem_`
  - 1150: `WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItems_t>(vt[19]), DeleteItems_Hook, &DeleteIte`
  - 1151: `WindhawkUtils::SetFunctionHook(reinterpret_cast<PerformOperations_t>(vt[21]), PerformOperations_Hook`
  - 2202: `WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);`
- **Mapa** (81 funções): 84 LvHandlerFailed · 111 LvThreadJob · 117 LvThreadStart · 133 LvThread · 146 capture · 147 directx · 148 direct3d11 · 161 LoadSettings · 191 LvFrameMeter · 291 IGraphicsCaptureItemInterop · 295 IDirect3DDxgiInterfaceAccess · 301 Gfx · 319 LvGfxNew · 324 FamilyExists · 335 EnsureGfx · 388 Rgba · 393 LvThemeValue · 401 ThemeGlass · 406 RefreshTheme · 420 LvGlassArea · 425 Capture · 453 LvGlassUse · 478 RequestBorderless · 508 LvGlassScreen · 521 LvGlassWatchScreen · 551 LvGlassJoinAccess · 565 LvLook · 567 LvGlassLook · 601 LvGlassProbe · 635 LvGlassDiffers · 658 OnFrame · 705 StopCapture · 732 StartCapture · 818 LvGlassFrame · 837 NowMs · 848 SinceMs · 859 EaseInOut · 866 Ease · 877 TargetBitmap · 886 Present · 913 OpInfo · 930 UndoNote · 938 UndoToast · 946 CountItems · 960 DisplayName · 968 Note · 995 SetOperationFlags_Hook · 1003 RenameItem_Hook · 1008 RenameItems_Hook · 1013 MoveItem_Hook · 1019 MoveItems_Hook · 1024 DeleteItem_Hook · 1029 DeleteItems_Hook · 1035 IsFolderWindow · 1043 GoneSink · 1082 PerformOperations_Hook · 1138 HookFileOperation · 1166 Watched · 1175 Command · 1187 SetCloak · 1217 Name · 1225 Id · 1233 Invoke · 1239 Trim · 1248 KnownId · 1262 ReaderThread · 1465 Phase · 1470 Section · 1481 Card · 1506 Glass · 1508 SectionRect · 1514 ButtonRect · 1521 BarRect · 1528 DrawShadowAndVeil · 1579 RenderContent · 1652 RenderBack · 1686 RenderFill · 1704 AnimateBar · 1718 ReleaseVisuals · 1727 BuildVisuals · 1845 CurrentOpacity · 1851 AnimateOpacity · 1863 PlaceWindow · 1881 TellDownloadsBar · 1891 SetWaitable · 1898 OnUpdate · 1982 HitButton · 1994 CardWndProc · 2085 UiThread · 2147 CopyWindowProc · 2155 Watch · 2174 CreateWindowExW_Hook · 2185 FindCopyWindows · 2196 Wh_ModInit · 2207 Wh_ModAfterInit · 2212 Wh_ModUninit · 2239 Wh_ModSettingsChanged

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
- **1.4 (22/12): quem mostra a cópia é só este cartão (P-034).** A janela do cartão (classe `CopyCardLv`) diz por duas
  propriedades que cuida das cópias (`LvCopyCard`) e onde é o topo dela quando está à vista (`LvCopyCardTop`); a Barra de
  downloads lê as duas e não repete a cópia na pílula. Teste: `python tools/test/pilula.py`.
- **1.4.1 (23/12): devolve a placa de vídeo ao ser desligado ou trocado (P-047).** Faltava aqui o `Commit` depois de soltar os visuais: cada versão nova
  deixava uma placa viva no Explorer até ele reiniciar. Se algo ainda a segura, ela fica de propósito (P-048). Medido: 210 linhas do driver antes e
  depois de instalar.
- **1.4.2 (23/12): três cuidados, achados na revisão geral (P-060).** Apagar num pendrive ou numa pasta de rede (sem Lixeira) dizia "Movido para a Lixeira": um
  `IFileOperationProgressSink` (`GoneSink`) conta o que foi apagado de vez, e aí não há aviso. Pausar e Cancelar levam o título da cópia, não só o
  número da linha: se outra terminar no mesmo instante, nada da errada é tocado. O Desfazer só manda o Ctrl+Z se a pasta veio mesmo para a frente.
- **1.4.3 (23/12): o botão Desfazer funciona com outra janela na frente (P-070).** Ele trazia a pasta para a frente e mandava Ctrl+Z, mas o foco volta para a
  moldura da janela, não para a lista, e nada acontecia; a conferência posta na 1.4.2 ainda desistia cedo demais. Agora o comando de desfazer do próprio
  Explorador (0x701B) vai direto para a lista da aba da frente, sem teclas. O `GoneSink` saiu da pilha: tem contagem de referências, e se o Windows o guardar
  além da operação nada cai. Teste: `python tools/test/desfazer.py` (com a pasta na frente, com outra janela na frente, e sem Lixeira): tudo OK.
