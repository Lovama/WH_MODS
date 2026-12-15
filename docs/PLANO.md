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

## Em aberto

- [ ] **Instant Taskbar Thumbnail Previews (lv) desligado** (14/12): com ele, o
  mouse fica a ~1 fps e com 500 ms de atraso nos primeiros minutos depois de
  ligar. Achar a causa no código (ganchos em `HoverFlyoutModel`/`TaskbarHost`
  da `Taskbar.View.dll`; nomes com `tools/test/simbolos.py`), corrigir e pedir
  ao dono um teste ao ligar o PC. Até lá o original também fica desligado.
- [ ] **Uma queda rápida ao ligar ainda acontece** (14/12 17:30:24, 54 s depois
  de ligar, com o Island corrigido): o dono abriu o Explorador antes de o
  Windhawk carregar os mods. O dump pequeno não diz a origem. Se repetir:
  dumps completos por uns dias (OK do dono; cada queda congela ~17 s) e
  `tools/test/simbolos.py` nas exceções guardadas. Travamento ao ligar
  resolvido em 14/12: ver o `docs/HISTORICO.md`.
- [ ] **Testes do dono** que faltam (detalhes em `docs/TESTES.md`): ejetar
  um pendrive em uso de verdade (Em uso); capa ampliada e um download de
  verdade (Media Island / Progresso na ilha); miniaturas da barra; Win+V no
  dia a dia.
- [ ] **Release v1.6 do conversor** (`release/lv-convert-1.6-win-x64.zip`):
  aprovada; espera o "pronto" do dono para conferir o formulário no GitHub e
  publicar.
- [ ] **Rodar `tools/test/cartoes.ps1` com o PC livre** (abre 16 cartões em
  primeiro plano, ~2 min; a primeira rodada, em 14/12, parou porque alguém
  abriu um jogo). Não rodar com jogo aberto.
- Violações de regra que ficaram (aceitas em `tools/regras-ok.txt`, perguntar
  ao dono antes de mexer): a física da Media Island é amortecida (não passa do
  ponto, mas não é EaseInOut); o indicador de deslize do Explorer GPU usa mola;
  o Flip 3D ainda tem passos de mola do original.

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
- [ ] 2. Microfone no Island
- [ ] 5. Atalhos por segurar Win
- [ ] 6. Window Motion (lv): corrigir e religar
- [ ] 12. Janela de copiar e mover nova
- [ ] 15. Coluna com o tamanho das pastas
- [ ] 16. Rolagem suave a 180 Hz
- [ ] 24. Avisos de volume e brilho de vidro
- [ ] 34. Barra de captura
- [ ] 35. Shift + roda do mouse na barra muda o brilho

## Sistema por trás: a lista completa (2026-12-14)

O dono pediu a lista inteira de uma vez, para não ter que perguntar de novo.
Feito nesta rodada (ver HISTORICO, grupo I): fiscal das regras, conferir depois
de instalar, saúde no começo da sessão, trava de commit, voltar versão
(`versoes.py`), vigia de laço de quedas (tarefa `lv-vigia`), amostras do
Explorer para vazamentos, retrato das configurações (`config.py`), amostras e
teste de todos os cartões (`cartoes.ps1`), conflitos de ganchos em toda
compilação, limpeza dos registros, originais novos no resumo.

Falta, cada um numa **sessão própria** (o dono abre):
- [ ] **C. Peças compartilhadas**: o mecanismo está pronto (14/12:
  `shared/`, `tools/shared.py`, `check.sh` e trava) com a peça `lv-base`
  (`LvHandlerFailed` + `LvThread`, testada) na Media Island, no Styler e no
  Smooth Motion. Falta, com o Windhawk ligado e o PC livre para conferir na
  tela: o vidro ao vivo (6 cópias, provavelmente divergentes: comparar antes)
  e o relógio do compositor (`DCompositionWaitForCompositorClock`). O
  `EaseInOutCubic` fica copiado (3 linhas, tipos diferentes em cada mod).
- F (feito, 14/12): `python tools/upstream-merge.py <id>` mistura o original
  novo com o fork (3 vias, sobe a versão, lista os conflitos por cabeçalho,
  Readme e código; `--aplicar` depois de resolver). Todo fork tem a base em
  `upstream/`. O vigia avisa no resumo quando sai versão nova. Magic Pointer
  1.0.6 misturado.
- [ ] **G. Medidor de fps padrão**: uma peça `shared/lv-quadros.h` (a linha
  "quadros: … fps" no `Wh_Log`, como o conversor) nos mods de GPU (ilha, menu,
  Explorer GPU, vidro), lida pelo `verify.sh`. Precisa do Windhawk ligado.
- [ ] **H. Fiscal de animação na tela**: `burst.ps1` + `score.py` medindo a
  curva de cada animação da barra (devagar-rápido-devagar? passa do ponto?
  180 fps?) e respondendo OK/RUIM, como o `card.ps1` faz com os cartões.
- [ ] **I. Teste das conversões**: cada destino do conversor com as amostras,
  por `lv-convert.exe --nogui` (sem janela), conferindo que a saída existe, abre
  e tem o tamanho esperado. Rodar com o PC livre (usa a GPU).
- J (feito o que dava, 14/12): as 3 quedas de 12/12 (2× `std::terminate` em
  `libc++.whl`, 1× `lv-stage`) não têm mais dump nem a DLL daquela hora, e não
  voltaram. Para a próxima: o `build-converter.sh` guarda cada `lv-stage` com o
  mapa (`saude.py` mostra a função); o fiscal tem a regra `linha` (linha de
  execução com WinRT sem `try`, a causa do `std::terminate`), e os 50 pontos
  de hoje passam. Proteger também o que as linhas chamam vai para o C.

Esperando decisão do dono: religar o Windhawk; dumps completos (LocalDumps).

## Depois (só se o dono pedir)

- Itens 23–27 e 29 do lote de 2026-12-13.
- A lista de 50 ideias de 2026-12-14 (mods novos e melhorias): o dono ainda
  não escolheu.
- Recusados (não fazer sem ele pedir): 17 (favoritos no menu), 18 (Terminal
  aqui / copiar conteúdo), e os do `CLAUDE.md` (copiar texto da imagem, PDF,
  mapa de espaço, remover fundo).
