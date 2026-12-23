# Conversor e ferramentas (`lv-convert`, `lv-stage.dll`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **`converter/lv-convert.cpp`** (5894 linhas, 194 funções): 127 LvThemeValue · 2270 RunTar · 3654 RunLoop · 4251 RunOptions · 5313 RunStage
- **`converter/tools/archive.inc`** (395 linhas, 6 funções): 9 ArcLib · 113 ArcError · 123 AlreadyPacked · 133 ArcItem · 141 ArcCollect · 175 ArcZip · 269 ArcInside · 292 ArcUnzip
- **`converter/tools/clip.inc`** (745 linhas, 41 funções): 15 ClipItem · 22 ClipUtf8 · 30 ClipWide · 38 ClipRead · 54 ClipWrite · 69 ClipLock · 82 ClipSplit · 93 ClipLoad · 132 ClipSave · 140 ClipExt · 142 ClipStamp · 149 ClipThumbJob · 157 ClipThumbThread · 193 ClipUi · 709 ClipPasteInto · 729 RunClip
- **`converter/tools/dupes.inc`** (837 linhas, 30 funções): 11 DupFile · 18 DupScan · 31 HashFile · 53 IsSimilarImage · 62 ListDupFiles · 123 DupWorker · 222 WicSourceTransform · 234 PhotoHash · 296 SimilarWorker · 399 DupLine · 406 DupView · 420 DupesUi · 822 RunDupes
- **`converter/tools/locks.inc`** (968 linhas, 39 funções): 11 LockFound · 21 LockShared · 35 CollectFiles · 70 ProcessPath · 81 IsDriveRoot · 86 DriveText · 95 DosPath · 109 VetoFromLog · 149 SysHandle · 159 SysHandles · 165 PathAsker · 192 HandleCache · 202 ScanHandles · 291 Narrow · 296 Widen · 304 HandleHelper · 326 HandleFeed · 399 FileDescription · 412 DiskPoller · 537 CloseFolderWindowsOn · 570 LockPoller · 655 LockRow · 667 CloseWindowsOf · 687 LocksUi · 959 RunLocks
- **`converter/tools/mark.inc`** (330 linhas, 21 funções): 9 MarkLoad · 16 MarkUi · 270 LoadMarkSettings · 287 SaveMarkSettings · 301 RunMark
- **`converter/tools/media.inc`** (1030 linhas, 37 funções): 9 MediaInfo · 22 ProbeMedia · 62 MakeVideoManager · 82 AskUpright · 105 OpenFrameReader · 127 CopyFrame · 149 Seek · 158 MakeTimer · 159 SleepUntil · 184 AudioOut · 335 VideoFeed · 377 VideoFeedThread · 544 ThumbFeed · 573 ThumbFeedThread · 645 NRect · 651 TurnRect · 656 UnturnRect · 659 AudioPeaks · 711 TrimEdit · 726 EditText · 737 ParseEdit · 781 CropPixels · 793 GpuCrop · 883 CpuCropNv12 · 924 CroppedType · 941 FrameStamp · 950 SaveFramePng
- **`converter/tools/organize.inc`** (249 linhas, 12 funções): 7 OrgCategory · 27 OrgGroup · 33 OrganizeUi · 237 RunOrganize
- **`converter/tools/peek.inc`** (1330 linhas, 33 funções): 17 PeekKind · 19 PeekEntry · 26 PeekLoad · 53 ZipU16 · 54 ZipU32 · 55 ZipU64 · 58 ArchiveName · 70 ReadZipListing · 151 StartPiped · 184 ReadTarListing · 246 FinishEntries · 305 PeekLoader · 497 PeekFile · 531 PeekSession · 551 PeekMedia · 553 PeekPosition · 560 PeekPlaying · 565 ClosePeekFile · 585 OpenPeekFile · 680 PeekSync · 774 PeekContentSize · 835 PeekWantRect · 849 SameRect · 855 PeekDrawTurned · 871 DrawMediaBar · 906 DrawWave · 938 DrawArchive · 969 PeekStep · 1085 PeekGo · 1100 PeekTimeAt · 1105 PeekToggle · 1129 PeekSeekTo · 1135 PeekHit · 1144 PeekMove · 1159 PeekDown · 1174 PeekUp · 1200 PeekProc · 1257 RunPeek
- **`converter/tools/power-tela.inc`** (296 linhas, 17 funções): 14 register · 23 hash · 24 noise · 29 fbm · 30 ease · 32 screenAt · 43 body · 81 sleep · 95 lock · 108 vs · 110 ps · 119 PowerScreenProc · 130 PowerScreen
- **`converter/tools/power.inc`** (478 linhas, 32 funções): 13 PowerAction · 26 EnvIsOne · 31 PowerUpdatePending · 45 PowerDry · 59 PowerHolder · 66 PowerAppName · 81 PowerHolders · 139 PowerFx · 141 PowerUi · 405 EnableShutdownPrivilege · 416 DoPowerAction · 460 RunPower
- **`converter/tools/rename.inc`** (668 linhas, 31 funções): 15 RenameItem · 25 CaseText · 41 SeparatorText · 55 DateLoad · 61 SameText · 65 ReplaceNoCase · 80 TrimName · 86 StampText · 96 NameLess · 103 RenameStep · 107 RenameUi · 631 RunRename
- **`converter/tools/trim.inc`** (946 linhas, 51 funções): 18 ClockText · 27 SpanText · 38 Chip · 47 DrawChip · 67 FrameSave · 73 TrimSeg · 77 TrimUi · 931 RunTrim
- **`converter/tools/ui.inc`** (746 linhas, 66 funções): 13 TextWidth · 22 Thousands · 28 Count · 32 DateText · 42 ClipboardOpen · 50 ClipboardText · 63 SetClipboard · 75 ShowInFolder · 93 Button · 101 DrawButton · 121 LayoutFooter · 134 DrawCheck · 153 DrawSpinner · 159 Segmented · 225 TextBox · 248 BoxLayout · 254 BoxPad · 256 CaretX · 264 BoxHit · 273 WordChar · 274 WordLeft · 279 WordRight · 286 BoxErase · 293 BoxInsert · 314 BoxKey · 360 BoxDown · 381 BoxDrag · 385 DrawTextBox · 448 Scroller · 503 ToolUi · 527 ToolWin · 534 ToolClose · 536 ToolProc · 617 ToolStep · 650 GrabForeground · 666 RunToolWindow · 711 FileOpJob · 718 RunFileOp · 742 ItemOf
- **`converter/tools/work.inc`** (963 linhas, 21 funções): 10 StripReport · 14 ParseExif · 41 MiniExif · 50 StripJpeg · 119 StripPng · 140 StripWebp · 164 StripImage · 209 RemuxRanges · 379 TrimVideo · 409 MajorOf · 415 MergeInput · 421 SameBlob · 432 ProbeMerge · 442 CanRemuxAll · 461 MergeRemux · 554 MergeEncode · 749 MergeVideos · 785 MarkWrite · 795 MarkBorderPx · 801 MarkTextList · 856 DrawMarked · 898 MarkExt · 910 MarkImage
- **Citado em:** `docs/CONEXOES.md`: 31 (Tema único — `Tema (lv)`), 50 (Posição exata de um item — Explorer GPU), 55 (Progresso do conversor — Barra de downlo), 82 (Uma animação só — `LvMotionSkip`), 96 (Espiar com Espaço — lv-stage.dll), 119 (Barra de downloads — a mesma tabela do c), 135 (Em uso — lv-stage.dll e o modo disco do ), 168 (Ferramentas — Context Menu e lv-convert) e mais 3 · `docs/TESTES.md`: 197 (Barra de downloads flutuante (taskbar-pr) · `docs/TESTES-antigos.md`: 175 (context-menu-lv 1.0-lv.12 + lv-convert 1), 206 (context-menu-lv 1.0-lv.13 + explorer-gpu), 227 (Conexões (2026-12-12): Tema, Espiar com ), 248 (Ferramentas (2026-12-13): context-menu-l), 282 (Cortar vídeo 2 + GIF do trecho (2026-12-), 309 (Conversor: caber em um tamanho, juntar v), 328 (Renomear › Ajustar e Fotos parecidas (20), 344 (Em uso (lv) 1.0 e "Quem está usando o di) e mais 2 · `docs/HISTORICO.md`: 80 (Grupo B: Conversor (lv-convert.cpp, cont), 130 (Grupo D: Em uso (mod novo `in-use-lv`, e), 159 (Grupo E: Espiar com Espaço (tools/peek.i), 174 (Grupo F: Media Island — pronto), 230 (Grupo H: Área de transferência em vidro ), 284 (Grupo I: O sistema por trás (2026-12-14)), 447 (20/12 noite: lote 3 (sugestões novas)), 489 (21/12 fim da tarde: release v1.7) e mais 1

<!-- /auto -->

## Notas

- **Duas saídas de um arquivo:** `lv-convert.exe` (worker, `--nogui`, `--handles`, `--warm`) e `lv-stage.dll` (`LV_STAGE_DLL`: palco e cartões desenhados **dentro do Explorer**). Fora do primeiro plano, o DWM aceita só 30 quadros/s; o Explorer tem o primeiro plano quando o dono clica no menu. `tools/build-converter.sh` gera os dois.
- **Divisão CPU/GPU (decisão do dono):** imagens e áudio na CPU (WIC, Media Foundation); PDF pelo renderizador do Windows num contexto D2D; vídeo na GPU (NVDEC → NV12 → NVENC, ~8× o tempo real em 1080p); animações na GPU a 180 Hz. Novas conversões ficam na CPU, a não ser que a GPU ganhe claramente.
- **Sem ffmpeg no produto** (o ffmpeg do WinGet só serve para conferir saídas). O Windows não tem codificador de WebP/AVIF. Perguntar antes de baixar qualquer codificador.
- **Cartões:** `ToolUi` em `tools/ui.inc` (`RunToolWindow`, botões, caixas, rolagem, `GrabForeground` para `popup`). Cada ferramenta tem um `.inc`; a tabela de destinos está no `CLAUDE.md`. Os cartões são janelas `LvConvertTool` com `LvMotionSkip`.
- **Vídeo:**
  - o processador do MF já gira o quadro se for pedido o tamanho "em pé" (`AskUpright`; 270 = o "90" do ffprobe);
  - ao copiar amostras sem recodificar, deslocar PTS e DTS pelo DTS do quadro-chave;
  - HEVC 10 bits: ler P010 no tamanho codificado, copiar os atributos de cor da fonte e pôr BT.709 na saída.
- **PDF no Word:** `DisableConvertPdfWarning=1` só durante a conversão, e o valor velho volta depois.
- **Testar:** `tools/test/` (README lá). O hospedeiro da DLL pega o primeiro plano. `LVCONVERT_SNAP` grava quadros; o log `%TEMP%\lv-convert.log` tem a linha "quadros: …" (fps); cada quadro lento só aparece com `LVCONVERT_SLOWLOG=1`. Um erro numa ferramenta derruba o Explorer: testar pelo hospedeiro antes de instalar.

### Ferramentas do menu (submenu "Ferramentas")

| Destino | Item | Onde roda | Estado |
|---|---|---|---|
| `locks` | Quem está usando? | cartão no Explorer (Restart Manager); raiz de um disco: modo disco (alças por `lv-convert --handles`, evento 225); o mod Em uso abre ao ejetar e no "Arquivo em Uso" | pronto (1.7) |
| `rename` | Renomear em lote… | cartão no Explorer, `IFileOperation`: Numerar, Substituir, Data, Ajustar; Desfazer no cartão (e Ctrl+Z) | pronto |
| `strip` | Limpar dados da foto | worker; cópia "(sem dados)" ao lado | pronto |
| `trim` | Cortar vídeo… | cartão no Explorer + worker: agulha, som, trechos, girar, recortar, quadro em PNG; GIF de um vídeo só usa o mesmo cartão | pronto (1.7) |
| `mark` | Marca d'água… | cartão no Explorer (prévia = resultado) + worker; "(marca)" ao lado | pronto (1.7) |
| `organize` | Organizar pasta | cartão no Explorer, `IFileOperation` (Ctrl+Z desfaz) | pronto |
| `dupes` | Achar duplicados | cartão no Explorer: Idênticos (SHA-256) ou Parecidas (dHash); vai para a Lixeira | pronto |
| `power` | Desligar (Alt+F4) | cartão de vidro (popup): Desligar, Reiniciar, Suspender, Bloquear; aberto pelo Context Menu (lv) lv.21+ no lugar do `ExitWindowsDialog`; com atualização esperando, oferece instalá-la (21/12); `LVCONVERT_POWER_DRY=1` só registra | pronto (20/12) |

Onde aparecem (context-menu-lv 1.0-lv.17, `MakeToolsGroup`): Quem está
usando? sempre ("…o disco?" na raiz de um disco); Renomear com 2+ itens; Limpar só com fotos (jpg, png, webp,
heic, tif); Marca d'água com imagens; Cortar com 1 vídeo; Organizar com 1 pasta (não a raiz de um
disco); Duplicados com uma pasta ou 2+ arquivos. No fundo de uma pasta
(`AddFolderTools`): Organizar esta pasta e Achar duplicados aqui. Todos usam
`ss.toolPaths`. Desligável em Configurações › Ferramentas (`tools`).

A janela das ferramentas (`LvConvertTool`) é uma janela comum (barra de
tarefas, Alt+Tab), com a propriedade `LvMotionSkip` para o Window Motion não
animar de novo o que o cartão já anima.

Fora do menu: o cartão `clip` (histórico da área de transferência) é aberto
pelo Win+V do mod `clipboard-lv`, com `--near` (abaixo do cursor de texto) e
`popup` no `ToolUi` (sem botão na barra, por cima, `GrabForeground`).
- **20/12: cartão `power` (ideia 58, `tools/power.inc`).** Quatro botões grandes (Desligar vermelho, os outros na cor
  de destaque), foco com borda na cor de destaque, setas/Tab/1–4/Enter, Esc fecha; a ação roda depois que o cartão
  fecha (o Suspender não volta com ele na tela). Desligar = `ExitWindowsEx(EWX_POWEROFF | EWX_HYBRID_SHUTDOWN)` como
  o do Windows (cai no sem híbrido se falhar), com `SE_SHUTDOWN_NAME`. **Teste sem desligar nada:**
  `LVCONVERT_POWER_DRY=1` (só grava `desligar: <ação> (teste, nada feito)` no log). Medido: 173–178 fps no
  hospedeiro, 180 fps no Explorer. Armadilha do teste: passar `-Actions 'a','b'` ao `card.ps1` por
  `powershell -Command "& ..."` (pelo `-File` a lista vira uma palavra só e nenhuma tecla chega).
- **21/12: `power` com atualização esperando (ideia 61).** `PowerUpdatePending()` lê a mesma chave do Windows Update
  (`...\WindowsUpdate\Auto Update\RebootRequired`); com ela, subtítulo "Há uma atualização esperando o reinício."
  e uma linha com caixa marcada "Instalar a atualização ao desligar ou reiniciar" (clique ou tecla A troca).
  Marcada, Desligar/Reiniciar usam `InitiateShutdownW(SHUTDOWN_INSTALL_UPDATES | POWEROFF/RESTART)` (sem o
  híbrido, como o "Atualizar e desligar" do Windows), carregada do advapi32 na hora (o build não liga o advapi32);
  se falhar, cai no `ExitWindowsEx` sem instalar. Suspender e Bloquear não mudam. Teste:
  `LVCONVERT_POWER_UPDATE=1` finge a atualização. Medido no hospedeiro: 175–178 fps; Enter → "Desligar, instalando
  a atualização (teste)"; A + seta + Enter → "Reiniciar (teste)"; sem atualização a tecla A não faz nada.
- **21/12: `power` fixo (pedido do dono: "não quero que tenha o X para fechar e não quero que possa ser mexido na
  tela").** Opção nova `ToolUi::fixed` na base (`ui.inc`): não desenha o X, o lugar dele não fecha e o cabeçalho não
  devolve `HTCAPTION` (não arrasta). Só o `power` usa; fecha com Esc ou escolhendo. Hospedeiro: 177 fps, sem X,
  clique no canto e arraste não fizeram nada.
- **21/12: `power` novo visual e efeitos de tela inteira (o dono: "GPU, vidro, menos opaco, sem vermelho, desligar
  roxo e os outros brancos, elegante e moderno; o que acontece quando aperto; um efeito na tela inteira, escolha
  qual para cada botão").** Véu só deste cartão 52% (`ToolUi::veil`; os outros seguem os 74% do Tema). Botões de
  12 px de raio, Desligar em círculo roxo (destaque), os outros em círculo branco translúcido, contorno fino.
  Desligar/Reiniciar não agem na hora: um anel (destaque clareado 40%, o roxo #5E0074 sumia) se fecha em 1,1 s,
  os outros botões apagam, subtítulo "Desligando…"; Esc cancela, Enter faz já.
  (Os primeiros efeitos, da mesma noite, só cobriam a janela do cartão; trocados pelos de baixo.)
- **21/12: efeitos no monitor inteiro (`tools/power-tela.inc`; o dono: "todo meu monitor, como se fosse um organismo
  vivo... a tela faz animação ficando preta").** Janela própria `LvPowerScreen` do tamanho do monitor, embaixo do
  cartão, fora das capturas, com um pixel shader D3D11 na superfície do DirectComposition; a textura é a captura ao
  vivo do vidro (com mips, para o desfoque de 16 amostras). Compilado com o `d3dcompiler_47` numa linha à parte
  enquanto o cartão abre (~270 ms); sem shader ou captura, a ação roda sem efeito. Anel (1,1 s): a tela pulsa do botão
  como um coração e as bordas escurecem; Esc devolve em 220 ms. Desligar (1,4 s): contrai como uma pupila para
  dentro do botão, fio roxo na borda, gota que apaga. Reiniciar: o mesmo em redemoinho. Suspender (1,5 s):
  pálpebras, uma piscada e fecha; abrem na volta. Bloquear (0,42 s): fosco que se espalha do botão. Depois da
  escolha a tela segura os cliques e esconde a seta. A ação só roda depois de o último quadro ter ido à tela; o preto
  fica 4 s ou volta em 500 ms se um app segurou o desligamento. Base: `ToolUi::Before()` e `Win::cardAlpha`.
  Fotos do monitor: `lv-tela-<ms>.png` (com `-Snap`). Medido: 177–179 fps nos quatro, 2–3,4 ms por quadro.
- **21/12: travas do `power` (P-018):** 400 ms sem aceitar nada ao abrir (menos Esc), só Enter confirma, e
  `%LOCALAPPDATA%\lv-power-dry` (menos de 2 min) = modo de teste também no Explorer.
- **21/12 (revisão geral): vidro a 180 e descanso** (P-022, P-019).
  - A captura tinha teto de 60 fps: `MinUpdateInterval(1 ms)`.
  - **Descanso no `RunLoop`:** 500 ms depois da última entrada os quadros são conferidos (`SameAsSeen`, tolerância 2/255
    porque a superfície alterna dois buffers); seis iguais e o laço descansa: a entrada acorda na hora, o vidro em até
    16 ms, o resto a cada 50 ms. Quem se mexe por conta própria (vídeo, som, os efeitos do `power`) põe `t.alive = true`;
    um trabalho em segundo plano acorda o cartão com `WM_NULL` em `g_cardWnd`. **Ferramenta nova com algo que anda
    sozinho fora do cartão: pôr `t.alive`.**
  - **Arrastar (`DragCard`):** o laço do Windows prendia a linha, e o vidro (e o vídeo) congelava até soltar.
  - Tela apagada (`WatchScreen`): fecha a captura e anda a 10 passos por segundo.
  - `ProgressChanged()`: avisa a Barra de downloads pelo evento `Local\lv-convert-progress-changed`.
  - O log ganhou `típico N fps` (a mediana, sem o peso da abertura); o `card.ps1` julga por ele. Medido: 16 de 16 cartões
    OK, 179 fps.
- **21/12: o palco de uma conversão contava como jogo em tela cheia (P-032).** A janela do palco cobre o monitor inteiro,
  invisível ao mouse, e para o Windows isso é um programa em tela cheia: a barra de tarefas saía do topo, os avisos calavam e
  a pílula da Barra de downloads sumia no meio da conversão. Cura: `SetPropW(hwnd, L"NonRudeHWND", TRUE)` logo depois de criar
  a janela. **Janela nova do tamanho do monitor: pôr a mesma marca** e conferir com `python tools/test/tela_cheia.py`.
  Medido (20 s de vídeo → mp4): pílula na tela na conversão inteira (até 3,97 s); antes, sumia aos 0,88 s.
- **22/12: `power` mostra quem pode segurar o desligamento (ideia 91).** `PowerHolders()`, uma vez ao abrir (0,5 ms sem ninguém, ~30 ms com três):
  janelas com motivo registrado (`ShutdownBlockReasonQuery`), travadas (`IsHungAppWindow`) e com `*` ou `●` no começo do título (menos o Bloco de Notas,
  que guarda sozinho). Até 3 linhas embaixo dos botões, com "e mais N"; clicar fecha o cartão e traz o programa (`SwitchToThisWindow`, nunca
  `SW_RESTORE`: P-028). Um programa que só decide segurar na hora do desligamento não tem como aparecer antes. Teste: `desligar.py`, 179 fps.
- **22/12: cada cartão deixava uma placa de vídeo viva no Explorer (P-047).** `ReleaseWin` agora dá um `Commit` no DirectComposition depois de soltar os
  visuais. Linhas do driver que sobravam por cartão no hospedeiro: ~20 → 0. Teste: `sobras.py`, e `sobras.py explorer` para o Win+V de verdade.
- **22/12: `LetGpuGo` (P-048).** Nenhum global pode ser o último a segurar a placa: ela morreria dentro do `FreeLibrary` e o Explorer pararia. Global novo com
  bitmap da GPU: limpar antes do `ReleaseWin`, como o `sg`, e rodar `sobras.py`.
- **23/12: Win+V com a Área de transferência ocupada (P-059).** `Choose` seguia em frente quando ela não abria e colava o que já estava lá (o item
  errado). Agora insiste por 0,3 s (`ClipboardOpen`, em `ui.inc`) e, se não der, não cola: o cartão continua aberto. E o índice que não abre não é
  mais regravado vazio (fixar, apagar e desfazer).
- **23/12 (revisão geral): zip pela biblioteca do Windows (P-065).** `tools/archive.inc` carrega a `archiveint.dll` (libarchive) de System32: nomes em UTF-8, um
  arquivo aberto por outro programa entra (lido como cópia de segurança), tipos já compactados entram sem recompactar, senha dá erro na hora. Sem a biblioteca (ou
  com `LVCONVERT_TAR=1`), volta ao `tar.exe`. O `Espiar` de `.tar`/`.7z` ainda lista pelo `tar.exe` (só leitura). Teste: `arquivos.py`.
- **23/12: tamanho e GIF (P-067).** `SizeGoal::least` diz que a taxa já está no piso (80 kbps, 240p): não há segunda tentativa. `g_overGoal` guarda os que não
  couberam, para o aviso. No GIF, um quadro só é gravado quando o próximo chega (é quando se sabe quanto ele durou).
- **23/12: Renomear (P-066).** `NameCount` (mapa sem diferença de maiúscula) no lugar de comparar todos com todos; a troca em duas fases se desfaz se parar no meio.
- **23/12: rede contra erro.** `Guarded` em volta de cada arquivo do lote; `DetachedCall::Run` com `catch` (roda no Explorer); `WireLock` desiste se o conversor
  morreu com a trava. Para testar sem instalar: `LV_EXE=<exe>` (`conversoes.py`, `arquivos.py`) e `LV_STAGE=<dll>` (`cartoes.ps1`, `card.ps1`, `renomear.py`).
- **23/12: três pequenos.** "Organizar pasta" não deixa uma pasta nova vazia quando o arquivo está preso (provado: velha deixava `Imagens` vazia); "Reduzir para
  1920 px" não regrava uma imagem que já cabe no mesmo formato (só perdia qualidade), diz "A imagem já tem até 1920 px"; a pastilha das abas de um cartão
  anda em 50 ms (eram 160), pela regra do mouse. 21 conversões e 16 cartões OK (179 fps).
- **23/12: nomes que saem da pasta (P-069).** `ArcInside` no `archive.inc`: a opção "sem caminho absoluto" da libarchive só vale para `C:\` no Windows. Todo nome
  de dentro de um arquivo passa por ele antes de gravar ou apagar. Teste: `tools/test/zip_fora.py`.
