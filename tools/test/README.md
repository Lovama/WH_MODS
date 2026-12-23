# Ferramentas de teste

Compilar uma vez: `tools/test/build.sh` (gera `bin/`, fora do git). Cada ferramenta explica o uso no começo do próprio arquivo.

**PC livre** = toma o mouse, o teclado, a tela ou a janela da frente. Só com o ok do dono (DECISOES): a trava (`livre.ps1`, `tela.py`)
não deixa começar se alguém mexeu no PC há menos de 1 minuto. Com o ok dele, ou se ele disse que saiu: `LV_TESTE_JA=1`. Teste novo que
toma o PC começa por ela.

## Por onde começar

| Mexi em… | Rodar |
|---|---|
| um cartão do conversor | `card.ps1 -Tool <destino> -Files <arq>`; a base deles (`ui.inc`) ou antes de uma release: `cartoes.ps1` |
| uma conversão | `conversoes.py [destino...]` |
| compactar, extrair | `arquivos.py` |
| Renomear | `renomear.py` |
| uma animação | o `lv-quadros.log` (o `saude.py` resume); a curva na tela: `animacao.py` |
| janelas, Explorer, atalhos | `rede.ps1`; a barra que se esconde: `barra_topo.py`; jogo em tela cheia: `foco.py --teste` |
| vidro ao vivo | `bin/vidro.exe` e `cartao_parado.py` |
| um laço, um timer, uma linha nova | `parado.py` (gasto com o PC parado) |
| o Leitor de `.md` | `leitor.mjs` e depois `leitor_tela.py` |
| algo no Explorer que abre e fecha | `janelas-fundo.ps1` (o que cada janela deixa) e `alcas.py` |

## Cartões e conversões

| Ferramenta | Para quê | PC livre |
|---|---|---|
| `card.ps1` | Abre um cartão pelo hospedeiro, faz as ações (padrão: espera e Esc) e responde numa linha: fps, lentos, saída, erros, OK/RUIM | sim |
| `cartoes.ps1 [-Only peek,trim]` | Todos os cartões, uma linha cada | sim |
| `cartao_parado.py [--acorda]` | Quanto gasta um cartão aberto e parado, e se acorda na hora | sim |
| `arquivos.py [lv-convert.exe]` | Compactar e extrair com emoji, japonês, 600 arquivos, um preso, senha, `..`, .7z e .tar.gz, igual byte a byte | não |
| `renomear.py` | Renomear com um arquivo preso no meio de uma troca: ninguém fica com nome provisório | sim |
| `conversoes.py [destino...] [--office]` | Cada destino com as amostras, conferindo a saída (formato, tamanho); saídas para a Lixeira | não |
| `amostras.py [--novo]` | Gera foto, vídeo, áudio, pdf, zip em `%LOCALAPPDATA%\lv-amostras` | não |
| `bin/stagehost.exe "<flags> <destino> @lista" fg` | Roda o `lv-stage.dll` como o Explorer faz; um erro não derruba o Explorer | sim |
| `tooltest.ps1` | O mesmo com teclas e cliques por mensagem e o log na tela | sim |
| `ilha-contador.py [s]`, `bin/readprog.exe <ms>` | Finge um download na tabela `Local\lv-convert-progress` (pílula da Barra de downloads); mostra a tabela | não |

## Janelas, barra e jogos

| Ferramenta | Para quê | PC livre |
|---|---|---|
| `rede.ps1 [-Only ...]` | Os testes do dono feitos sozinhos: mais novo primeiro, reabrir aba, maximizar, animação, centralizar; ~40 s | sim |
| `mods-novos.py [<teste>] [--copia]` | Aviso, cartão de atalhos, rolagem suave, cartão de cópia, por mensagens | sim |
| `flip3d.py [voltas] [passos]` | Abre o Alt+Tab 3D, passa as janelas, fecha sem trocar e mede | sim |
| `foco.py` | Quem tira a tela de um jogo? Sem opção só observa (pode com o dono jogando); `--teste` usa o jogo de mentira (`jogo.exe`); `--volta N` usa o de verdade | `--teste`, `--volta` |
| `barra_topo.py [--isolar]` | A barra escondida ainda sobe depois da área de trabalho? (P-031) `--isolar` testa cada combinação de mods sem desligar nenhum | sim |
| `tela_cheia.py <s>` ou `-- <comando>` | Uma janela nossa faz o Windows achar que há um jogo? (P-032) | não |
| `quem_anima.py [--max] [--jogo]` | Quem anima o minimizar e o restaurar de uma janela (Window Motion × oficial) | sim |
| `ilha.py [--log] [--perfil] [--travadas] [--fecha] [--troca N]` | Painel da ilha: abre, fecha e mede; `--fecha`: a barra espera o painel sumir; troca a DLL N vezes com a barra escondida (P-020) | sim |
| `ilha.py --abre <app>` | Cliques de verdade no cartão da ilha: o app que toca vem maximizado (minimizado, pequeno ou na bandeja); os botões não o abrem. Pausa a música por ~5 s; não cortar no meio (~70 s) | sim |
| `clique-barra.ps1 -ReiniciarExplorer` | A queda "ao ligar o PC": **reinicia o Explorer** e clica na barra | sim, e com o ok para reiniciar |
| `janelas.py [N]` | Memória e alças por janela, com Win+E | sim |
| `janelas-fundo.ps1 [-N] [-Folder]` | O mesmo fora da tela, com a memória de vídeo; para sozinho se alguém voltar | não (PC parado) |
| `filtro.ps1 [-Colar] [-Pasta <caminho> [-Durante <script>]] [-Voltas <n>]` | Digitar filtra a pasta; Ctrl+V cria o PNG (guarda e devolve a área de transferência): janela fora da tela. `-Voltas`: limpar o filtro com a pasta mudando (P-058); `-Pasta` só abre e fotografa uma pasta | não (PC parado) |
| `menu.ps1 [-Vezes n] [-Segura s] [-Protegida]` | O menu de contexto por mensagens: quanto demora a abrir; `-Segura` deixa um aberto para trocar o mod (P-062); `-Protegida`: "Novo" numa pasta que recusa | não (PC parado; o menu aparece na beira da tela) |
| `abas.ps1 [-Segura s]` | A pergunta "Fechar N abas?" fora da tela; `-Segura 100` para trocar o mod com ela aberta (P-062) | não (PC parado) |
| `dobro.py <id>...` | Mod de ferramenta: um segundo processo tem de desistir em 10 s (P-061) | não |
| `bin/janela-some.exe` | Window Motion: a janela fechada no meio de um aviso não faz o mod escrever em memória alheia (P-057) | não |
| `foco_pasta.py` | Voltando a uma pasta (Alt+Tab, clique, restaurar), as teclas chegam à lista? Ctrl+A, Ctrl+C, F2, Delete, Ctrl+Z | sim |
| `captura_presa.py` | O Flip 3D e o Window Motion sobrevivem ao serviço de captura do Windows travado (P-071) | sim |
| `bin/captura.exe [voltas]` | O serviço de captura do Windows responde? Tempo de cada passo; um que passa de 3 s sai como PRESO | não |
| `desfazer.py [voltas]` | O aviso "Movido para a Lixeira" e o botão Desfazer no Explorador, com a pasta e com outra janela na frente, e sem Lixeira | sim |
| `pilula.py` | A pílula da Barra de downloads ao lado do Cartão de cópia | não |
| `noite.py [escuro]` | O Noite: o volume máximo com tons inaudíveis e uma escuta; `escuro`: apagar e acender com um monitor falso | não |
| `brilho.py` | O brilho dos Avisos com um monitor falso que apaga, volta, mente e fica surdo | não |
| `avisos.py brilho` | O brilho de verdade: +1, +1, −2 e o que o monitor responde | não |
| `avisos.py app [nome]` | Ctrl + roda sobre o Opera e sobre um programa calado; o cartão fica acima da miniatura, no meio do botão? | sim |
| `console.py [vezes] [programa]` | Um programa de console cai ao abrir num pseudoterminal? (P-054) Pelo Git Bash, com `MSYS_NO_PATHCONV=1` | não |
| `fecha_app.py [voltas] [exe] [s aberto] [--perfil]` | Quanto um programa demora a fechar (padrão: Gerenciador de Tarefas) | sim |
| `captura.py` | A Captura instalada, do recorte ao arquivo, com mouse e teclado simulados | sim |
| `avisos.py calar` · `avisos.py pesado [min]` | Ctrl + clique do meio; aviso de programa pesado (espera os minutos do mod) | sim · não |
| `som_barra.py` · `risco.py` | O sinal de som ao lado do risco; o risco muda de tamanho sem passar do ponto | sim |
| `node leitor.mjs [--exe x] [--fotos pasta]` | O Leitor inteiro: texto, segurança, busca, atualizar sozinho, temas, todos os `.md` do projeto, fps com a roda (~15 s) | sim |
| `leitor_tela.py [--exe x] [--fotos pasta]` | O Leitor na tela: clarão ao abrir, vidro sobre branco, gasto parado (~20 s) | sim |
| `Restaurar.cmd -SoConferir` (em `E:\Backup WH_MODS`) | O que a cópia mudaria neste PC, sem mudar. A prova inteira é no Windows Sandbox (`wsb start`, `share`, `exec -r System`: sem janela) | não |
| `som_fundo.py [vezes]` | O sinal de som em botões reciclados (P-049): programas minimizados e fotos da barra | não |
| `desligar.py` | O cartão Desligar mostra quem segura (sempre em modo de teste) | sim |
| `executar.py [voltas]` | O Executar (Win+R) abre e some no tempo certo e não deixa nada no Explorer? | sim |
| `zip_fora.py [tar]` | Extrair aqui: um .zip malicioso não grava nem apaga nada fora da pasta (P-069) | não |
| `sobras.py [cartão]` · `sobras.py explorer` | O cartão devolve a placa de vídeo ao fechar? (P-047) | sim |
| `rolagem.py` | A captura com rolagem numa página de verdade no Edge: cada faixa uma vez, na ordem (~40 s) | sim |
| `gravacao.py` | Vídeo e GIF da Captura com cores conhecidas, comuns e HDR (antes: `build.sh cores`) | sim |
| `ritmo_video.py` | Quadros por segundo do vídeo em tela inteira, e o maior buraco | sim |
| `bin/cores.exe` | A foto da tela em HDR contra a captura de 8 bits (`mostra <s>`: só mostra as cores) | não (duas janelinhas) |
| `bin/costura.exe` | A emenda da captura com rolagem, com páginas desenhadas na memória | não |
| `voltar.py` | O cartão Voltar para a partida: um clique traz o jogo de mentira (~5 s, faz som) | sim |
| `wine.py [pausas]` | O Win+E abre sempre maximizado? 12 janelas com pausas diferentes (P-037) | sim |
| `editor.py` | O editor da Captura: cliques, teclas, desfazer, cores, exportar, Salvar como e fixar, num programa à parte, com fotos | não |
| `cartao_mod.py <battle ou night>` | Fotografa o cartão de um mod de ferramenta sem instalar | não |
| `partida.py` | Som da partida: um jogo de mentira carrega a partida e pisca, até com o botão já aceso; em quais saídas tocou (~1 min) | não (faz som) |
| `sons.py [--pagina]` | Mede cada som do Som da partida | não (faz som) |
| `piscadas.py [min] [arquivo]` | O que o Windows avisa dos botões da barra, ao lado do diário do World of Tanks | não |
| `bin/saidas.exe <s> <classe ou pid>` | Em quais saídas de som um programa toca, e quando a padrão troca | não |

## Medir e investigar

| Ferramenta | Para quê | PC livre |
|---|---|---|
| `animacao.py <x0,y0,x1,y1> -- <comando>` | Grava cada quadro que o DWM compõe na região e julga: fps, perdidos, mola, devagar-rápido-devagar | depende do comando |
| `fundo.py [--segundos N]` | Fundo animado: fps na tela, batidas repetidas, CPU | sim |
| `bin/vidro.exe` | A peça `lv-vidro` fora dos mods: 0 redesenhos com a tela parada, 180 com algo mexendo atrás | sim |
| `parado.py [s] [nome]` | Quem acorda e gasta CPU com o PC parado, linha por linha, com o módulo | tela ligada, ninguém mexendo |
| `amostra.py <pid> <tid ou barra> <s>` | Perfil de uma linha de outro processo: onde o tempo vai, por função | não |
| `alcas.py [--vigiar s n] [--linhas] [--alvos]` | Alças por tipo; linhas por módulo; para que processos e linhas elas apontam | não |
| `dumpstack.py <dmp> [--varredura]`, `pilha.py`, `simbolos.py <dll> <desloc>` | Dump do Explorer: exceção, pilha de verdade e nomes | não |
| `dbwin.py <s> [filtro]` | O `Wh_Log` dos mods sem o DebugView | não |
| `bin/latencia.exe [n] [ms]` | Atraso do mouse passando por todos os ganchos (19/12: mediana 0,13 ms) | sim |
| `tela.py [acordar] [livre]` | A tela está ligada? Há quanto tempo ninguém mexe? | não |
| `keys.ps1 "win+v" "down" "fg"`, `bin/hoverat.exe x y ms`, `winmsg.ps1`, `pasteform.ps1`, `burst.ps1` + `score.py` | Peças soltas: teclas, mouse, mensagens, colar, fotos da barra | sim |

## Armadilhas

- **Tela apagada:** o compositor perde o ritmo e toda medida sai falsa (P-019). `tela.py` confere; as ferramentas acordam a tela.
- **30 fps** = a janela não tem a frente (o DWM limita). Não é o código.
- **Não abrir pastas com `explorer.exe`:** cria um Explorer a mais, com todos os mods. Usar Win+E (`keys.ps1`) ou o `janelas-fundo.ps1`.
- **Programa de teste nunca com o nome `windhawk.exe`:** liga cópias dos mods de ferramenta. O nome do `.exe` também decide quais mods
  entram nele: qualquer outro nome = Window Motion e Windows Animations; `NVIDIA Web Helper.exe` = só o nosso; `node.exe` = só o oficial;
  `git.exe` = nenhum. É assim que o `--isolar` funciona.
- **Mouse deixado na borda de baixo** segura a barra à mostra e estraga a medida seguinte. Terminar com ele no meio da tela.
- **Flip 3D aberto engole todas as teclas:** o teste sempre fecha com Esc.
- **PowerShell chamado pelo Bash:** uma lista (`-Only a,b`, `-Actions a,b`) com `-File` chega como uma palavra só; usar
  `powershell -Command "& ..."` (o `-Only` já se corrige sozinho). E o `exit` de um script incluído com `.` **não para** quem o incluiu.
- **O cartão `power` desliga o PC de verdade:** só com `LVCONVERT_POWER_DRY=1` (P-018).
- **Uma ferramenta que roda zero testes tem de dizer RUIM**, não OK.
