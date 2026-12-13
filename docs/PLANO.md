# Plano em andamento (2026-12-13)

Leia este arquivo primeiro numa sessão nova ou depois de uma compactação.
Cada item tem: o que o dono pediu, como fazer, onde fica o código e o
estado. Marque `[x]` só depois de compilar, instalar e testar (fps no log,
quadros salvos, sem derrubar o processo). Ao terminar um grupo: atualizar
este arquivo, `docs/TESTES.md`, `docs/CONEXOES.md` (se ligar dois mods),
commit (Lovama + Co-Authored-By) e push.

Pedido do dono (2026-12-13): implementar 1–16, 19, 20, 21 (como fork),
22 e 28 da lista. Ficaram para depois: 23–27 e 29. Recusados: 17
(favoritos no menu) e 18 (Terminal aqui / copiar conteúdo).

Regras de sempre: CLAUDE.md (180 Hz, GPU, sem mola, hover instantâneo,
tamanhos nativos, vidro ao vivo, nada apagado sem volta, pt-BR).

## Grupo A: Cortar vídeo (converter/tools/trim.inc, media.inc, work.inc) — pronto

- [x] **1. Agulha separada das alças.** Clicar/arrastar na tira move a agulha;
  a barrinha acima do trecho move o trecho; passar o mouse mostra a
  miniatura flutuante com o tempo (`ThumbFeed`, leitor de baixa latência).
- [x] **2. Quadro a quadro.** `,` e `.` andam um quadro (para frente sem
  voltar ao quadro-chave); `I` e `O` põem início/fim na agulha.
- [x] **3. Som ao tocar.** `AudioOut` (WASAPI compartilhado, AUTOCONVERTPCM)
  em `media.inc`; o vídeo segue `IAudioClock`. Clique no vídeo também toca/pausa.
- [x] **4. Vários trechos.** `A` adiciona (ou divide o atual na agulha),
  Delete/"Tirar trecho" remove; rodapé "Juntar em um arquivo | Um arquivo
  por trecho". Vai ao conversor como texto no fim de `--opts`
  (`|s=a-b/c-d;m=;a=;g=;r=;c=x:y:w:h`, `TrimEdit` em `g_opt.edit`).
  `RemuxRanges` junta trechos sem recodificar; `Transcode(…, edit)` recodifica.
- [x] **5. Salvar quadro.** `S` ou o botão: PNG no tamanho original, com giro
  e recorte, "nome (quadro 0m12,3s).png", selecionado nas janelas abertas.
- [x] **6. Girar, recortar, sem som.** Girar = marca do arquivo (sem
  recodificar). Sem som = sem a faixa. Recortar (C): alças, terços,
  proporções Livre/16:9/9:16/1:1/4:3; recodifica, recorte na GPU
  (`GpuCrop`, processador de vídeo do D3D11) ou na CPU (`CpuCropNv12`).
- [x] **8. GIF do trecho.** GIF com um vídeo só abre o cartão em modo GIF
  ("Criar GIF", até 30 s, girar/recortar). Vários vídeos: 10 s como antes.
- Achado no caminho: converter para MP4/GIF um vídeo de celular girado saía
  deitado com faixas pretas (o processador girava e a marca girava de novo).
  Corrigido (`AskUpright`); o giro do Media Foundation é no sentido horário
  (270 = o "90" do ffprobe).
- Testes (2026-12-13): cartão 174–178 fps no hospedeiro da DLL; jogo.mp4
  HEVC 10 bits: 2 trechos juntos sem recodificar (6,6 s, 0 avisos do
  ffmpeg), separados (2 arquivos), sem som, girado (-90 no ffprobe),
  recorte na GPU e na CPU (`LVCONVERT_SOFT=1`), GIF com trecho/recorte/giro
  conferido com o ffmpeg, fluxo completo pelo Enter (palco 180 fps).

## Grupo B: Conversor (lv-convert.cpp, context-menu-lv 1.0-lv.16) — pronto

- [x] **7. Comprimir para um tamanho.** Converter para › "Caber em 25 MB"
  (para e-mail) e "Caber em 10 MB" (para o Discord): `mp4size25`/`mp4size10`.
  Taxa = (tamanho×8×0,96 × aperto / duração) − áudio (96/128 kbps); abaixo de
  0,06 bit/pixel cai para 1080/720/480/360p; NVENC com VBR com pico (1,5×).
  Passou do alvo: refaz com 85% (uma vez). Sai "nome (25 MB).mp4".
- [x] **9. Juntar vídeos.** Com 2+ vídeos: "Juntar vídeos" (`vidmerge`), ordem
  de nome (StrCmpLogicalW), "<primeiro> (juntos).mp4". Sem recodificar quando
  codec/tamanho/giro/SPS-PPS/áudio batem (`MergeRemux`); senão recodifica
  (`MergeEncode`) no tamanho do primeiro, com faixas, um leitor por vez,
  silêncio onde não há som (sem isso o MP4 segura os quadros e a GPU trava).
- [x] **10. Marca d'água e borda.** Ferramentas › "Marca d'água…" (`mark`,
  com imagens): cartão com prévia na primeira imagem (`tools/mark.inc`);
  texto em 9 lugares, Pequeno/Médio/Grande, 40/70/100%, branco/preto; borda
  Sem/Fina/Grossa em branca/preta/destaque. `MarkTextList` + `DrawMarked`
  (work.inc) desenham prévia e arquivo iguais. "nome (marca).ext" (ou
  "(borda)") no mesmo formato (WebP/GIF/ICO viram PNG). Ajustes em
  HKCU\Software\Lovama\lv-convert\Marca.
- Testes (2026-12-13): jogo.mp4 (116 MB, 99 s) → 23,7 MB 720p e 9,4 MB 360p;
  juntar 3 partes HEVC sem recodificar (0 avisos), 5 vídeos mistos (girado,
  MKV, WebM, sem som, 4:3) em 0,7 s na GPU com faixas e silêncio certo;
  marca em JPG e PNG transparente conferida; cartão 174–177 fps.

## Grupo C: Ferramentas (converter/tools) — pronto

- [x] **12. Renomear: Ajustar.** Aba nova "Ajustar": Letras (Manter / abc /
  ABC / Abc; "abc" também na extensão) e Separador entre palavras (Manter /
  a-b / a_b / a b; separadores seguidos viram um). Depois de renomear o
  cartão fica com "antes → agora", **Desfazer** (renomeia de volta, com nome
  provisório se preciso) e Fechar.
- [x] **13. Fotos parecidas.** Achar duplicados ganhou "Idênticos |
  Parecidas" no cabeçalho (cada modo com a sua busca; trocar não perde a
  outra). Parecidas: dHash 64 bits da foto reduzida a 9×9 em cinza, em pé;
  JPEG decodificado em 1/8 (IWICBitmapSourceTransform); linhas em segundo
  plano; fotos lisas ficam de fora; grupos com um líder (sem encadear),
  distância ≤ 6; fica a de maior resolução (empate: a maior).
- Testes (2026-12-13): Ajustar + Renomear + Desfazer pelo hospedeiro (os
  arquivos voltam); 99 fotos 1080p em 41 ms; a mesma foto menor e em PNG
  agrupam, telas pretas não; cartões a 177 fps.

## Grupo D: Em uso (mod novo `in-use-lv`, explorer.exe) — itens 11 e 28

- [ ] **11. Pendrive em uso.** Hook em `CM_Request_Device_EjectW` /
  `CM_Query_And_Remove_SubTreeW` (cfgmgr32) no Explorer: se o Windows
  recusar (veto), descobre a letra do disco (QueryDosDevice) e abre o
  cartão "Quem está usando?" daquele disco. O cartão ganha o modo disco:
  varre as alças abertas do sistema (NtQuerySystemInformation
  SystemExtendedHandleInformation, DuplicateHandle,
  GetFinalPathNameByHandle com tempo-limite) e os programas rodando de lá.
- [ ] **28. Ao apagar um arquivo preso.** Quando aparece no Explorer o
  diálogo "Arquivo em uso"/"Pasta em uso"/"File In Use", abre ao lado o
  cartão "Quem está usando?" com os itens selecionados da janela dona.
  Abre pelo `lv-stage.dll` (como o Espiar).

## Grupo E: Espiar com Espaço (lv-convert.cpp RunPeek, space-peek-lv)

- [ ] **14. Vídeo e áudio tocando.** Vídeo toca com som (media.inc), barra
  de tempo para arrastar, clique pausa. Áudio: forma de onda desenhada
  (picos calculados em segundo plano) e linha de progresso.
- [ ] **15. Setas trocam de arquivo.** O space-peek passa a lista da pasta
  na ordem da tela (`IFolderView::Items` com `SVGIO_FLAG_VIEWORDER`) e o
  índice; ←/→ trocam o arquivo no mesmo cartão (tamanho animado) e mudam a
  seleção no Explorer (`IFolderView::SelectItem`).
- [ ] **16. Conteúdo do zip.** .zip: lê o diretório central direto (zip64
  incluso) e lista nomes, pastas e tamanhos; .7z/.rar/.tar/.gz via
  `tar.exe -tvf` em segundo plano.

## Grupo F: Media Island

- [ ] **19. Cópias e downloads.** Mod novo `taskbar-progress-lv` (Explorer
  e navegadores): pega a classe do `ITaskbarList3` (ExplorerFrame,
  DllGetClassObject) e intercepta `SetProgressValue`/`SetProgressState`;
  publica na tabela `Local\lv-convert-progress` (o contrato que a ilha já
  lê) com título "Copiando arquivos" (OperationStatusWindow) ou
  "Baixando · <navegador>".
- [ ] **20. Capa ampliada.** Clicar na capa pequena do cartão da ilha
  amplia a capa (cartão cresce com EaseInOut); clicar de novo volta.

## Grupo G: Miniaturas da barra em vidro (fork) — item 21

- [ ] Fork de `instant-taskbar-thumbnail-previews` 1.2.1 (Alchemy) como
  `instant-taskbar-thumbnail-previews-lv`: mantém o atraso zero; troca as
  transições do `HoverFlyoutGrid` por EaseInOut sem mola com fade; vidro
  (fundo do cartão de miniaturas com o tom do Tema). Original em
  `upstream/`. Desligar o original ao instalar o fork.

## Grupo H: Área de transferência em vidro — item 22

- [ ] Mod novo `clipboard-lv` (explorer.exe): `AddClipboardFormatListener`
  guarda texto, imagens e arquivos (até 50 + fixados) em
  `%LOCALAPPDATA%\lv-clipboard` (os não fixados somem ao reiniciar o
  Explorer); respeita `ExcludeClipboardContentFromMonitorProcessing` e
  `CanIncludeInClipboardHistory`=0 (senhas). Win+V (gancho de teclado
  baixo nível) abre o cartão `clip` do lv-stage perto do cursor: busca,
  miniaturas, fixar, Delete; Enter cola na janela que estava em foco.

## Estado

- Grupo A pronto (commit "Trim card: playhead, sound, segments…").
- Grupo B pronto.
- Grupo C pronto.
- Próximo: Grupo D (11, 28: mod novo in-use-lv).
