# Conversor e ferramentas (`lv-convert`, `lv-stage.dll`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **`converter/lv-convert.cpp`** (5550 linhas, 185 funções): 125 LvThemeValue · 2214 RunTar · 3378 RunLoop · 3925 RunOptions · 4987 RunStage
- **`converter/tools/clip.inc`** (721 linhas, 41 funções): 15 ClipItem · 22 ClipUtf8 · 30 ClipWide · 38 ClipRead · 54 ClipWrite · 68 ClipLock · 81 ClipSplit · 90 ClipLoad · 120 ClipSave · 128 ClipExt · 130 ClipStamp · 137 ClipThumbJob · 145 ClipThumbThread · 181 ClipUi · 685 ClipPasteInto · 705 RunClip
- **`converter/tools/dupes.inc`** (830 linhas, 30 funções): 11 DupFile · 18 DupScan · 31 HashFile · 53 IsSimilarImage · 62 ListDupFiles · 123 DupWorker · 222 WicSourceTransform · 234 PhotoHash · 296 SimilarWorker · 392 DupLine · 399 DupView · 413 DupesUi · 815 RunDupes
- **`converter/tools/locks.inc`** (967 linhas, 39 funções): 11 LockFound · 21 LockShared · 35 CollectFiles · 70 ProcessPath · 81 IsDriveRoot · 86 DriveText · 95 DosPath · 109 VetoFromLog · 149 SysHandle · 159 SysHandles · 165 PathAsker · 192 HandleCache · 202 ScanHandles · 291 Narrow · 296 Widen · 304 HandleHelper · 326 HandleFeed · 399 FileDescription · 412 DiskPoller · 537 CloseFolderWindowsOn · 570 LockPoller · 655 LockRow · 667 CloseWindowsOf · 687 LocksUi · 958 RunLocks
- **`converter/tools/mark.inc`** (330 linhas, 21 funções): 9 MarkLoad · 16 MarkUi · 270 LoadMarkSettings · 287 SaveMarkSettings · 301 RunMark
- **`converter/tools/media.inc`** (1023 linhas, 37 funções): 9 MediaInfo · 22 ProbeMedia · 62 MakeVideoManager · 82 AskUpright · 105 OpenFrameReader · 127 CopyFrame · 149 Seek · 158 MakeTimer · 159 SleepUntil · 184 AudioOut · 328 VideoFeed · 370 VideoFeedThread · 537 ThumbFeed · 566 ThumbFeedThread · 638 NRect · 644 TurnRect · 649 UnturnRect · 652 AudioPeaks · 704 TrimEdit · 719 EditText · 730 ParseEdit · 774 CropPixels · 786 GpuCrop · 876 CpuCropNv12 · 917 CroppedType · 934 FrameStamp · 943 SaveFramePng
- **`converter/tools/organize.inc`** (244 linhas, 12 funções): 7 OrgCategory · 27 OrgGroup · 33 OrganizeUi · 232 RunOrganize
- **`converter/tools/peek.inc`** (1328 linhas, 33 funções): 17 PeekKind · 19 PeekEntry · 26 PeekLoad · 53 ZipU16 · 54 ZipU32 · 55 ZipU64 · 58 ArchiveName · 70 ReadZipListing · 151 StartPiped · 184 ReadTarListing · 246 FinishEntries · 305 PeekLoader · 497 PeekFile · 531 PeekSession · 551 PeekMedia · 553 PeekPosition · 560 PeekPlaying · 565 ClosePeekFile · 585 OpenPeekFile · 680 PeekSync · 774 PeekContentSize · 835 PeekWantRect · 849 SameRect · 855 PeekDrawTurned · 871 DrawMediaBar · 906 DrawWave · 938 DrawArchive · 969 PeekStep · 1084 PeekGo · 1099 PeekTimeAt · 1104 PeekToggle · 1128 PeekSeekTo · 1134 PeekHit · 1143 PeekMove · 1158 PeekDown · 1173 PeekUp · 1199 PeekProc · 1255 RunPeek
- **`converter/tools/rename.inc`** (648 linhas, 30 funções): 15 RenameItem · 25 CaseText · 41 SeparatorText · 55 DateLoad · 61 SameText · 65 ReplaceNoCase · 80 TrimName · 86 StampText · 94 RenameStep · 98 RenameUi · 611 RunRename
- **`converter/tools/trim.inc`** (945 linhas, 51 funções): 18 ClockText · 27 SpanText · 38 Chip · 47 DrawChip · 67 FrameSave · 73 TrimSeg · 77 TrimUi · 930 RunTrim
- **`converter/tools/ui.inc`** (730 linhas, 64 funções): 13 TextWidth · 22 Thousands · 28 Count · 32 DateText · 41 ClipboardText · 54 SetClipboard · 66 ShowInFolder · 84 Button · 92 DrawButton · 112 LayoutFooter · 125 DrawCheck · 144 DrawSpinner · 150 Segmented · 216 TextBox · 239 BoxLayout · 245 BoxPad · 247 CaretX · 255 BoxHit · 264 WordChar · 265 WordLeft · 270 WordRight · 277 BoxErase · 284 BoxInsert · 305 BoxKey · 351 BoxDown · 372 BoxDrag · 376 DrawTextBox · 439 Scroller · 494 ToolUi · 515 ToolWin · 522 ToolClose · 524 ToolProc · 603 ToolStep · 635 GrabForeground · 651 RunToolWindow · 695 FileOpJob · 702 RunFileOp · 726 ItemOf
- **`converter/tools/work.inc`** (963 linhas, 21 funções): 10 StripReport · 14 ParseExif · 41 MiniExif · 50 StripJpeg · 119 StripPng · 140 StripWebp · 164 StripImage · 209 RemuxRanges · 379 TrimVideo · 409 MajorOf · 415 MergeInput · 421 SameBlob · 432 ProbeMerge · 442 CanRemuxAll · 461 MergeRemux · 554 MergeEncode · 749 MergeVideos · 785 MarkWrite · 795 MarkBorderPx · 801 MarkTextList · 856 DrawMarked · 898 MarkExt · 910 MarkImage
- **Citado em:** `docs/CONEXOES.md`: 11 (Tema único — `Tema (lv)`), 41 (Posição exata de um item — Explorer GPU), 55 (Progresso do conversor — Media Island), 71 (Uma animação só — `LvMotionSkip`), 86 (Vidro próprio — Translucent Windows), 90 (Espiar com Espaço — lv-stage.dll), 112 (Progresso na ilha — a mesma tabela do co), 122 (Em uso — lv-stage.dll e o modo disco do ) e mais 2 · `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 78 (modern-run-dialog-ui-lv 7.0.1.0-lv.5 (op), 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 114 (magic-pointer-lv 1.0.5-lv.2 (cartão limp), 125 (magic-pointer-lv 1.0.5-lv.3 (voo da sele), 136 (magic-pointer-lv 1.0.5-lv.4 (só pt-BR/in) e mais 15 · `docs/HISTORICO.md`: 23 (Grupo A: Cortar vídeo (converter/tools/t), 41 (Grupo B: Conversor (lv-convert.cpp, cont), 82 (Grupo D: Em uso (mod novo `in-use-lv`, e), 107 (Grupo E: Espiar com Espaço (tools/peek.i), 132 (Grupo F: Media Island — pronto), 161 (Grupo G: Miniaturas da barra em vidro (f), 186 (Grupo H: Área de transferência em vidro )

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
