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
| `burst.ps1` + `score.py` | Fotos da barra a cada ~16 ms durante um movimento, e a luminância de cada uma (ver fade, deslize) |
| `bin/readprog.exe <ms>` | Mostra a tabela de progresso `Local\lv-convert-progress` (ilha) quando muda |
| `dbwin.py <s> [filtro]` | Lê o `Wh_Log` dos mods (OutputDebugString) sem o DebugView |
| `dumpstack.py <dmp>` | Lê um dump do Explorer: exceção, pilha e mods carregados |
| `simbolos.py <dll> <desloc>...` | Dá nome a quadros de um DLL do Windows (Taskbar.View...) com os PDBs que o Windhawk guardou |

Armadilha: abrir uma janela de teste com `explorer.exe <arquivo>` cria um Explorer "de fábrica" a mais,
com todos os mods carregados de novo. Prefira janelas abertas direto pelo shell.
