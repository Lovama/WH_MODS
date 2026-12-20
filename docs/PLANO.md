# Plano em andamento

Leia este arquivo primeiro numa sessão nova ou depois de uma compactação. Ele
diz só o que está **em aberto**. O que já foi feito, com os detalhes, está em
`docs/HISTORICO.md`. Como cada mod funciona está em `docs/ai/<id>.md` (as fichas).

Como trabalhar num item: ler a ficha do mod, achar o código com
`python tools/where.py`, compilar, instalar e testar (fps no log, quadros
salvos, sem derrubar o processo). Marcar `[x]` só depois disso. Ao terminar:
atualizar este arquivo, as notas da ficha (se algo importante mudou),
`docs/TESTES.md`, `docs/CONEXOES.md` (se ligar dois mods), commit (Lovama +
Co-Authored-By) e push. Ao fechar um lote, mover o que ficou pronto para o
`HISTORICO.md`.

Regras de sempre: CLAUDE.md (180 Hz, GPU, sem mola, hover instantâneo,
tamanhos nativos, vidro ao vivo, nada apagado sem volta, pt-BR).

## Lote 2 de 20/12 (widget; "fazer tudo, sem ficar perguntando")

- [x] **Explorer GPU lv.17:** teto de 180 também com o mouse; dispositivo de reserva (janela/aba nova sem os 21–44 ms).
- [x] **Window Motion lv.10:** o Commit esperava ~5,4 ms (fase errada); laço no relógio do compositor (lv-relogio) →
  Commit ~2 ms, 180 fps, 0 perdidos.
- [x] **Magic Pointer lv.9:** a onda (Ripple) na GPU, em linha própria: 179 fps (era 4,2 ms de CPU por quadro e 135 fps).
  A pílula, a moldura e o cartão ainda desenham na CPU (herança do original), mas já ficam em ~177 fps.
- [x] **Magic Pointer lv.10:** ações conforme o app (terminal, código, navegador, Excel, conversa/e-mail, texto); opção
  `appActions`. Falta o dono ver (TESTES).
- [x] **Flip 3D vsync.9:** Ctrl+Alt+Tab só com as janelas do app da frente (soltar o Alt troca); opção
  `sameAppCtrlAltTab`. Teclas simuladas não abrem o Flip 3D: falta o dono ver (TESTES).
- [x] **Tema 1.1:** cor de destaque tirada da foto do fundo (a do Fundo animado, senão a do Windows), muda junto com
  ela; opção `accentFromWallpaper` (a chave para desligar). A galáxia do dono dá um âmbar `#B97946` (o núcleo; o resto
  é cinza). Falta o dono ver se gosta.
- Depois: rodada de testes guiada (o dono: "deixe para depois"). Hash no menu: o dono não viu utilidade (só explicar).

## Lote de 20/12 (o dono escolheu no widget; fazer tudo sem perguntar, em ordem)

- [x] **Medidor de quadros** no Context Menu, Executar (modern-run), Autohide e Magic Pointer. Context Menu não precisa
  (anima por animações declarativas do DComp, sem laço). Executar lv.6: vidro a 169 fps, trabalho 0,28 ms.
  Autohide vsync.3: falta medir em uso real (o mouse simulado não dispara). **Magic Pointer lv.7: estava a 60 Hz**
  (temporizador de 15,6 ms e componentes pedindo 1000/60); agora espera o relógio do compositor: ~150 fps. O resto
  é o desenho na CPU (`UpdateLayeredWindow` do original): 180 travado pede reescrever o desenho em DComp/GPU.
- [x] **Volume por app (ideia 36):** pronto (Avisos 1.1). Ctrl + roda sobre o ícone de um app na barra muda só o volume dele, com o
  cartão de vidro do Avisos (`glass-osd-lv`, que já faz Shift+roda = brilho).
- [x] **Shift + X na miniatura fecha todas as janelas do app** (pedido novo, 50 nas IDEIAS): app com várias janelas,
  segurar Shift e clicar no X da miniatura da barra fecha todas dele. Pronto (miniaturas lv.2); falta o dono
  clicar de verdade (o mouse simulado não abre as miniaturas).
- [x] **Aviso de desfazer (ideia 13):** pronto (Cartão de cópia 1.2; Delete + Desfazer testados). depois de apagar, mover ou renomear no Explorer, um aviso de vidro "Ctrl+Z
  para desfazer" por ~4 s, com botão.
- [x] **Explorer GPU: cortar os quadros extras** (lv.16: 180–183 fps nas transições, pior 5,6 ms; falta o dono olhar) (~250–300/s nas transições; no máximo 1 por vsync, sem atrasar o
  mouse). O dono confere a tela depois.
- [x] **Peças compartilhadas:** relógio `lv-relogio` (Marquee, Smooth Cursor, Smooth Scroll, que não tinha a
  trava, e Magic Pointer) e o vidro do **Context Menu** na peça `lv-vidro` (lv.20). Island, Executar e conversor
  ficam com vidro próprio: ver o item C abaixo.
- Renomear em lote (14): o dono já tem; não fazer. Os outros itens do widget não foram marcados.

## Estado em 20/12 (fim da sessão longa de 19–20/12)

Nada meu ficou pela metade. Tudo instalado, commitado e no GitHub. O que existe em aberto espera o dono
(ver ou decidir) ou algo de fora. Resumo do que foi feito: `docs/HISTORICO.md`, seção "19–20/12".

### Espera decisão do dono

- [ ] **Release v1.6 do conversor** (`release/lv-convert-1.6-win-x64.zip`): aprovada; espera o "pronto" do dono
  para conferir o formulário no GitHub e publicar (receita `publicar-release`).
- [ ] **15. Coluna com o tamanho das pastas:** o oficial `explorer-details-better-file-sizes` 1.6 está ligado;
  falta o dono dizer se basta (fork só se faltar algo).
- [x] **Explorer reiniciado (20/12 02:21)**: de 2,2 GB / 44 mil alças para 245 MB / 5 mil, 24 mods carregados
  (Explorer GPU lv.15, Island lv.21, styler corrigido). Ficou um `explorer.exe` "de fábrica" de 19/12 23:59 (PID
  24140, ~175 MB, sem janela) que pode ter sido de um teste: não fechado por não ter certeza; sai ao reiniciar o PC.

### Espera algo de fora

- [ ] **File Explorer Styler: voltar ao oficial quando sair a versão nova.** Hoje roda a versão corrigida do
  autor como `local@windows-11-file-explorer-styler` (1.7.2-fix160a426, código em
  `C:\ProgramData\Windhawk\ModsSource\local@windows-11-file-explorer-styler.wh.cpp`); o oficial está desligado,
  não apagado; backup `backups/windows-11-file-explorer-styler-2026-12-20.reg`. Causa: vazamento de ~16 MB por
  janela (issue 7662 do windhawk-mods; HISTORICO 19–20/12). **Quando o Windhawk/`upstream-check` mostrar o
  oficial acima de 1.7.2:** `python tools/versoes.py ligar windows-11-file-explorer-styler`, desligar o local,
  medir com `python tools/test/janelas.py 10` (três vezes; deve cair para < 1 MB por janela). Nenhum mod nosso
  depende dele.

### Falta o dono ver (o código está pronto e instalado; lista em `docs/TESTES.md`)

O que dava para testar sozinho já passou para `tools/test/rede.ps1` e está marcado `[x]` no TESTES. O resto
depende de olhar a tela ou de uso real:
- Barra de downloads flutuante (`taskbar-progress-lv` 1.2): um download de verdade.
- Prateleira da Área de transferência (1.1): arrastar até a borda direita.
- Window Motion lv.8/lv.9: animações de abrir/fechar; fechar um programa travado com o X.
- Explorer GPU 1.2.3-lv.15: novidades do original (pastas na lista, colunas lado a lado, arrastar com o
  direito), seleção instantânea, curvas, vídeo na miniatura.
- Flip 3D vsync.8 e Media Island lv.20 sem mola.
- Clique no medidor 1.3 (direito no cantinho = Luz noturna).
- Antigos: Context Menu lv.18 (Terminal em submenu), Bolinha suave, Luzes RGB, Fundo animado, Instant Taskbar
  Thumbnail Previews ao ligar o PC (se o mouse travar nos primeiros minutos: desligar primeiro o Marquee; ver a
  ficha), microfone no Island, atalhos por segurar Win, cartão de cópia, rolagem suave, avisos de volume e
  brilho, barra de captura, Shift+roda = brilho; ejetar pendrive em uso (Em uso); Win+V no dia a dia.

### Técnico em aberto (posso fazer quando o dono pedir melhorias)

- [x] **C. Peças compartilhadas (20/12):** `lv-relogio` (o relógio de 180 Hz) nos 4 laços que tinham cópia; o
  Context Menu usa `lv-vidro` (lv.20). **Ficam de fora, de propósito:** Island (o vidro é um overlay do painel XAML,
  com `DirtyRegionMode` e um ciclo de vida próprio, em ~26 mil linhas), Executar (a captura vive dentro do laço de
  desenho do diálogo) e o conversor (não é um mod do Windhawk e tem vários cartões por processo; poderia dar
  `#include` em `shared/lv-vidro.h`, mas a peça supõe um cartão só). Window Motion e Flip 3D capturam janelas,
  não fazem vidro. O Explorer GPU tem o seu relógio (do original, com outras esperas no mesmo laço): fica.
  **Ideia para a peça:** o `DirtyRegionMode` do Island (redesenhar o vidro só quando a parte da tela atrás do
  cartão mudou) faria os 7 mods de vidro trabalharem menos; não feito.
- [x] **G. Medidor de quadros:** em todos os mods com laço de animação (20/12: modern-run, autohide, magic-pointer;
  o Context Menu anima pelo DComp, sem laço). Sem medida ainda: media island (abrir o painel com o mouse) e
  autohide (mostrar a barra com o mouse).
- [x] **Explorer GPU apresenta ~250–300 quadros/s nas transições:** corrigido na lv.16 (ver o lote de 20/12).

## Ideias pedidas pelo dono (14/12), um item de cada vez

Ordem: 1, 2, 5, 6, 12, 15, 16, 24, 34, 35 do `docs/IDEIAS.md`. Depois do item 1 o dono
mudou o jeito (14/12): **tudo de uma vez**. Todas as perguntas já foram feitas (respostas
abaixo); fazer os itens em sequência sem perguntar de novo, compilar e instalar cada um,
e no fim dar **uma lista de teste só**. Com o OK de cada item: ficha + PLANO + IDEIAS,
um commit por item e push.

Respostas do dono (14/12):
- 2. Microfone: selo na ponta da ilha com mídia; sem mídia, ilha pequena só com o ícone
  (sem nome do app). Clique deixa mudo o microfone todo do Windows (ícone vermelho
  riscado; ligado na cor de destaque). Ícone acende com a voz (180 Hz). Hover mostra os
  apps. Código pronto em lv.17 (sem commit); o clique/hover simulado pelo teste não chega
  à ilha nem na lv.16, então o dono confere com o mouse de verdade.
- 5. Atalhos por segurar Win: cartão de vidro com os atalhos do Windows e dos mods, depois
  de ~1 s segurando (tempo não escolhido; um toque no Win abre o Iniciar), **com uma barra
  de pesquisa** para achar atalhos pelo nome (o dono gostou muito disso).
- 6. Window Motion: o dono acha que as janelas piscavam. Religar, procurar o pisca e corrigir;
  o resto se ajusta depois.
- 12. Copiar/mover: cartão de vidro por cima do Windows (o Windows continua copiando, com
  Ctrl+Z e os conflitos dele); esconde a janela de progresso; velocidade, tempo restante,
  pausar/cancelar; progresso também no Island.
- 15. Tamanho das pastas: ligar o oficial `explorer-details-better-file-sizes` e ver; fork só
  se faltar algo.
- 16. Rolagem suave: Explorer e listas Win32 antigas; navegadores e apps modernos de fora.
- 24. Avisos: cartão de vidro embaixo no centro (onde o Windows mostra), para volume E
  brilho; o aviso de volume do Windows some (teclas, roda na barra, Shift+roda).
- 34. Barra de captura: no Win+Shift+S se não der conflito nem muito trabalho; senão
  Ctrl+Shift+S. (Salvar: Imagens\Capturas e Vídeos\Capturas, sempre copiar.)
- 35. Shift+roda na barra: brilho em passos de 1% por DDC/CI (o monitor aceita; brilho
  atual 5%), com o aviso do item 24.

- [x] 1. Medidor do sistema na barra (14/12): ver `docs/ai/clock-meter-click-lv.md`.
Situação em 15/12: todos feitos e instalados; os testes estão em `docs/TESTES.md`.

- [ ] 2. Microfone no Island: pronto (Island 1.0.15-lv.17, instalado); falta o dono testar com o mouse
- [ ] 5. Atalhos por segurar Win: pronto (`win-hold-shortcuts-lv` 1.0, instalado); falta o teste do dono
- [ ] 6. Window Motion (lv): religado (lv.7); falta o dono dizer se ainda pisca (suspeito: ~150 ms vazios ao abrir, ver a ficha)
- [ ] 12. Janela de copiar e mover nova: pronto (`copy-card-lv` 1.1, instalado); falta o teste do dono
- [ ] 15. Coluna com o tamanho das pastas: o oficial `explorer-details-better-file-sizes` 1.6 está ligado; falta o dono ver se basta
- [ ] 16. Rolagem suave a 180 Hz: pronto (`smooth-scroll-lv` 1.0, instalado); falta o teste do dono
- [ ] 24. Avisos de volume e brilho de vidro: pronto (`glass-osd-lv` 1.0, instalado); falta o teste do dono
- [ ] 34. Barra de captura: pronto (`capture-bar-lv` 1.2, instalado); falta o teste do dono
- [ ] 35. Shift + roda do mouse na barra muda o brilho: pronto (no `glass-osd-lv` 1.0); falta o teste do dono

## Ferramentas prontas do "sistema por trás" (14–15/12; detalhes no HISTORICO, grupo I)

Fiscal das regras, verify depois de instalar, saúde no começo da sessão, trava de commit, `versoes.py`, vigia
(`lv-vigia`), `config.py`, `cartoes.ps1`, `upstream-merge.py`, `animacao.py` (fiscal de animação na tela),
`conversoes.py` (20 conversões), `rede.ps1` (testes do dono), `janelas.py` (vazamento por janela).

## Depois (só se o dono pedir)

- Itens 23–27 e 29 do lote de 2026-12-13.
- A lista de 50 ideias de 2026-12-14 (mods novos e melhorias): o dono ainda
  não escolheu.
- Recusados (não fazer sem ele pedir): 17 (favoritos no menu), 18 (copiar conteúdo; o "Terminal
  aqui" ele pediu em 16/12), e os do `CLAUDE.md` (copiar texto da imagem, PDF,
  mapa de espaço, remover fundo).
