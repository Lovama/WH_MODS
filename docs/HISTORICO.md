# Histórico do trabalho (diário das sessões)

O que foi feito em cada sessão, em ordem. Não precisa ser lido no começo: o `docs/PLANO.md` é o painel. Procure
aqui com `python tools/jafeito.py <palavras>`. Os outros registros: problemas (sintoma → causa → solução →
resultado) em `docs/PROBLEMAS.md`; decisões do dono em `docs/DECISOES.md`; como cada mod funciona nas fichas.

**Formato de cada sessão** (no fim do arquivo, a mais nova por último):

```
## dd/mm (assunto curto)
Pedido do dono: as palavras dele, curtas.
- **Mod versão:** o que mudou → resultado medido. (problema: P-NNN)
Ficou: o que não terminou ou espera o dono (também no PLANO).
Commits: hashes. Push: sim/não.
```

# Travamento ao ligar o PC e quedas do XAML (2026-12-10 a 12-14): resolvido

Sintoma: nos primeiros minutos depois de ligar, mouse a ~1 fps com 500 ms de
atraso, Explorer sem abrir, janelas com a cor de destaque, o Windhawk mostrando
o "toolkit"; o Explorer caía em laço (0xc000027b em `Windows.UI.Xaml.dll`) e o
PC chegou a travar por inteiro (desligado no botão 6× em 14/12). Começou em
10/12 21:20.

- Testes por eliminação (o dono reiniciando): Translucent Windows, Explorer GPU,
  Run Dialog, Smooth Motion, Styler e Autohide inocentados. **Todos os mods
  desligados → nada trava.** Culpados: **Instant Taskbar Thumbnail Previews
  (lv)** (o mouse lento) e **Island** (as quedas; o original 1.0.15 também).
- Pilha com nomes: o Windhawk guarda os PDBs dos módulos enganchados em
  `C:\ProgramData\Windhawk\Engine\Symbols`; `tools/test/simbolos.py` os lê com o
  dbghelp, sem baixar nada. A queda era `TaskListButton::OnPointerPressed` →
  `SharedAnimations::StartItemPressedScaleAnimation` →
  `ElementCompositionPreview::GetElementVisual` → `E_ACCESSDENIED`: depois de o
  Island criar escondido o `DesktopWindowXamlSource` do cartão no timer da barra
  (com mídia tocando), a animação de clique dos ícones falhava.
- Correção: Island 1.0.15-lv.16 cria o cartão só no 1º clique. Teste do dono
  (17:29, mídia tocando, clicando nos ícones): sem travar.
- O desligamento no botão zerou `.git/refs/heads/main` e `origin/main`:
  consertado com o hash de `git ls-remote origin main`.
- Os dumps completos (DumpType=2) congelavam o Explorer ~17 s por queda (a tela
  preta): a chave `LocalDumps\explorer.exe` foi apagada (estado original;
  backups em `backups/wer-*`). Dumps pequenos não trazem as exceções guardadas.

# Lote de 2026-12-13 (itens 1–16, 19–22, 28): todo pronto

Pedido do dono (2026-12-13): implementar 1–16, 19, 20, 21 (como fork), 22 e 28 da lista. Ficaram para depois: 23–27 e 29. Recusados: 17 (favoritos no menu) e 18 (Terminal aqui / copiar conteúdo).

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

## Grupo D: Em uso (mod novo `in-use-lv`, explorer.exe) — itens 11 e 28 — pronto

- [x] **11. Pendrive em uso.** Gancho em `CM_Request_Device_Eject(_Ex)W` e
  `CM_Query_And_Remove_SubTree(_Ex)W`: se o aparelho tem uma letra de disco
  embaixo (SetupDi + IOCTL_STORAGE_GET_DEVICE_NUMBER + CM_Get_Parent), o
  pedido vai com um lugar para o motivo (sem o aviso do Windows) e, se
  recusado, abre "Quem está usando o disco" (`locks` com `E:\`). O modo
  disco do cartão: quem recusou (evento 225 do Kernel-PnP), programas que
  rodam do disco, e as alças abertas por um processo ajudante
  (`lv-convert.exe --handles E`, porque perguntar o nome de um pipe síncrono
  trava). Explorer: "Fechar janelas" fecha as pastas no disco. O Context Menu
  (lv.17) chama o item de "Quem está usando o disco?" na raiz de um disco.
- [x] **28. Ao apagar um arquivo preso.** WinEvent na `OperationStatusWindow`
  com título "Arquivo em Uso"/"Pasta em Uso"/"File In Use": o cartão abre ao
  lado (`--beside`), com os itens selecionados da pasta de onde a operação
  saiu, e fecha junto com o diálogo.
- Testes (2026-12-13): disco E: com um arquivo segurado por um processo meu
  → aparece "Windows PowerShell 5.1 · lv-teste-usa.txt aberto", Fechar →
  Forçar → some; 179 fps; o ajudante sai junto. Mapa aparelho → letra sem
  ejetar (programa de teste: o nó do disco dá a letra; a controladora dá as
  letras dos discos nela). "Arquivo em Uso" de verdade no Explorer (Delete
  num arquivo preso): o cartão abriu ao lado, 180 fps, e fechou com o
  diálogo. Falta (dono): ejetar um pendrive em uso de verdade (não há
  pendrive aqui).

## Grupo E: Espiar com Espaço (tools/peek.inc, space-peek-lv 1.1) — pronto

- [x] **14. Vídeo e áudio tocando.** Vídeo toca com som (media.inc), barra
  de tempo para arrastar, clique pausa. Áudio: forma de onda desenhada
  (picos calculados em segundo plano) e linha de progresso.
- [x] **15. Setas trocam de arquivo.** O space-peek passa a lista da pasta
  na ordem da tela (`IFolderView::Items` com `SVGIO_FLAG_VIEWORDER`) e o
  índice; ←/→ trocam o arquivo no mesmo cartão (tamanho animado) e mudam a
  seleção no Explorer (`IFolderView::SelectItem`).
- [x] **16. Conteúdo do zip.** .zip: lê o diretório central direto (zip64
  incluso) e lista nomes, pastas e tamanhos; .7z/.rar/.tar/.gz via
  `tar.exe -tvf` em segundo plano.

Feito: o Espiar saiu do lv-convert.cpp para `converter/tools/peek.inc`
(`pf` = o arquivo no cartão, `pv` = a sessão). A janela nasce do tamanho do
maior cartão e o cartão muda dentro dela (`SetCardRect`, 180 ms
EaseInOut). Conferido no Explorer de verdade: Espaço → cartão em 100 ms,
→ → ← trocam e a seleção da pasta acompanha, 177 fps; vídeo com som, pausa
no clique, agulha arrastada; mp3 com capa e onda; .zip e .tar.gz com nomes
acentuados. De quebra: o `Log` ficava abrindo e fechando o arquivo a cada
linha (~8 ms cada, o antivírus olhando) — agora fica aberto, e trocar de
arquivo não perde quadro.

## Grupo F: Media Island — pronto

- [x] **19. Cópias e downloads.** Mod novo `taskbar-progress-lv` (Explorer
  e navegadores): pega a classe do `ITaskbarList3` (ExplorerFrame,
  DllGetClassObject) e intercepta `SetProgressValue`/`SetProgressState`;
  publica na tabela `Local\lv-convert-progress` (o contrato que a ilha já
  lê) com título "Copiando arquivos" (OperationStatusWindow) ou
  "Baixando · <navegador>".
- [x] **20. Capa ampliada.** Clicar na capa pequena do cartão da ilha
  amplia a capa (cartão cresce com EaseInOut); clicar de novo volta.

Feito: 19 = mod novo `taskbar-progress-lv` 1.0 (explorer, chrome, msedge,
firefox, brave, opera, vivaldi; os processos filhos dos navegadores ficam
de fora). Os métodos vêm de um TaskbarList criado pelo `DllGetClassObject`
do ExplorerFrame (tabela de métodos, posições 9 e 10). Conferido: cópia de
6 GB no Explorer → "Copiando arquivos · 17% … faltam 15 s" e a linha volta
a 0 no fim; um "chrome.exe" de teste (64 bits!) → "Baixando · Chrome",
Pausado, 100% e some; a ilha mostrou "Baixando · Chrome · 22% · faltam 10 s".
20 = Media Island 1.0.15-lv.14: o dono usa o modo fullsize, em que a capa
já é grande no alto do cartão; o clique nela (que abria o app) agora abre a
**capa ampliada**: uma janela própria (DComp + D2D, linha de execução
própria) com a imagem decodificada no tamanho dela (≥ 1,6× a capa, até 86%
da tela), saindo da capa com EaseInOut 280 ms, sombra borrada uma vez;
qualquer clique ou Esc volta (240 ms); fechar o cartão a apaga (120 ms).
Abrir o app continua no clique no título/artista. Testada fora do Explorer
(180 fps em primeiro plano, 30 fps sem: a armadilha conhecida). Falta o
dono ver no cartão de verdade (TESTES.md).

## Grupo G: Miniaturas da barra em vidro (fork) — item 21 — pronto

- [x] Fork de `instant-taskbar-thumbnail-previews` 1.2.1 (Alchemy) como
  `instant-taskbar-thumbnail-previews-lv`: mantém o atraso zero; troca as
  transições do `HoverFlyoutGrid` por EaseInOut sem mola com fade; vidro
  (fundo do cartão de miniaturas com o tom do Tema). Original em
  `upstream/`. Desligar o original ao instalar o fork.

Feito: `instant-taskbar-thumbnail-previews-lv` 1.2.1-lv.1 (original desligado,
`Disabled=1`; os atrasos dele, 32/64 ms, viraram os padrões do fork). Ganchos
novos em `FlyoutFrame::StartEntranceAnimation` (a entrada vira nossa: fade +
sobe 8 px, EaseInOut 200 ms, na grade `HoverFlyoutGrid`) e
`PlayReinvokeAnimation` (idem); `StartEntranceAnimationOnNextLayout` só
guarda o quadro (é ele que chama a entrada depois do layout — chamar antes
não aparece). No `UpdateFlyoutWindowPosition` as animações implícitas da
grade (o deslize do Windows, `Offset` 333 ms) viram "this.FinalValue" com
EaseInOut 240 ms; o fade de 83 ms do `BackgroundBorder` das miniaturas sai
(destaque instantâneo); o `BackgroundFill` vira `AcrylicBrush` HostBackdrop
com `GlassTint`/`GlassVeil` do Tema. A saída fica a do Windows (~70 ms):
pulá-la deixa a janela invisível uns 0,7 s ainda pegando o mouse.
Lição (derrubou o Explorer nos testes, 18:48 de 13/12, violação de acesso
no XAML): nada de tratador de evento XAML (`SizeChanged`) num mod que é
recarregado — ao descarregar, o tratador fica preso apontando para código
que sumiu. Só ganchos e objetos de composição. (A queda das 18:50 era
outra: a 0xc000027b do XAML que acontece desde 10/12, ver Estado.)

## Grupo H: Área de transferência em vidro — item 22 — pronto

- [x] Mod novo `clipboard-lv` (explorer.exe): `AddClipboardFormatListener`
  guarda texto, imagens e arquivos (até 50 + fixados) em
  `%LOCALAPPDATA%\lv-clipboard` (os não fixados somem ao reiniciar o
  Explorer); respeita `ExcludeClipboardContentFromMonitorProcessing` e
  `CanIncludeInClipboardHistory`=0 (senhas). Win+V (gancho de teclado
  baixo nível) abre o cartão `clip` do lv-stage perto do cursor: busca,
  miniaturas, fixar, Delete; Enter cola na janela que estava em foco.

Feito: `clipboard-lv` 1.0 + cartão `clip` (`converter/tools/clip.inc`).
- Mudança do plano: os não fixados somem quando o **Windows** reinicia (o
  índice guarda quando o Windows ligou), não a cada reinício do Explorer:
  uma queda do Explorer não apaga o histórico, como no Win+V do Windows.
- Só um Explorer escuta: o mutex `Local\lv-clipboard-listener` (há vários
  `explorer.exe` com "pastas em processo separado", ou um aberto pelo shell
  elevado: nos testes um desses esvaziou o histórico e brigou pelo Win+V).
  O primeiro pega; os outros esperam e assumem se ele sair (testado).
- Win+V: o gancho engole o V (descida, repetição e subida) e manda uma tecla
  vazia (0xE8) com o Win apertado, para o Iniciar não abrir ao soltar.
- O cartão é `popup` (sem botão na barra, por cima) e pega o primeiro plano
  com `GrabForeground` (entrada vazia, como o PowerToys; senão
  `AttachThreadInput`): sem isso o Windows recusava (a última tecla foi para
  outra janela). Fechando sem colar, o foco volta à janela de antes.
- `--near x,y,topo`: o cartão abre 8 px abaixo do cursor de texto
  (`GetGUIThreadInfo`), ou acima se não couber; sem cursor de texto, o
  ponteiro.
- Colar: o cartão põe o item (texto; PNG + DIB 32 bits; `CF_HDROP` +
  "Preferred DropEffect") com o formato `LvClipboardOwn` (o mod só sobe o
  item, sem duplicar), fecha e manda Ctrl+V à janela de antes. Num app
  aberto como administrador o Windows bloqueia as teclas do Explorer: o
  item fica na área de transferência (o log diz).
- Del apaga (o arquivo vira `.del`, Ctrl+Z desfaz, some ao fechar); Ctrl+P
  ou o alfinete fixa; os fixados ficam no topo.

## Grupo I: O sistema por trás (2026-12-14) — pronto

- `tools/regras.py` (fiscal das regras, no `check.sh`; aceitos em `tools/regras-ok.txt`),
  `tools/verify.sh` (fim do `install.sh`), `tools/saude.py` (hook do começo da sessão,
  `.claude/settings.json`), `tools/githooks/pre-commit` (trava de commit).
- 48 tratadores XAML protegidos com `LvHandlerFailed` (Media Island lv.15, Styler lv.5,
  Smooth Motion lv.3); regras: Smooth Motion sem mola, Instant Reveal vsync.2, Magic Pointer lv.5,
  Desktop Marquee lv.4 no relógio do compositor; efeito elástico da ilha desligado.
- `tools/versoes.py`: o `install.sh` guarda o código de cada DLL instalada e não apaga as 3
  últimas; `voltar <id>` reinstala a anterior; `desligar`/`ligar`. Histórico em
  `C:\ProgramData\Windhawk\lv-versoes`.
- `tools/vigia.py` + tarefa agendada `lv-vigia` (a cada queda de programa, no logon e a cada
  30 min, sem janela): amostra do Explorer em `%LOCALAPPDATA%\lv-saude.csv` (vazamentos: o
  `saude.py` mostra a tendência); laço de quedas (2 em 3 min) → volta o mod suspeito (o da pilha
  do dump, ignorando ganchos que só repassam; senão o instalado por último), no máximo 3 vezes
  por hora, com notificação; retrato das configurações; limpeza dos registros; uma vez por dia,
  os originais novos (`%LOCALAPPDATA%\lv-originais.txt`).
- `tools/config.py`: retratos das configurações em `%LOCALAPPDATA%\lv-config` (segredos
  mascarados), `mudou`, `ver`, `restaurar`.
- `tools/test/amostras.py` (amostras em `%LOCALAPPDATA%\lv-amostras`) e
  `tools/test/cartoes.ps1` (os 16 cartões numa rodada).
- `check.sh` também roda `conflicts.py`.
- Revisão antes dos mods novos (14/12, tarde): os 18 mods compilam sem erro; o único aviso
  (Magic Pointer, ícone "feito" sem a fonte de ícones) corrigido. Magic Pointer misturado com o
  original 1.0.6 (emoji colorido, texto digitado vai junto no Google Lens, a rolagem do clique do
  meio para quando o ponteiro aparece): 1.0.6-lv.6. Originais que faltavam em `upstream/`
  guardados. Regra `linha` no fiscal. Mapa do `lv-stage` em cada build.
- Peças compartilhadas: `shared/lv-base.h` (`LvHandlerFailed` e `LvThread`, que registra a exceção
  de uma linha de execução em vez de `std::terminate`; testado num programa à parte, 32 e 64 bits),
  `tools/shared.py` (atualiza/confere/insere), `check.sh` atualiza o mod, a trava recusa cópia
  divergente. Media Island, Styler e Smooth Motion usam a peça (mesmo código de antes).

## Ideia 1: Medidor do sistema na barra (2026-12-14) — pronto

- Taskbar Clock Customization 1.8.1 (oficial) instalado e configurado: números em duas linhas
  (`CPU/GPU`, `RAM/temperatura da GPU`) e hora e data sem segundos.
- Taskbar Styler (lv): relógio em duas colunas, números à esquerda (largura fixa de 118 px,
  alinhados à esquerda), hora e data à direita (alinhadas à direita).
- Mod novo `clock-meter-click-lv` 1.0: clique nos números → Gerenciador de Tarefas em
  Desempenho (página inicial gravada no `settings.json` e devolvida quando ele fecha).
  Testado na tela: abre em Desempenho, volta para Processos ao fechar, a hora abre o calendário.
- `tools/install.sh --oficial`: instala um mod oficial com o id dele (sem `local@`).

## Queda ao ligar o PC (2026-12-15): Taskbar Smooth Motion 1.0-lv.5

- Depois de reiniciar, o Explorer caiu 4 vezes seguidas (0xc000027b em `Windows.UI.Xaml.dll`,
  E_ACCESSDENIED de `GetElementVisual` na animação de aperto de `TaskListButton`).
- Reproduzido sem reiniciar (`tools/test/clique-barra.ps1`: reinicia o Explorer e aperta um botão):
  caía sempre. Eliminação: todos os mods desligados → não cai; só os da barra → não cai; metade →
  Island, Smooth Motion e Styler; só o Smooth Motion desligado → não cai (3/3); `hoverSpring` desligado → não cai.
- Causa: o aumento do ícone no hover usava as propriedades do `UIElement` no ícone, e depois disso o
  XAML recusa o `GetElementVisual` que o Windows usa para animar o aperto. Correção: ícone e
  indicador sempre pelo visual. Com tudo ligado: 6 reinícios sem queda.
- Não eram culpados: Miniaturas da barra, Clique no medidor, os estilos novos do relógio no Styler
  (todos desligados um de cada vez e a queda continuava).

## 15–16/12: queda ao ligar, vazamento antigo, cartões (movido do PLANO em 20/12)

- **Queda ao ligar o PC (15/12):** era o Taskbar Smooth Motion (lv): usava as propriedades do `UIElement` do
  ícone antes de o Windows pegar o visual para a animação de aperto; `GetElementVisual` falhava (E_ACCESSDENIED)
  no primeiro clique num botão da barra. Corrigido na lv.5. Reproduz sem reiniciar: `tools/test/clique-barra.ps1`.
  Testado pelo dono reiniciando o PC. Dumps do Explorer pequenos (`DumpType=1`, backup
  `backups/LocalDumps-explorer-20261215.reg`), em `%LOCALAPPDATA%\CrashDumps`.
- **Vazamento de 14/12 (reinstalar mods):** a Barra de captura deixava o dispositivo D3D vivo a cada recarga
  (~20 linhas do `nvwgf2umx.dll`). Em 19/12 não reproduzia mais (3 reinstalações: 214 linhas e ~707 MB antes e
  depois). Não confundir com o vazamento por janela de 20/12 (abaixo), que era outro.
- **`tools/test/cartoes.ps1` (20/12): 16 de 16 OK**, 177–179 fps. O teste mandava o Esc só para `LvConvertTool`
  (Espiar = `LvPeek`, opções = `LvConvertOptions`) e o resumo herdava o código de saída do cartão anterior.
- **Pedidos de 16/12:** Context Menu lv.18 ("Abrir no Terminal" em submenu, Shift = administrador); Bolinha
  suave (`smooth-cursor-lv`). Falta o dono ver (TESTES).

## 19–20/12: pedidos 39–47, molas, original 1.2.3 do Explorer GPU, vazamento por janela, melhorias

Uma sessão longa (com compactações). O que ficou, por mod (detalhes nas Notas de cada ficha):

- **Pedidos de 19/12** (ideias 39–43, 45, 47; ver IDEIAS): Lixeira "Esvaziar" (Context Menu lv.19); atraso do
  retângulo (Marquee lv.6–8; depois o dono ajustou ele mesmo: atraso 50, fade 150, velocidade 100 — **não mexer**);
  45 fechar programa travado com o X (Window Motion lv.8, que também voltou a animar: o gancho em contexto
  falhava com 126); 39 Ctrl+Shift+T (Explorer GPU lv.9); 43 prateleira de arquivos (Área de transferência 1.1);
  41 vídeo na miniatura (Explorer GPU lv.10); 40 já existia; 42 coberto pelo Organizar pasta; 47 não vale.
- **Molas tiradas (19/12):** Flip 3D vsync.7 (troca entre janelas por EaseInOut pelo tempo do quadro), Media
  Island lv.20 (`LvTween`/`LvFollow`), Explorer GPU (seleção pelo teclado e indicador de deslize viraram
  Hermite cúbico com tangente limitada a [0, 3·distância]).
- **Explorer GPU 1.2.3-lv.11–15:** mistura de 3 vias à mão com o original 1.2.3 (24 conflitos; o
  `upstream-merge.py` recusa fork de 3 originais). lv.12: a cor de destaque voltou a ser a do DWM (o original
  passou a usar a `UISettings`, mais clara, rosada). lv.13: seleção instantânea (o original esmaecia 260 ms).
  lv.14: curva enfatizada do Material → devagar-rápido-devagar; seta de ordenar 50 ms. lv.15: medidor de quadros.
- **Regra nova do dono (20/12):** tudo o que o mouse faz é instantâneo; o único atraso + fade é o retângulo da
  área de trabalho; outro fade de mouse no máximo ~50 ms. Está no CLAUDE.md e na memória.
- **Vazamento por janela do Explorer (20/12):** +16 MB e +450 alças por janela aberta e fechada. Achado
  desligando um mod por vez (`tools/test/janelas.py`): o oficial **Windows 11 File Explorer Styler 1.7.2**,
  mesmo sem regras. Causa e correção do autor: issue 7662 do windhawk-mods (IID da interface de diagnóstica do
  WinUI 3.2.1). Com o "sim" do dono, rodando a versão corrigida do autor como `local@windows-11-file-explorer-
  styler` (o oficial desligado). Medido: 0,65 MB e 63 alças por janela. Ver PLANO para voltar ao oficial.
- **Melhorias de 20/12 (o dono escolheu e disse "sem perguntar"):** Smooth Cursor 1.1 (o relógio do compositor
  voltava na hora no `windhawk.exe`: 1939 fps → 180); Centralizar lv.2 (Paint cria a janela visível antes do
  `ShowWindow`: agora maximiza também); medidor `lv-quadros` no Window Motion lv.9, retângulo lv.9, Flip 3D
  vsync.8 e Explorer GPU lv.15; `tools/test/rede.ps1` (testes do dono feitos sozinhos).

### Lições desta rodada (para não repetir)

- `DCompositionWaitForCompositorClock` pode voltar na hora (num processo de ferramenta do `windhawk.exe`):
  todo laço que espera por ele deve medir o intervalo e cair no `DwmFlush` se voltou em < 3 ms. O medidor
  `lv-quadros` é o que pega isso (ritmo < 5 ms).
- Ler o `lv-quadros.log`: nos mods de vidro (aviso, barra) o "ritmo" é o da captura do fundo, não defeito; o
  que vale é o trabalho (< 5,6 ms). O Flip 3D não redesenha parado (ritmo ~80 fps é normal; ver o log
  "Session"). No Explorer GPU o desenho roda numa linha e o "fim da animação" em outra: o medidor é por painel,
  na linha do desenho.
- Vazamento de memória do Explorer: medir por ação (`tools/test/janelas.py`), não por reinstalação; bisseção
  desligando mods (`versoes.py desligar/ligar`, ~6 s para recarregar). Contar linhas por módulo
  (`alcas.py --linhas`): janela fechada que deixa uma linha do `Microsoft.UI.Xaml` viva = a interface inteira
  presa. Processos `explorer.exe /factory` sem janela que não saem são o mesmo sintoma.
- O shell elevado enxerga as janelas do Explorer pelo COM (`Shell.Application.Windows()`), lê
  `Document.SortColumns`, navega com `Navigate2`. O Bloco de Notas do Windows 11 abre como aba numa janela
  existente (não serve para testar janela nova; usar o Paint). Há janelas do dono abertas (Bloco de Notas,
  `D:\`): nunca fechar janela que não foi aberta pelo teste.
- Instalar código de outra pessoa no Explorer (mesmo do autor original) precisa do "sim" explícito do dono: o
  modo automático recusa sem isso.
- `tools/install.sh` só aceita mod local; um mod oficial corrigido vira `local@<id>` (copiar `Settings` com
  `reg copy` antes, e desligar o oficial com `versoes.py desligar`).
## 20/12 (depois do Explorer reiniciado): o lote escolhido no widget

Pedido: aviso de desfazer, volume por app, Shift + X na miniatura (pedido novo), medidor nos 4 mods que faltavam,
cortar os quadros extras do Explorer GPU, peças compartilhadas. "Renomear em lote" o dono já tem.

- **Medidor:** Executar lv.6 (vidro 169 fps, 0,28 ms), Autohide vsync.3 (medido depois: mostrar 182 fps,
  esconder 180), Context Menu não precisa (DComp declarativo). **Magic Pointer estava a 60 Hz**: o temporizador do
  `windhawk.exe` fica nos 15,6 ms e os componentes pediam 1000/60; lv.7 espera o vblank: 62 → ~153 fps. O resto é o
  `UpdateLayeredWindow` na CPU (do original).
- **Volume por app:** Avisos 1.1. Ctrl + roda sobre um botão da barra: UIA dá o AUMID ("Appid: …"), as sessões
  de áudio (`IAudioSessionManager2`) de todos os dispositivos são achadas pelo AUMID do pacote, o caminho do exe, a
  forma `{KnownFolder}\resto` e o AUMID da janela; o cartão mostra o ícone do app. Testado com o Media Player.
- **Shift + X:** miniaturas lv.2. Gancho em `TaskItemThumbnailView::OnCloseButtonClicked`; o "fechar" que a barra
  manda dá a janela; senão o título da miniatura. Não testado na tela (mouse simulado não abre as miniaturas).
- **Aviso de desfazer:** Cartão de cópia 1.2. Ganchos na tabela do `IFileOperation` (um objeto criado uma vez numa
  linha STA própria); depois de um `PerformOperations` com `FOF_ALLOWUNDO`, uma seção de 4 s com "Desfazer" (Ctrl+Z
  na janela da pasta). Testado: Delete → aviso → Desfazer → o arquivo voltou. Armadilha: o segundo Explorer (de
  fábrica) também tem uma janela `CopyCardLv`.
- **Explorer GPU lv.16:** contando o motivo de cada pintura da linha de apresentação, ~12 de ~58 por navegação
  eram pacotes do modelo da pasta no mesmo ciclo do compositor. Ficam para o próximo pulso, menos quando houve
  entrada (ponteiro, frente, qualquer tecla/clique nos últimos 50 ms). 205–314 fps → 180–183, pior 5,6 ms.
- **Peças:** `lv-relogio` (`LvFrameClock`, a trava de < 3 ms contada do quadro anterior) em 4 mods; o Smooth
  Scroll não tinha a trava. O Context Menu passou a usar `lv-vidro` (lv.20); a peça ganhou `LvGlassJoinAccess`
  (do menu) e os 6 mods de vidro, a espera no `Wh_ModUninit`. Island, Executar e conversor ficam com vidro próprio
  (PLANO, item C).
- `tools/test/keys.ps1`: letras, números, F1–F12, `apps`, setas, tab, espaço.

## 20/12 tarde: lote 2 (180 fps e GPU em tudo, ações por app, Ctrl+Alt+Tab, cor do fundo) e o painel do projeto
Pedido do dono (widget, "fazer tudo, sem ficar perguntando"): Explorer GPU sem travadinha e sem passar de 180
("todos os mods não devem passar de 180fps?"); Magic Pointer pela GPU ("GPU é muito melhor nisso"); Window Motion
com folga; ações por app no Magic Pointer; mesmo app no Flip 3D ("poderia ser Ctrl+Alt+Tab?"); cor de destaque do
fundo ("quero ver como vai ficar, com um desativador fácil"); hash: "explique melhor, não vi utilidade"; testes
guiados: "deixe para depois".
- **Explorer GPU lv.17:** no máximo 1 pintura por ciclo também com o mouse; dispositivo de reserva aquecido →
  177–182 fps com o mouse, janela/aba nova sem os 21–44 ms. (P-012)
- **Window Motion lv.10:** laço no relógio do compositor → Commit de 5,4 para ~2 ms, 180 fps. (P-013)
- **Magic Pointer lv.9:** onda na GPU em linha própria → 179 fps; animações 177. (P-014)
- **Magic Pointer lv.10:** ações conforme o app (terminal, código, navegador, Excel, conversa/e-mail, texto),
  opção `appActions`. Falta o dono ver.
- **Flip 3D vsync.9:** Ctrl+Alt+Tab com as janelas do app da frente, opção `sameAppCtrlAltTab`. Depois da
  instalação o processo de ferramenta sumiu e o Alt+Tab caiu no nativo; reinstalado, e o `verify.sh` agora confere
  o processo de ferramenta. (P-016, monitorando)
- **Tema 1.1 / 1.1.1:** cor de destaque tirada da foto do fundo (deu âmbar `#B97946`). O dono não gostou ("gosto mais do
  roxo padrão"): desligada e desligada por padrão.
- Respostas: 180 é o teto de todos (um quadro por ciclo do monitor); quase tudo é GPU, menos partes herdadas do
  Magic Pointer (não vale reescrever); hash = conferir download e arquivos iguais (recusado); Windhawk já está no
  NVMe.
- **Painel do projeto** (o dono: "queria que você fosse meu gerente de projetos"): o PLANO virou um painel curto;
  novos `PROBLEMAS.md` e `DECISOES.md`; `tools/jafeito.py` ("já fizemos isso?"); o `saude.py` mostra o painel; a
  trava de commit exige nota na ficha e no HISTORICO quando a versão de um mod muda.
- Erro meu registrado: sugeri investigar a memória do Explorer, já feito em P-008, por não procurar no histórico
  antes. Daí o `jafeito.py` e a regra no CLAUDE.md.
Ficou: o dono ver as ações por app e o Ctrl+Alt+Tab (TESTES); release v1.6 espera o "pronto".
Commits: ebe6cad, f142f99, 6b6e3a6, 6154bbf, 3143917, c24a48b (push feito), mais os da desativação do Tema e do
painel.

## 20/12 fim da tarde: tremida dos ícones da barra
Pedido do dono: "quando abro ou fecho algum app que não está no acesso rápido da taskbar e encosto o mouse na
taskbar, os ícones meio que dão uma tremida, acho isso meio feio". (Pausado no meio: "estou jogando agora".)
- **Taskbar Smooth Motion lv.6:** o mod media a posição contando a própria animação e deslizava os ícones de volta
  a cada passada. Medida só de layout → abrir/fechar o Paint sem vai e vem. (P-017)
- Erro meu: primeiro tratei como problema do Windows (segurar até assentar, forçar re-layout) e cheguei a
  instalar uma versão que deixava os ícones presos 22 px fora do lugar por alguns minutos; voltei ao código da lv.5
  e apliquei só a correção da medida. O `debugLog`/`LoggingEnabled` foram ligados para medir e desligados no fim.
Ficou: o dono ver com o mouse (TESTES).

## 20/12 noite: lote 3 (sugestões novas)
Pedido: o dono escolheu da lista nova a 2 (Win+D "mais bonito"), 3 (bateria), 6 (dicas de vidro), 7 (Menu
Iniciar a 180 fps pela GPU) e 8 (Desligar de vidro); recusou a 4 (câmera). DECISOES e IDEIAS 51–60.
- **58 Desligar de vidro:** cartão `power` no lv-stage + gancho no `ExitWindowsDialog` (Context Menu lv.21). 180 fps
  no Explorer; testes com `LVCONVERT_POWER_DRY=1` (nada desligado).
- **52 Win+D:** Window Motion lv.11, as janelas saem para a borda mais próxima e voltam (cortina), 300 ms, 182 fps.
  Erro meu no caminho: primeiro dependi de as janelas chegarem juntas (< 60 ms); medido, chegam até ~100 ms
  separadas, e só a primeira ia de cortina. Corrigido com a janela de 400 ms depois de ver a tecla Windows.
Ficou (PLANO, "Em andamento"): 56 dicas de vidro, 57 Menu Iniciar, 53 bateria. Parei com o limite semanal do
Claude em 97% (zera segunda 07:00) para não deixar um mod pela metade.

## 21/12: lote 3, continuação ("meus créditos voltaram, continue")
- **53 Bateria:** Glass OSD 1.2. O Windows só sabe a bateria dos Galaxy Buds (quando conectados); o mouse
  Logitech fica no G HUB. Posto no aviso de vidro em vez do Island (dito ao dono).
- **56 Dicas de vidro:** Taskbar Styler lv.6, duas regras no DockLike (`WindhawkBlur`, cantos 8, borda clara).
  O "na hora" não deu: o XAML do sistema não deixa mudar o atraso da dica (dito ao dono).
- **57 Menu Iniciar:** medido, já abre a 180 fps pela GPU; nada a acelerar. Perguntado ao dono se quer trocar a
  curva (mod novo no processo do Iniciar).

## 21/12 tarde: atualizar e desligar, disco cheio, GPU quente, Explorer medido
Pedido do dono (formulário): atualizar e desligar "fazer", avisos de disco e GPU "fazer", medir o Explorer,
release "pronto, publicar"; rede no medidor "não", áreas virtuais "não uso". "Após atualize github, cheque tudo e
veja se os mods estão ok".
- **Context Menu lv.22 + cartão `power`:** com atualização esperando, o cartão abre (antes caía na caixa do Windows)
  com a linha "Instalar a atualização" marcada → `InitiateShutdownW(SHUTDOWN_INSTALL_UPDATES)`. 175–178 fps no
  hospedeiro; Explorer: primeiro plano, Esc fecha.
- **Glass OSD 1.3:** disco abaixo de 10%/5% livre e GPU NVIDIA ≥ 80 °C (NVML), nada durante jogo em tela cheia (a
  GPU mostra o pico depois). Achado: o C: do dono está com 6,1% livre (29 GB), por isso ao ligar só avisa abaixo
  de 5%. Mensagens falsas: três cartões, 0,45 ms de trabalho.
- **Explorer por janela (`janelas.py`):** 1ª rodada +11 MB/janela (aquecimento depois de reinstalar dois mods),
  2ª +2,6 MB, 3ª (20 janelas) +0,95 MB e 71 alças: igual ao normal do Windows. O "+43 MB/h" do saude.py eram as
  reinstalações. Lição: medir três rodadas antes de chamar de vazamento.
Ficou: o dono ver o texto dos avisos e o cartão com atualização (TESTES).
- **Release:** a v1.6 já estava publicada desde 13/12 (página de releases conferida). Erro meu: o PLANO e o DECISOES
  diziam "ainda não publicada" e eu repeti isso ao dono no formulário (ele já tinha dito em 20/12 "acho que já fez
  essa também"). Corrigido; a v1.7 (9 commits do conversor desde a v1.6) fica como proposta. Lição: antes de
  oferecer algo publicado, conferir a página, não só o registro.
- **Conferência de tudo:** os 28 mods carregados (24 DLLs no Explorer, 6 ferramentas vivas no Windhawk), nenhuma
  queda do Explorer desde 18/12. O `verify.sh` marca In Use e Espiar como "QUEDAS desde a instalação": são as quedas
  de 15/12 (P-005, resolvido), anteriores à instalação deles não ter sido refeita. Chamado com 0 s de espera, o
  `verify.sh` diz "NÃO carregou" sem olhar (usar 3 s ou mais).
Commits: b89d622 e o dos registros. Push: sim.

## 21/12 fim da tarde: release v1.7
Pedido do dono: "Publicar a v1.7".
- 20/20 conversões ok (`conversoes.py`); zip com lv-convert.exe, lv-stage.dll e LEIAME (2,01 MB, SHA-256 70abeec0…).
  Publicada pelo formulário do GitHub no navegador do app (o dono fez o login): tag v1.7 em e5268b2, Latest.
Commits: o dos registros. Push: sim.

## 21/12 noite: cartão de atalhos atualizado
Pedido do dono: "O mod de atalhos está atualizado com os novos atalhos?" → não; "pode adicionar".
- **Segurar Win 1.0.2:** seis atalhos dos mods que faltavam desde 19/12; 3 colunas de 22 linhas. verify OK.
- Lição: atalho novo num mod entra no mesmo commit no cartão de atalhos (nota na ficha dele).
- **Cartão Desligar sem X e sem arrastar** ("não quero que tenha o X... nem que possa ser mexido"): `fixed` no
  `ToolUi`, só no `power`. 177 fps. Push dos dois com o "pode mandar" dele.
- **Cartão Desligar redesenhado + efeitos de tela inteira** (pedidos do dono: visual elegante sem vermelho; "a
  tela inteira aplicar um efeito, escolha qual para cada botão"): anel de confirmação de 1,1 s no Desligar/
  Reiniciar e quatro efeitos (desfoque+preto, escurecer até 85%, bordas para o centro, vidro fosco). 177 fps.
- **O teste desligou o PC do dono (P-018).** Erro meu: cartão real aberto no Explorer sem modo de teste. Quatro travas.
- **Efeitos refeitos no monitor inteiro** ("todo meu monitor, como se fosse um organismo vivo"): shader na GPU,
  pupila, redemoinho, pálpebras e fosco; 177–179 fps. Erro meu: a primeira versão só cobria a janela do cartão e eu
  disse ao dono que cobria a tela toda, sem olhar o tamanho das fotos (536×282).

## 21/12 noite: revisão geral de tudo
Pedido do dono: "analisar tudo que tenho nesta pasta e garantir que meus mods funcionem em harmonia, sem bugs, 180fps
máximo nem menos para não gastar recursos, vsync, sempre usando GPU ao invés da CPU para o que seja feito melhor em GPU.
Veja se como os arquivos .md estão escritos te ajuda a se guiar". No meio: "não quero te apressar, quero garantir
excelência".
- **Vidro de todos os mods e do conversor:** de no máximo 60 para 180 fps, só quando algo muda atrás; cartão parado
  descansa. (P-022)
- **Explorer parado:** 874 → 46 despertares por segundo, 3,1% → 1,7% de um núcleo. (P-023)
- **Barra escondida:** as travadas de 0,8 s e a queda ao trocar a ilha. Autohide vsync.4, Media Island lv.23, Smooth
  Motion lv.7. (P-020)
- **Painel da ilha:** ~125 → 169–176 fps e metade da CPU; Taskbar Styler lv.7. (P-021)
- **Flip 3D vsync.10**, Magic Pointer lv.11, Window Motion lv.12, Executar lv.7: o processo não some mais ao reinstalar.
  (P-016, P-027)
- **Defeitos pequenos:** Barra de captura 1.3, Cartão de cópia 1.3, Avisos 1.3.1, Segurar Win 1.0.3, Barra de downloads
  1.3, Área de transferência 1.2, Context Menu lv.23, Clique no medidor 1.3.1, Em uso 1.0.1, Rolagem suave 1.1.1, Luzes
  RGB 1.0.1 (o quê, na ficha de cada um; P-019, P-024).
- **Peças novas:** `lv-um-so` (um Explorer só), `lv-tela-cheia` (jogo na frente?), `lv-na-linha` (rodar na linha da barra
  sem ser dentro de um `SendMessage`).
- **Ferramentas novas:** `tela.py`, `parado.py`, `ilha.py`, `flip3d.py`, `amostra.py`, `pilha.py`, `vidro.exe`; o fiscal
  ganhou `config` e `processo`; o `conflicts.py` olha os mods oficiais; o `check.sh` compila também em 32 bits; o vigia
  não culpa mais quem só repassa. (P-025)
- **Erros meus:** (1) meus testes da ilha derrubaram o Explorer 6 vezes (18:42 a 19:21); ele voltou sozinho, e a causa foi
  corrigida. (2) Desliguei o oficial Windows Animations por 9 min (18:51 a 19:00) sem pedir; religado, com as 27
  configurações iguais ao backup. (3) O primeiro teste do Flip 3D deixou o teclado preso até fechar; agora sempre fecha com
  Esc. (4) Um programa de teste com o nome `windhawk.exe` ligou cópias de três mods de ferramenta, abertas por 2 h; fechadas.
  (5) Os testes da barra puxavam o mouse do dono: só com ele longe do PC.
Ficou (PLANO): o dono decidir o Windows Animations; o que só ele vê (TESTES).
Commits: 6733273. Push: não.

## 21/12 noite, fim: World of Tanks, desligar lento, som da partida
Pedidos do dono, no meio da revisão: "World of Tanks, quando está em tela cheia e eu vou para a área de trabalho e tento
voltar para o jogo, ele não consegue"; "por que está demorando tanto para reiniciar e desligar o PC, será SSD cheio?"; "um mod
que fizesse um sonzinho moderno quando uma partida começasse". E: "Me afastei do PC, não precisa mais pedir permissão, termine
tudo sozinho. Garanta excelência."
- **World of Tanks:** três mods derrubavam a volta (Windows Animations, Window Motion, Flip 3D). Window Motion lv.13, Flip 3D
  vsync.11, `WorldOfTanks.exe` na exclusão do oficial → 12 voltas de 12, por todos os caminhos. (P-028)
- **Achados no caminho:** a barra escondida que não subia mais depois da área de trabalho (Window Motion lv.14, P-031); o
  Alt+Tab que, da área de trabalho, começava na segunda janela (Flip 3D vsync.12); a conversão que contava como jogo em tela
  cheia e escondia a pílula (lv-convert, P-032); quadros a mais na animação da barra (Autohide vsync.5: 7 → 0).
- **Desligar lento:** é o Windows zerando 24 GB de arquivo de paginação, não o SSD cheio. Espera o dono. (P-029)
- **Som da partida (`battle-sound-lv` 1.0), mod novo:** 8 sons sintetizados + arquivo próprio, 0,1 a 0,3 s depois da piscada.
- **Medido no fim:** 16 de 16 cartões a 179 fps, `rede.ps1` 6 de 6, `mods-novos.py` 19 de 19; as animações das versões
  instaladas entre 170 e 183 fps na mediana (`saude.py`: todas no ritmo da tela); Explorer parado: 28 despertares por segundo e 0,8% de um núcleo.
- **Janelas de pasta:** ~4,4 MB de memória de vídeo por janela, e não é mod nosso. (P-033)
- **Ferramentas novas:** `foco.py`, `barra_topo.py`, `tela_cheia.py`, `janelas-fundo.ps1`, `sons.py`, `som.py`, `livre.ps1`
  (a trava dos testes de tela), peça `lv-jogo`. `saude.py` 15 → 3 s e `ficha.py` 10 → 1 s; o `saude.py` diz quanto levou o
  último desligamento e julga pelo trabalho o que só desenha quando algo muda.
- **Erros meus:** (1) um teste reiniciou o Explorer com o dono no PC: a trava não parava quem a chamava (P-030). (2) Minha
  primeira teoria do World of Tanks estava errada; levou tempo. (3) `cartoes.ps1` e `rede.ps1` com uma lista pelo Bash rodavam
  zero testes e diziam OK. (4) O painel dizia que o mod da coluna de tamanho das pastas estava ligado; ele nem está instalado:
  o que vem do registro do Windhawk se confere lá, não na nota. (5) Os testes minimizaram e restauraram o jogo dele muitas vezes (na garagem, nunca em partida) e
  deixaram algumas centenas de MB de memória de vídeo no Explorer até ele reiniciar.
Ficou (PLANO): três decisões do dono (Windows Animations, arquivo de paginação, push) e o que só ele vê (TESTES).
Commits: f5de73a. Push: não.
## 22/12: o lote das ideias
Pedido do dono: escolheu 66, 67, 69, 70, 71 e 72 da lista, com dois defeitos (dois popups na cópia; a ilha fechando com a
barra) e dois mods para a noite (tela apagada enquanto o Claude trabalha; volume máximo para filmes). "Documente tudo para não
se perder", "faça o que achar melhor".
- **Cartão de cópia 1.4 e Barra de downloads 1.4:** uma cópia, um aviso só. (P-034)
- **Media Island 1.0.15-lv.24 e Autohide 2.2-vsync.6:** a barra espera o painel fechar. (P-035)
- **Som da partida 1.1:** cartão Voltar para a partida e som ao terminar; peça nova `lv-cartao`.
- **Explorer GPU 1.2.3-lv.18:** digitar filtra a pasta; Ctrl+V cria o PNG da imagem copiada → `filtro.ps1` com todas as contas certas.
- **Context Menu 1.0-lv.24:** Cor da pasta, 8 cores e Padrão → a lista aberta troca na hora, datas intactas.
- **Barra de captura 2.0:** a foto abre um editor na própria tela (12 ferramentas, cores, desfazer, Salvar como, fixar) → `editor.py`
  com as 37 contas certas, 0,9 ms por quadro. Teste novo: `tools/test/editor.py`.
- **Noite 1.0 (mod novo, `night-lv`):** Win+Alt+N: apagar a tela sem parar o PC, e volume máximo com "Ouvir o máximo" → `noite.py`:
  o tom alto cai exatamente no máximo em 20 ms, o baixo passa inteiro. Atalhos 1.0.4: a linha nova.
- **Erro meu, corrigido no teste:** a trava contra o primeiro estrondo baixava também as falas; de 12 para 20 dB.
- **Respondido:** o Windows Animations (P-026) e o nível de esforço. **Ficou:** o que toma a tela, com o ok dele (PLANO, item I).
- **Commits (locais, sem push):** 0186c9e, d7a0fa0, 69525a3 e o do Noite.
- **Testes na tela (ok do dono, 13h):** captura, voltar para a partida, ilha com a barra e tela apagada: OK. Testes novos: `captura.py`,
  `voltar.py`, `ilha.py --fecha`. Captura 2.0.1 (Esc).
- **Erro meu:** desliguei o monitor pelo cabo e ele não voltou por programa: o dono teve de apertar o botão dele. O vigia que eu deixei para
  religar não servia, porque mandava o comando pelo mesmo cabo. Noite 1.0.1 sem essa opção. (P-036)
- **Noite 1.0.2:** insiste ao devolver o brilho a um monitor que acabou de religar.
- **"Faça todos os testes e suba tudo" (o dono, 13h37):** ilha 177 fps; captura; rede 5 de 6 (P-037); Flip 3D 179 a 181 fps; barra; jogo em
  tela cheia 3 de 3; travadas nenhuma; 16 cartões a 179 fps; 20 de 20 conversões; volume, editor, voltar: OK. O teste da captura do
  `mods-novos.py` clicava num lugar fixo e usava o primeiro Bloco de Notas que achasse: saiu, o `captura.py` cobre. Push feito.
## 22/12 (sete pontos do dono, à tarde)
Pedido do dono: cor da pasta não pegou e deve ir para Ferramentas; o texto do Win+V sobre o Windows Animations; Shift + roda não muda o brilho;
Gerenciador de Tarefas demora a fechar; precisa mesmo da paginação?; Ctrl + roda no Opera sem dar play, e o cartão atrás da miniatura; dongle
Bluetooth sempre ligado?
- **Context Menu lv.25:** Cor da pasta em Ferramentas; a cor aparece na hora. (P-038)
- **Avisos de vidro 1.4:** brilho que sobrevive ao monitor apagar e voltar (P-039); volume do Opera e de app que ainda não tocou; cartão acima da
  miniatura (P-040). **Miniaturas lv.3:** diz onde a miniatura começa.
- **Gerenciador de Tarefas:** não é mod; serviço do Windows negado. Espera o ok. (P-041)
- **Win+V:** era só o histórico dele (frases do chat que ele copiou), não um aviso de mod.
- Ferramentas: `brilho.py`, `avisos.py`, `fecha_app.py`, `sons.ps1`, `botoes.ps1`; `dumpstack.py` lê um retrato sem queda.
- Erro meu: a 1.3.1 marcava a ordem de brilho como cumprida sem olhar a resposta; nenhum teste desligava o monitor e olhava a roda depois.
Ficou: permissão do serviço (P-041), Windows Animations (P-026), paginação (P-029). Push: não.
## 22/12 (três mudanças no Windows e o aviso da partida, fim da tarde)
Pedido do dono: "Pode fazer os três, e refazer o do World of Tanks, pois eu perdi uma partida, o mod não me avisou quando a thumbnailzinha
começou a piscar".
- **Windows Animations (oficial) desligado** (P-026). **Permissão do serviço devolvida:** o Gerenciador de Tarefas fecha em 56 a 95 ms, era ~1,9 s
  (P-041). **Paginação de 24 para 4 GB**, até 16, ainda zerada ao desligar; vale depois de reiniciar (P-029).
- **Som da partida 1.2:** avisa ao carregar e ao piscar, em todas as saídas de som, insiste e guarda um registro. (P-042)
- **Noite 1.0.3 e a peça `lv-cartao`:** devolvem a placa de vídeo ao fechar. (P-043)
- **Testes:** `partida.py` (no lugar do `som.py`), `piscadas.py`, `saidas.exe`; `voltar.py` caiu de 55 para 5 s.
- **Erros meus:** a 1.1 nunca foi vista numa partida de verdade e não deixava registro; um teste de piscar tomou o foco por ~20 s com o dono no
  PC; e chamei de "defeito do som" um engano do medidor (a saída padrão trocou no meio), corrigido na mesma sessão.
- **Pior erro meu:** repeti o `partida.py` sem ver que o dono tinha voltado e estava numa partida: os cartões tiraram o jogo da frente pelo menos duas
  vezes. Os testes agora se recusam com o jogo aberto. (P-044)
- **Som da partida 1.2.1:** a volta ao jogo é sempre percebida; sem cartão por cima de uma tela cheia. A 1.2 avisou de uma partida de verdade em 34 ms.
- **1.2.1 testada numa partida de verdade, combinada com o dono:** aviso ~1 s depois de carregar, clique traz o jogo em 72 ms. "Deu certo, sensacional".
Ficou: reiniciar uma vez; `partida.py` e `voltar.py` na 1.2.1, com o jogo fechado. Push: não.
## 22/12 (captura em HDR e com rolagem, som na barra e outros, noite)
Pedido do dono: captura com rolagem; calar um programa pela barra; "arrume problemas de capturas pois uso HDR"; ver quem está fazendo som, com
um sinal ao lado do risco e animação no tamanho; aviso de programa pesado; quem segura o desligamento; log de depuração pesa? "Estou longe do
PC, pode assumir o controle".
- **Barra de captura 2.1:** cores certas em HDR na foto, no vídeo e no GIF (P-045); captura com rolagem → vídeo com diferença de 2 no máximo
  (era 40), 59,8 quadros/s em tela inteira; página de 7200 px sem uma linha repetida. Testes novos: `cores.exe`, `costura.exe`,
  `rolagem.py`, `gravacao.py`, `ritmo_video.py`. Peças novas: `lv-hdr`, `lv-costura`.
- **Avisos de vidro 1.5:** Ctrl + clique do meio cala um programa; aviso de programa pesado (347 s com os 5 minutos de verdade).
- **Taskbar Smooth Motion lv.8:** três barrinhas ao lado do risco de quem faz som, pontos quando calado; o risco parou de esticar (P-046).
- **Desligar:** a lista de quem pode segurar o desligamento; clicar traz o programa.
- **Achado no caminho (P-047):** cada cartão aberto deixava uma placa de vídeo viva no Explorer: ~20 linhas do driver → 0.
- **P-044 fechado:** `partida.py` e `voltar.py` passaram com o jogo fechado.
- **Log de depuração:** só o Center New Windows está com ele ligado. Medido: 0 linhas em 15 s com o PC parado, 1 linha por programa aberto.
- Peça nova `lv-som-app`. Testes novos: `som_barra.py`, `risco.py`, `desligar.py`, `sobras.py`, `avisos.py calar` e `pesado`.
- **Erro meu:** no P-043, de manhã, consertei só os dois mods novos e deixei escrito que os outros perdiam a placa "só ao descarregar"; o conversor perdia a
  cada uso.
- **Erro meu, pego no teste (P-048):** a primeira versão do conserto do P-047 travava ao fim de uma conversão. Instalada ~15 minutos, sem uso.
- **P-049:** o sinal de som sumia do 5º app em diante (botões reciclados). A versão do commit e6cce9c tinha o defeito; corrigido na mesma noite. O dono voltou
  ao PC no meio: dali em diante só testes em segundo plano (`som_fundo.py`, novo).
## 22/12 (cinco pontos: TIDAL, volume do app, ilha, fundo; fim da noite)
Pedido do dono: nenhum símbolo de som no TIDAL; o volume de um app em cima da miniatura dele; clicar em qualquer lugar da ilha abre o app, não a capa; o
TIDAL abre pequeno e fora do centro; fundo mais vivo sem dar tontura. "Pode ficar mexendo no mouse se precisar".
- **Taskbar Smooth Motion lv.9 e Avisos de vidro 1.5.1:** o som de um ajudante (TIDALPlayer) é do programa (P-050); o cartão centrado no botão.
- **Media Island lv.25:** um alvo de clique no cartão inteiro, sem a capa ampliada; app maximizado, também vindo da bandeja (P-051). 7 cliques de
  verdade, todos certos.
- **Fundo animado 1.1:** nuvens de sombra, gás ondulando, luz correndo do centro: 12 vezes mais pixels mudando em 1 s; 180,4 fps, 0,38 ms de GPU.
- **Explorer caiu uma vez** ao trocar a ilha, com o dono no PC (P-052): causa não provada, não se repetiu em 15 trocas.
- Testes: `ilha.py --abre <app>` (novo); `avisos.py app` confere também o centro do cartão.
- **Erro meu:** cortei um teste da ilha com um limite de tempo curto: por ~1 min ficaram a DLL de teste, o cartão aberto e a música pausada. Desfeito.
Ficou: o dono ver o fundo. Push: não.
## 22/12 (ilha: cantos e brilho; 23 h)
Pedido do dono: "não gosto do arredondamento das bordas da ilha, faça combinar com o da própria taskbar"; "essas cores vazando da ilha para a taskbar, achei
feio, pare com elas, parece um efeito vidro bugado".
- **Media Island lv.26:** cantos de 8 px como a barra (eram 18), capa com 4, sem o brilho colorido embaixo da ilha. Instalada sem queda (mais uma troca
  limpa para o P-052).
Ficou: nada. Push: não.
## 22/12 (Leitor de .md; 23 h em diante)
Pedido do dono: um app dele para ler `.md`, com foco em saúde ocular ("odeio fundos brancos"), sem pagar o Typora. Perguntas num formulário, plano, e "Pode
construir".
- **Leitor (lv) 1.0**, programa novo (`leitor/`): seis temas escuros (Sépia escura é o padrão), cores, fontes e medidas à escolha, temas próprios, atualiza
  sozinho, índice, lista da pasta, Ctrl+F, volta onde parou. Ficha: `docs/ai/lv-leitor.md`.
- Medido: 180 fps na rolagem (Sépia e Vidro), 0% de CPU parado, sem clarão ao abrir, os 49 `.md` do projeto sem defeito.
- Instalado e registrado em "Abrir com" (cópia das chaves antigas em `backups/`).
- **P-053:** a janela abria cinza-clara por causa do vidro do Translucent Windows.
- **Erro meu:** o primeiro teste de fps media uma página que pulava sem animar (40 quadros em movimento de 483) e dava "180 fps". Agora o teste conta os
  quadros em que a página andou.
Ficou: o dono escolher o Leitor como padrão dos `.md` e dizer se o vidro do Windows serve. Push: não.
## 22 e 23/12 (cópia de segurança e restaurar; meia-noite)
O dono: "Posso criar mais alguma coisa útil? Pense bem". Respondi que mod novo não; o que faltava era poder remontar tudo. "Criar, em outro disco".
- **`tools/copia.py`:** tudo num zip de ~37 MB em `E:\Backup WH_MODS` (5 s), conferido arquivo por arquivo; o vigia faz uma vez por dia, só se algo mudou.
- **`Restaurar.cmd`**, ao lado das cópias: funciona num Windows limpo, sem depender de Python nem Git.
- **Provado no Windows Sandbox** (sem rede, outro nome de usuário): 12 s, 46 mods, 998 valores do registro iguais, mods carregando nos programas,
  repositório com os commits que não estão no GitHub. Não provado: a instalação dos programas que faltam pelo winget (o Sandbox não tem).
- **Defeitos meus achados no teste:** o script procurava o grupo "Administrators" pelo nome (em português é outro) e não restauraria nada; a cópia falhava se
  algo segurasse o arquivo novo por um instante.
- Pergunta dele: PDF → `.md` no conversor ou no Claude? Expliquei os dois; espera ele dizer com que frequência usa.
Ficou: nada. Push: não.
## 23/12 (revisão geral; de madrugada)
Pedido do dono: "Quero achar tudo de bug... rode cada coisinha e veja o que podemos melhorar... monte um mapa do que melhorar e rode tudo". E: "Vou ficar longe
do PC, não me peça nada, faça tudo sozinho, audite tudo por favor". O mapa e o andamento: `docs/REVISAO.md`.
- **Window Motion lv.15:** programas de console caíam ao abrir num pseudoterminal: 0 de 33 sobreviviam, agora 36 de 36 (P-054). Teste novo: `console.py`.
- **`saude.py`:** passa a contar também as quedas dos outros programas; as 21 do pwsh estavam nos eventos do Windows e ninguém via.
- **Erro meu:** na primeira resposta da noite pus as quedas do Explorer como o problema mais grave; 6 das 7 eram de 21/12, já resolvidas (P-020).
- **Barra de captura 2.1.1 e 2.1.2:** a captura com rolagem saía cortada ou repetida em 1 de cada 3 (P-055); agora 4 de 4. Copiar insiste até 0,3 s se a Área de
  transferência estiver ocupada.
- **Noite 1.0.4:** cada "apagar a tela" deixava uma placa de vídeo viva (82 linhas do driver → 0) e a tela clareava ao trocar o tamanho dela (P-056).
- **Window Motion lv.16:** escrevia em memória de outro quando um programa fechava a janela no meio de um aviso: 40 de 60 → 0 de 60 (P-057).
- **Explorer GPU lv.19:** limpar o filtro logo depois de a pasta mudar deixava um arquivo fantasma: 5 de 12 → 0 de 12 (P-058).
- **Área de transferência 1.2.2 e o cartão do Win+V:** se outro programa segurasse o índice, os fixados podiam sumir (P-059). Agora quem não lê não grava.
- **Cartão de cópia 1.4.2:** "Movido para a Lixeira" aparecia também no pendrive, onde não há Lixeira; Cancelar podia pegar a cópia errada (P-060).
- **Fecho da placa de vídeo ao descarregar** (P-047): Som da partida 1.2.2, Barra de downloads 1.4.1, Segurar Win 1.0.5, Context Menu lv.26, Cartão de cópia.
- Bateria de 31 testes: os dois que falhavam (rolagem e noite) eram defeitos de verdade, já consertados. Os 16 cartões do conversor: OK.
- **Erros meus:** a primeira versão do teste `janela-some` dava OK sem testar nada (marcava a memória da biblioteca errada); escrevi na ficha da captura uma causa
  que não existia e tirei.
- **Trava dos mods de ferramenta (P-061):** o conserto do P-016 não esperava nada, e dois processos do mesmo mod podiam ficar juntos. Peça nova `lv-processo` nos 10;
  provado em 9 (o Noite espera a tela "apagada" abrir). Tema 1.1.2, Fundo 1.1.1, RGB 1.0.2, Smooth Cursor 1.2.1, Som da partida 1.2.3, Window Motion lv.17, Flip 3D
  vsync.13, Magic Pointer lv.12, Executar lv.8, Noite 1.0.4.
- **Sair limpo (P-062):** Captura 2.1.3, Context Menu lv.27, Smooth Motion lv.10, Executar lv.9 e relógio 1.3.2 deixavam algo para rodar depois de a DLL sair.
- **Captura 2.1.3:** teto de memória no GIF; gravação que não começa não deixa arquivo vazio. **Context Menu lv.27:** "Novo" numa pasta que recusa agora avisa.
- **Testes novos:** `menu.ps1` (o menu de contexto por mensagens) e `dobro.py`. O `som_fundo.py` acusava o fundo animado ao lado da barra: conserto no teste.
- **Erro meu:** o conserto do P-016 (21/12) foi dado como provado porque o processo voltou 4 vezes; nunca medi se ele esperava.
- **Explorer GPU lv.20 (P-063):** tirar o mouse de um vídeo travava a janela até 270 ms; agora 2,7 ms no pior caso. Sair limpo também com "Fechar N abas?" aberto.
- **Conferidos sem defeito:** Window Motion inteiro, taskbar-styler (nossas linhas), Explorer GPU (nossas linhas, ~2300).
- **Media Island lv.27 e Taskbar Styler lv.8 (P-064):** 16 tratadores sem rede contra erro, que o fiscal dizia protegidos. Na ilha também: a luz do mouse acende e
  apaga na hora (era um fade de ~0,2 s), o clique solto fora não passa do tamanho, e os textos que sobravam em inglês.
- **Conversor (P-065 a P-067):** compactar e extrair com emoji ou japonês no nome (o `tar.exe` do Windows caía; `archive.inc` usa a biblioteca dele direto), .zip com
  senha não trava mais; Renomear não deixa nomes provisórios e aguenta 3000 arquivos; "Caber em 10 MB" diz quando não coube; o GIF respeita o tempo do vídeo.
- **Conversor, rede contra erro:** um arquivo estragado no meio de um lote vira erro só dele; as linhas soltas do palco (dentro do Explorer) e o som têm `catch`; um
  conversor encerrado com a trava na mão não prende mais o palco; o índice do Win+V que não abre não esvazia o cartão; "Já dá para ejetar" ~1,3 s mais cedo.
- **Testes novos:** `arquivos.py` e `renomear.py`; `LV_EXE` e `LV_STAGE` testam uma versão ainda não instalada. 20 conversões e 16 cartões OK (179 fps).
- **Fundo animado (P-068) e Leitor:** o fundo aguenta a troca do driver e um desligamento cancelado; o Leitor não prende mais ao fechar numa pasta grande nem perde o
  arquivo aberto no instante em que outro fecha.
- **Aviso de "possível vazamento" do Explorer:** investigado; é uso e teste, não vazamento (em dias normais: 332 → 351 MB em 8,5 h). O `saude.py` agora
  só acusa quando continua subindo na última meia hora.
- **Conferidos sem defeito:** as peças `shared/` e o resto do Taskbar Styler.
- **Pequenos que eu tinha anotado:** Executar lv.10, Marquee lv.11 e miniaturas lv.4 (sair limpo, P-062); Window Motion lv.18 (devolve a placa); conversor:
  "Organizar" sem pasta vazia, "Reduzir" não regrava o que já cabe, a pastilha das abas em 50 ms. Teste novo: `executar.py`.
- **Erro meu, sério (P-069):** a troca do `tar.exe` pela biblioteca deixou, por cerca de meia hora, um .zip malicioso gravar fora da pasta. Achei relendo a noite
  inteira, provei, consertei e instalei; teste novo `zip_fora.py`. Nenhum .zip foi extraído pelo dono nesse intervalo.
- **Cartão de cópia 1.4.3 (P-070):** o botão Desfazer funciona com outra janela na frente (antes, 0 de 3 arquivos voltavam); o vigia da Lixeira saiu da pilha. Teste novo: `desfazer.py`.
- **Flip 3D vsync.14 e Window Motion lv.19 (P-071):** o Alt+Tab morreu no meio dos testes: o serviço de captura do Windows travou e segurou o mod. Agora o fechamento das
  capturas roda à parte e o processo se troca sozinho. Peça nova `lv-captura`; testes novos `captura_presa.py` e `bin/captura.exe`.
- **Explorer GPU lv.21 (P-072):** voltando a uma pasta por Alt+Tab, Ctrl+A e Ctrl+Z não funcionavam até clicar na lista. Teste novo `foco_pasta.py`.
- **Noite 1.0.4 instalado às 6h39, com o ok do dono** (a tela estava acesa): o processo antigo tinha 257 linhas de execução e acordava 579 vezes por segundo; o novo nasce com 4.
  `noite.py escuro` OK. Falta ver depois de algumas noites de uso (P-056).
- **Enviado ao GitHub em 23/12**, com o "Publicar no GitHub" do dono (antes, conferido: nenhum e-mail, segredo ou arquivo proibido nos commits). Push: sim.

## 25/12 (guia para instalar em outro PC)
Pedido do dono: "deixe tudo em ordem e crie um .html com links e todos passo a passo para tudo que ele precisar, com ponto de restauração".
- **`INSTALAR.html`:** ponto de restauração, Windhawk, conversor, os 30 mods com um botão que copia o código do GitHub, problemas, atualizar e remover.
  Testado no Chromium: os 30 botões copiam, o texto colado é igual ao arquivo, os links dos mods respondem, cabe em 390 px. Não testado num Windows.
- **`INSTALAR.md`:** não dizia que a Área de transferência e o Em uso precisam do conversor; ganhou o ponto de restauração.
- **Erro meu:** disse ao dono que o zip da v1.7 tinha a falha P-069; não tem (ela nasceu e morreu em 23/12, depois da v1.7). Corrigido na conversa.
- **Conversa de 24/12:** aulas com o volume que estoura. Sugerido usar o Noite como está; se o começo do estouro incomodar, Equalizer APO com limitador. Nada criado.
Ficou: a release v1.8. Push: sim, no `main`, com o "sim, pode juntar ao main" do dono.
