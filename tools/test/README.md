# Ferramentas de teste

Compilar uma vez: `tools/test/build.sh` (gera `bin/`, fora do git).

| Ferramenta | Para quê |
|---|---|
| `card.ps1 -Tool <destino> -Files <arq>` | **Comece por este.** Abre o cartão pelo hospedeiro, faz as ações (padrão: espera e Esc) e responde numa linha: fps, lentos, pior quadro, saída, erros do log, OK/RUIM |
| `cartoes.ps1 [-Only peek,trim]` | Todos os cartões (Espiar, opções, ferramentas) numa rodada, com as amostras; uma linha por cartão e um resumo. Abre janelas em primeiro plano: PC livre |
| `amostras.py [--novo]` | Gera as amostras (foto, vídeo, áudio, pdf, zip, pastas) em `%LOCALAPPDATA%\lv-amostras`, nada do dono |
| `bin/stagehost.exe "<flags> <destino> @lista" fg` | Roda o `lv-stage.dll` como o Explorer faz, em primeiro plano (180 fps). Testar um cartão antes de instalar: um erro aqui não derruba o Explorer |
| `tooltest.ps1` | Abre um cartão (pelo stagehost com `-Dll`), manda teclas/cliques por mensagem e mostra o log (fps em "quadros:") |
| `keys.ps1 "win+v" "down" "enter" "fg"` | Teclas de verdade (SendInput); `fg` mostra a classe da janela da frente |
| `pasteform.ps1 -Out <arquivo>` | Janela com caixa de texto que grava o que foi colado (elevada se aberta pelo shell elevado) |
| `winmsg.ps1 -Class <classe>` | Retângulo de uma janela, ou tecla/clique por mensagem |
| `bin/hoverat.exe x y ms ...` | Move o mouse de verdade (o hover do XAML só reage a isso) |
| `bin/latencia.exe [n] [ms]` | Atraso do mouse do SendInput até a entrada bruta (passa por todos os ganchos de baixo nível): mediana, p99, pior. 19/12: 0,13 / 0,3 / < 0,7 ms com os 7 ganchos |
| `animacao.py <x0,y0,x1,y1> [--ms N] -- <comando>` | **Fiscal de animação.** Grava cada quadro que o DWM compõe na região (`bin/quadros.exe`, Duplicação da Área de Trabalho, 180 Hz), roda o comando que dispara a animação e julga numa linha: fps, quadros perdidos, mola (passou do ponto/voltou), devagar-rápido-devagar (terços), duração → OK/RUIM. Cartões com `WDA_EXCLUDEFROMCAPTURE` não aparecem: build de teste sem isso |
| `conversoes.py [destino...] [--office]` | **Teste das conversões.** Cada destino com as amostras pelo `lv-convert.exe --nogui --out` (sem palco), conferindo a saída (existe, abre, formato, tamanho); uma linha por caso. Saídas em `%TEMP%\lv-conversoes`, para a Lixeira no fim. `--office` inclui PDF→Word/texto (abre o Word escondido) |
| `burst.ps1` + `score.py` | Fotos da barra a cada ~16 ms durante um movimento, e a luminância de cada uma (ver fade, deslize) |
| `ilha-contador.py [s]` | Simula um download na tabela da ilha (baixando, pausado, pronto, falhou) para ver o contador; sem música tocando |
| `bin/readprog.exe <ms>` | Mostra a tabela de progresso `Local\lv-convert-progress` (ilha) quando muda |
| `dbwin.py <s> [filtro]` | Lê o `Wh_Log` dos mods (OutputDebugString) sem o DebugView |
| `dumpstack.py <dmp>` | Lê um dump do Explorer: exceção, pilha e mods carregados |
| `simbolos.py <dll> <desloc>...` | Dá nome a quadros de um DLL do Windows (Taskbar.View...) com os PDBs que o Windhawk guardou |
| `clique-barra.ps1 [-Tries N]` | Reinicia o Explorer e aperta um botão da barra assim que ele aparece; conta as quedas novas. Reproduz a queda "ao ligar o PC" sem reiniciar (15/12: Smooth Motion). Mata o Explorer |
| `alcas.py [--vigiar s n] [--linhas]` | Alças, memória, GDI e USER do Explorer por tipo; `--vigiar` mostra o que cresce; `--linhas` agrupa as linhas de execução pelo módulo onde começam (vazamentos) |
| `mods-novos.py [<teste>] [--copia]` | Os 5 mods de 14/12 sem teclado (mensagens às janelas deles): aviso, cartão de atalhos, barra de captura (primeiro plano, conta-gotas, foto), rolagem suave (Editor do Registro), cartão de cópia (`--copia`: 1 GB dentro de `E:\lv-teste-copia`, para a Lixeira no fim). Confere que o Explorer não caiu e o `lv-erros.log`. Usa a tela |
| `fundo.py [--segundos N]` | **Fundo animado.** Liga o marcador na cópia do mod (ou, sem o mod, roda uma cópia própria com ele) (número do quadro em 8 quadrados pretos/brancos), mostra a área de trabalho (minimiza tudo e devolve depois), grava pela tela e julga numa linha: fps na tela, batidas sem quadro novo, CPU, foto → OK/RUIM. PC livre |

Armadilha: abrir uma janela de teste com `explorer.exe <arquivo>` cria um Explorer "de fábrica" a mais,
com todos os mods carregados de novo. Prefira janelas abertas direto pelo shell.

| `rede.ps1 [-Only maisnovo,maximizar-e,reabrir,maximizar,animacao,centralizar]` | **Testes do dono feitos sozinhos** (20/12): mais novo primeiro e de novo depois de ordenar por nome (Explorer GPU), Ctrl+Shift+T reabre a pasta fechada, Win+E e Paint maximizados, abrir/fechar janela anima a ≥ 165 fps (Window Motion, pelo `lv-quadros.log`), Executar sem maximizar (Centralizar). Abre e fecha só as próprias janelas; teclas de verdade: PC livre, ~40 s |
| `janelas.py [N=10]` | **Vazamento por janela do Explorer** (20/12): abre e fecha N janelas (Win+E) e mostra MB, alças, GDI e USER que cada uma deixou no Explorer principal. Normal: < 1 MB e ~63 alças. Para achar o culpado: `versoes.py desligar <id>`, esperar ~6 s, medir de novo. Teclas de verdade: PC livre |
