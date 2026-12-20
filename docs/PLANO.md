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

- [ ] **Pedidos de 19/12 (ideias aprovadas 39-43, 45, 47), em ordem:** feitos: Lixeira (Context Menu lv.19),
  atraso do retângulo (lv.6), 45 fechar travado (Window Motion lv.8, clique real com o dono), 39 reabrir aba (Explorer GPU lv.9,
  Ctrl+Shift+T). 42 coberto pelo "Organizar pasta" (dono). 47 não vale (medido: ganchos somam ~0,1 ms, ver IDEIAS). 43 prateleira (Área de transferência 1.1). 40 já existia (zoom animado do Explorer
  GPU). 41 vídeo na miniatura (Explorer GPU lv.10). Todos os pedidos de 19/12 feitos; falta o dono ver (TESTES). Window Motion: animações consertadas (lv.8; o gancho em
  contexto falhava com 126 em todo app; vigia do processo central), falta o dono ver.
- [ ] **Pedidos de 16/12, instalados, falta o dono ver:**
  - **Context Menu (lv) 1.0-lv.18: "Abrir no Terminal" vira submenu** (Prompt de comando, PowerShell 7,
    Windows PowerShell, Ubuntu (WSL), Git Bash, Developer PowerShell; Shift no clique = administrador).
    Os dois itens soltos da primeira versão saíram, a pedido do dono. Carregou, sem quedas; o menu aberto
    e o UAC não foram vistos por mim. Era a ideia 18 recusada; agora pedida.
  - **Bolinha suave (lv) 1.0** (`smooth-cursor-lv`, novo, em `windhawk.exe`): a bolinha dos ponteiros
    dele (`busy.ani`/`working.ani`, 10 quadros/s) redesenhada a cada quadro do monitor, igual ao arquivo.
    Medido: 180 fps, 0 perdidos, 0,38 ms por quadro (o de segundo plano; o de ocupado não disparado).
  - Testes em `docs/TESTES.md`. Commit depois do OK.
- [ ] **Clique no medidor (lv) 1.1: o cantinho abre o Gerenciador** (15/12): esquerdo Processos, direito
  Desempenho, meio Detalhes (gancho de mouse de baixo nível; testado com cliques simulados). Falta o dono usar.
- [ ] **Luzes RGB (lv) 1.0: falta o dono ver** (15/12): apaga as memórias e a RTX ao ligar; modos nas
  configurações do Windhawk; motor OpenRGB 1.1 portátil escondido (ficha `rgb-lights-lv`, testes em TESTES.md).
  Desligar confirmado pelo dono (15/12); falta ver ao reiniciar e os outros modos.
- [ ] **Fundo animado (lv) 1.0: falta o dono ver** (15/12): a foto dele (Via Láctea 4K) atrás dos ícones,
  quase parada: estrelas cintilando e núcleo respirando, só tirando luz (`lv-fundo.exe`, fora do Explorer;
  o mod `lv-fundo` só vigia e grava as configurações). O prisma saiu (guardado em `fundo/prisma/`).
  Poeira e brilho saíram (o dono: nada brilhoso, preto de OLED). 16/12: "parecia imóvel" → núcleo
  clareando (segundos ajustáveis), cintilar forte, ondas de sombra, deriva lenta, velocidade até 1000%.
  0,21 ms de GPU (um passo só); 180,0 fps na tela, 0 perdidos (`tools/test/fundo.py`, `fundo/MEDIDAS.md`). Falta: o dono ver; commit depois do OK.
  Testes em `docs/TESTES.md`.
- [ ] **Instant Taskbar Thumbnail Previews (lv): religado, falta ver ao ligar o PC** (14/12; não era
  ele a queda de 15/12, ver abaixo): com ele, o
  mouse fica a ~1 fps e com 500 ms de atraso nos primeiros minutos depois de
  ligar. Achar a causa no código (ganchos em `HoverFlyoutModel`/`TaskbarHost`
  da `Taskbar.View.dll`; nomes com `tools/test/simbolos.py`), corrigir e pedir
  ao dono um teste ao ligar o PC. Até lá o original também fica desligado.
  **Análise do código (15/12):**
  - O código nosso do fork (entrada sem mola e vidro do Tema) só roda quando o cartão de
    miniaturas abre. Nada nele toca o mouse nem roda ao ligar.
  - O que roda ao ligar é do original: o gancho em `LoadLibraryExW` resolve os símbolos da
    `Taskbar.View.dll` na linha que a carrega (a da barra). Se isso demora, a barra fica
    parada esse tempo.
  - **O mouse do sistema inteiro a ~1 fps / 500 ms** é o sinal de um gancho de mouse de baixo
    nível (`WH_MOUSE_LL`) cuja linha não responde: o Windows espera o tempo-limite em cada
    evento. No Explorer, o que fica sempre ligado é o do **Desktop Marquee Fade (lv)**. Até a
    lv.4, a mesma linha do gancho fazia o pré-teste do clique: `LVM_HITTEST` à área de trabalho
    (até 50 ms) e, quando a cor de destaque muda, `WM_SYSCOLORCHANGE` (até 200 ms). Os dois só
    esperam se a linha da área de trabalho estiver ocupada, como logo depois de ligar.
  - **(a) feito, 15/12: Marquee 1.0.0-lv.5**, o gancho numa linha só dele, que só anota e
    posta. Medido (`SendInput` + `GetCursorPos`): o cursor segue em 0,1–0,3 ms, também com uma
    janela travada sob o clique. Mas a lv.4 deu o mesmo (0,2 ms) nesse caso: o `WindowFromPoint`
    não espera janela de outra linha, então esse caminho da hipótese caiu. Os 50/200 ms acima
    não explicam 500 ms por evento: a causa do mouse lento **continua sem confirmação**.
  - **Religado (15/12 14:11):** o dono ligou o fork (1.2.1-lv.1; o original segue desligado) e
    reiniciou o Explorer, com o Marquee lv.5: o mouse não travou. Falta só a prova do PC
    ligando (o sintoma original era nos primeiros minutos depois de ligar o Windows). Se travar
    ao ligar: desligar o Marquee primeiro, para saber se a lv.5 era a peça que faltava.
- [x] **Queda ao ligar o PC (achada e corrigida em 15/12)**: era o Taskbar Smooth Motion (lv),
  que usava no ícone as propriedades do `UIElement` antes de o Windows pegar o visual dele para a
  animação de aperto; o `GetElementVisual` do Windows falhava (E_ACCESSDENIED) no primeiro clique
  num botão da barra. Corrigido na lv.5 (ficha). Reproduz sem reiniciar:
  `tools/test/clique-barra.ps1`. **Testado pelo dono em 15/12:** reiniciou o PC, sem nenhuma queda.
  Dumps do Explorer agora **pequenos** (`DumpType=1`, cópia da chave em
  `backups/LocalDumps-explorer-20261215.reg`); o Windows guarda só os últimos (3 agora, 122 MB
  em `%LOCALAPPDATA%\CrashDumps`).
- [x] **Vazamento do Explorer (14/12) — não reproduz mais (19/12):** 3 reinstalações da Barra de captura e 2 de
  Explorer GPU, Área de transferência e Barra de downloads: 214 linhas da NVIDIA e ~707 MB antes e depois. Histórico:: ~1 GB privados e 267 linhas do driver da NVIDIA
  (`nvwgf2umx.dll`) depois de umas 40 instalações de mods. Medido com
  `tools/test/alcas.py --linhas`: a origem é a Barra de captura, que a cada recarga do mod
  deixa o dispositivo D3D vivo (~20 linhas + memória). O uso normal não vaza (abrir e
  fechar 5 vezes e 1500 movimentos: mesma contagem); o Aviso de vidro, com o mesmo código,
  também não. Falta achar quem segura as 255 referências do dispositivo ao descarregar
  (ficha da Barra de captura, 1.2). Enquanto isso, reiniciar o Explorer depois de muitas
  instalações seguidas.
- [ ] **Vazamento do Explorer: corrigido (20/12), falta voltar ao oficial quando sair.** Cada janela do Explorer
  aberta e fechada deixava ~16 MB e ~450 alças (o Explorer chegava a 900 MB em 3 h). Desligando um mod por vez:
  era o oficial **Windows 11 File Explorer Styler 1.7.2**, mesmo sem regras. Causa: issue 7662 do windhawk-mods
  (o WinUI 3.2.1 do Explorer responde a interface de diagnóstica por outro IID; nada era solto). O autor
  corrigiu (commit `160a426` em m417z/my-windhawk-mods) para a próxima atualização. Com o "sim" do dono:
  oficial **desligado (não apagado)**, `local@windows-11-file-explorer-styler` 1.7.2-fix160a426 instalado com as
  20 regras copiadas (backup em `backups/windows-11-file-explorer-styler-2026-12-20.reg`). Medido: 5,9 → 1,0 →
  0,65 MB e 63 alças por janela (sem o styler: 75). Cores conferidas. **Quando o `upstream-check`/Windhawk
  mostrar o styler oficial acima de 1.7.2:** ligar o oficial (`python tools/versoes.py ligar
  windows-11-file-explorer-styler`), desligar o local, medir com Win+E ×10. Nenhum mod nosso depende dele.
  Os Explorers "de fábrica" que ficaram presos antes (sem janela, ~170 MB cada) só saem fechando-os ou
  reiniciando o Explorer; o principal só devolve a memória presa ao reiniciar.
- [x] **Melhorias de 20/12 (pedido do dono, sem perguntas):** Smooth Cursor 1.1 (1939 → 180 fps), Explorer GPU
  lv.13/14 (seleção instantânea, curvas devagar-rápido-devagar, seta de ordenar 50 ms), Centralizar lv.2 (Paint
  maximizado), medidor de quadros no Window Motion lv.9, no retângulo lv.9 e no Flip 3D vsync.8,
  `tools/test/rede.ps1` (6 testes do dono automáticos). Quadros lentos: o resto do `lv-quadros.log` é o ritmo
  da captura nos mods de vidro (aviso, barra) e 1–2 quadros ao abrir o fundo, não defeito.
- [ ] **Testes do dono** que faltam (detalhes em `docs/TESTES.md`): ejetar
  um pendrive em uso de verdade (Em uso); capa ampliada e um download de
  verdade (Media Island / Progresso na ilha); miniaturas da barra; Win+V no
  dia a dia.
- [ ] **Release v1.6 do conversor** (`release/lv-convert-1.6-win-x64.zip`):
  aprovada; espera o "pronto" do dono para conferir o formulário no GitHub e
  publicar.
- [x] **`tools/test/cartoes.ps1` rodado (20/12): todos os 16 OK**, 177–179 fps, 1–2 quadros lentos cada (o começo),
  pior 44 ms; zero erros. Antes: o teste mandava o Esc só para `LvConvertTool` (Espiar = `LvPeek`, opções =
  `LvConvertOptions`) e o resumo herdava o código de saída do cartão anterior: corrigidos. Era: (abre 16 cartões em
  primeiro plano, ~2 min; a primeira rodada, em 14/12, parou porque alguém
  abriu um jogo). Não rodar com jogo aberto.
- [ ] **Molas tiradas e original 1.2.3 do Explorer GPU (19/12), falta o dono ver:** Flip 3D vsync.7, Media
  Island lv.20, Explorer GPU 1.2.3-lv.11 (original novo junto: pastas na lista, colunas lado a lado, arrastar com
  o direito; seleção e deslize sem mola). Testes em TESTES.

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
  Smooth Motion. **15/12: peça `lv-vidro`** (o vidro ao vivo inteiro, ~330 linhas) nos 4
  mods de vidro novos (Aviso, Atalhos, Cartão de cópia, Barra de captura), que eram cópias
  idênticas; `tools/test/mods-novos.py` 19/19 depois. Falta: o vidro dos mods mais antigos
  (Island, menu, conversor; divergentes, comparar antes e conferir na tela) e o relógio do
  compositor (`DCompositionWaitForCompositorClock`). O `EaseInOutCubic` fica copiado
  (3 linhas, tipos diferentes em cada mod).
- F (feito, 14/12): `python tools/upstream-merge.py <id>` mistura o original
  novo com o fork (3 vias, sobe a versão, lista os conflitos por cabeçalho,
  Readme e código; `--aplicar` depois de resolver). Todo fork tem a base em
  `upstream/`. O vigia avisa no resumo quando sai versão nova. Magic Pointer
  1.0.6 misturado.
- [ ] **G. Medidor de fps padrão**: **15/12: peça `shared/lv-quadros.h`** (`LvFrameMeter`:
  `Begin`/`End` em cada quadro, `Report` quando o cartão some) nos 4 mods de vidro novos.
  Grava em `%LOCALAPPDATA%\lv-quadros.log`; o `verify.sh` mostra a última medida do mod e o
  `saude.py` avisa trabalho acima de 5,6 ms por quadro. Medido: aviso 0,5 ms, barra 1,3 ms
  (pior 4,3). O ritmo do vidro segue a tela atrás (papel de parede animado a ~50 fps), por isso
  o alerta é pelo trabalho. Falta pôr nos mods mais antigos (Island, menu, Explorer GPU),
  cada um com o seu laço de quadros.
- [x] **H. Fiscal de animação na tela** (15/12): `tools/test/animacao.py` + `bin/quadros.exe`
  (Duplicação da Área de Trabalho: cada quadro do DWM, com a hora). Julga fps, perdidos, mola e
  devagar-rápido-devagar numa linha. Conferido: o Aviso de vidro (build sem a exclusão da captura)
  deu 180 fps, 0 perdidos, terços 0,22/0,55/0,21, 3 de 3 OK; um fade linear do Tk a 60 Hz deu
  RUIM (86 fps, 9 perdidos, terços iguais). Próximo uso: as animações da barra (Smooth Motion,
  Island) com o `hoverat.exe` disparando.
- [x] **I. Teste das conversões** (15/12): `tools/test/conversoes.py`, 20 casos (imagens, PDF,
  vídeo, áudio, zip) pelo `lv-convert.exe --nogui --out`, 20/20 OK. O PDF→Word/texto fica no
  `--office` (abre o Word), ainda não rodado. Dois achados eram do teste, não do conversor:
  `pdfmerge` junta imagens (não PDFs), e `pdfsmall` recusa um PDF que já é pequeno.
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
- Recusados (não fazer sem ele pedir): 17 (favoritos no menu), 18 (copiar conteúdo; o "Terminal
  aqui" ele pediu em 16/12), e os do `CLAUDE.md` (copiar texto da imagem, PDF,
  mapa de espaço, remover fundo).
