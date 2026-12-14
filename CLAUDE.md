# WH_MODS: a rede (lv)

> **Trabalho em andamento: leia `docs/PLANO.md` primeiro** (itens pedidos,
> como fazer cada um e o estado).

Mods do Windhawk e o conversor `lv-convert`, feitos para funcionarem juntos
como uma rede. Autor: Lovama (github.com/Lovama/WH_MODS, público). O dono
fala português do Brasil: toda a interface e as respostas em pt-BR.

## Regras do dono (valem para tudo)

- **180 Hz, nem mais nem menos.** Monitor de 179,961 Hz (RTX 3060). Todo
  quadro preso ao vsync/relógio do compositor; movimento calculado pelo tempo
  do quadro, nunca passos fixos de 16 ms nem `SetTimer`. Um laço que gira
  sem esperar (milhares de fps) também é erro: veja o `RunLoop` do conversor.
- **GPU sempre que possível** (D3D11 + D2D + DirectComposition). Trabalho de
  conversão pesado vai para a CPU, só onde a GPU não ganha (veja abaixo).
- **Sem mola.** Animações devagar-rápido-devagar (`EaseInOut` cúbico) com um
  leve fade. Nada de overshoot ou bounce.
- **Ponteiro instantâneo.** Hover aparece e some no mesmo quadro; nunca fade.
- **Tamanhos nativos do Windows.** Texto 12–14 px Segoe UI Variable a 100%;
  nunca aumentar a interface.
- **Vidro ao vivo** (captura WGC + blur D2D), com `WDA_EXCLUDEFROMCAPTURE`;
  nunca congelar o fundo numa imagem.
- **Qualidade máxima** (sombras, filtros, blur): a GPU sobra.
- Nada que apague dados sem volta: Lixeira, `FOF_ALLOWUNDO` (Ctrl+Z na pasta)
  ou uma cópia nova ao lado do original.

## Como trabalhar aqui

- Compilar e instalar eu mesmo, depois de cada mudança:
  - mods: `tools/check.sh <mod>` e `tools/install.sh <mod>` (pelo Bash, que
    está elevado; o `bash` do PowerShell é o WSL e falha). O install grava os
    padrões das configurações novas.
  - conversor: `tools/build-converter.sh` (gera `lv-convert.exe` e
    `lv-stage.dll` em `%LOCALAPPDATA%\Programs\lv-convert`).
- Antes de mexer no registro de um mod, exportar a chave para `backups/`
  (só local, no `.gitignore`).
- Achar código sem ler arquivos inteiros: `python tools/where.py <nome>` (onde é
  definido) e `python tools/where.py -f <arquivo> [filtro]` (sumário com linhas).
- Testes: as ferramentas ficam em `tools/test/` (README lá; `tools/test/build.sh`
  compila stagehost, hoverat e readprog). Não recriar no scratchpad.
- `python tools/conflicts.py` depois de mudar hooks;
  `python tools/upstream-check.py` para ver versões novas dos originais.
- Commits como Lovama, com a linha `Co-Authored-By` do Claude. Nunca pôr o
  e-mail real nem `backups/` no repositório.
- Testes que dependem de ver a tela vão para `docs/TESTES.md` (o dono testa).
- Armadilhas conhecidas:
  - `windhawk.exe` é 32 bits: mod de ferramenta sem `@architecture x86-64`,
    e com uma linha de execução própria, senão o processo fecha.
  - Um Explorer aberto pelo meu shell elevado é outro processo, elevado, onde
    a espera pelo compositor volta na hora: os fps de lá não valem.
  - Processo sem a janela em primeiro plano: o DWM aceita só 30 quadros/s.
    Por isso as animações do conversor rodam dentro do Explorer
    (`lv-stage.dll`). Nos testes, um `lv-convert.exe` aberto pelo shell fica
    em 30 fps quando outro app tem o primeiro plano (ex.: Display Dimmer);
    use o hospedeiro da DLL (`tools/test/bin/stagehost.exe "<destino> @lista" fg`),
    que pega o primeiro plano como o Explorer.
  - Testar um cartão: `LVCONVERT_SNAP=600,1800` grava
    `%TEMP%\lv-snap-<ms>.png`; o log é `%TEMP%\lv-convert.log`
    ("quadros: …" = fps; cada quadro lento só com `LVCONVERT_SLOWLOG=1`). `--nogui --opts <OptsText> <destino> <arquivo>`
    roda o trabalho sem cartão (o trim precisa do trecho nos dois últimos
    campos, em 100 ns).
  - Git Bash converte `/y` e `HKLM\…` em caminhos: `MSYS_NO_PATHCONV=1 reg …`.
    A chave de um mod é `HKLM\SOFTWARE\Windhawk\Engine\Mods\local@<id>`.
  - Um erro numa ferramenta derruba o Explorer (ela roda dentro dele):
    testar pelo hospedeiro da DLL antes de instalar.
  - Vídeo: o processador do Media Foundation já gira o quadro do celular
    (MF_MT_VIDEO_ROTATION) se o tamanho pedido for o "em pé"; ao copiar
    amostras sem recodificar, deslocar PTS e DTS pelo DTS do quadro-chave
    (DTS negativo preso em 0 estraga os quadros B).

## Mapa

```
mods/<mod>/<id>.wh.cpp   os mods (forks com -lv.N / -vsync.N; próprios 1.x)
upstream/                originais dos forks, para comparar
converter/lv-convert.cpp conversor + ferramentas + Espiar (um arquivo, duas saídas:
                         lv-convert.exe e lv-stage.dll com LV_STAGE_DLL)
converter/tools/*.inc    as ferramentas do menu, incluídas pelo lv-convert.cpp:
                         ui.inc (base: ToolUi, botões, caixas de texto, rolagem,
                         RunToolWindow, RunFileOp), locks, rename, organize,
                         dupes, trim, mark (cartões), work.inc (strip, trim,
                         juntar vídeos e marca no worker)
                         e media.inc (vídeo/som: VideoFeed, ThumbFeed, AudioOut
                         WASAPI, TrimEdit, GpuCrop; incluído antes do Transcode);
                         peek.inc (o Espiar: vídeo/som tocando, setas, pacotes);
                         clip.inc (o cartão do Win+V do mod Área de transferência)
tools/                   check, install, build-converter, conflicts, upstream-check, seed_settings, where
tools/test/              ferramentas de teste (hospedeiro da DLL, teclas, mouse, fotos, dumps)
docs/CONEXOES.md         os contratos entre os mods (ler antes de ligar dois mods)
docs/TESTES.md           checklist de cada versão
```

## Como as peças conversam

- **Context Menu (lv)** monta o menu. Itens de conversão e ferramentas têm
  ids `kConvertBase + i` e um "destino" (string) em `ss.convertTargets`.
  `StartConvert` copia o `lv-stage.dll` e roda `LvStageRun("<flags> <destino> @lista")`
  numa linha de execução dentro do Explorer (180 Hz porque o Explorer está em
  primeiro plano).
- **lv-convert / lv-stage** (`Main`):
  - destino de conversão → palco (animação no Explorer) + processo
    `--worker` que converte (prioridade abaixo do normal) e publica o
    progresso pelo `Wire` e na tabela da ilha.
  - `--options`, `--peek`, e as ferramentas interativas → um cartão de vidro
    no meio da tela, desenhado dentro do Explorer.
- **Tema (lv)**, item-rect do Explorer GPU, `LvMotionSkip`, progresso na
  Media Island, `LvOwnGlass`, o histórico da Área de transferência
  (`%LOCALAPPDATA%\lv-clipboard`, cartão `clip`): ver `docs/CONEXOES.md`.

## Ferramentas do menu (submenu "Ferramentas")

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

Ideias que o dono recusou (não fazer sem ele pedir): copiar texto da imagem
(o Magic Pointer já faz), PDF (extrair/dividir), mapa de espaço (ele usa o
TreeSize), remover fundo com IA.
