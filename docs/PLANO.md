# Painel do projeto

Atualizado em 22/12/2026. **Primeiro arquivo de toda sessão.** Mostra só o que está vivo; cabe numa
tela. Quem mantém é a IA, ao terminar cada coisa (regras no `CLAUDE.md`, "Gerente do projeto").

| Arquivo | Para quê |
|---|---|
| `docs/DECISOES.md` | o que o dono decidiu, escolheu e recusou; como ele quer que eu trabalhe. **Ler antes de sugerir.** |
| `docs/PROBLEMAS.md` | cada problema: sintoma, causa, solução, resultado medido, lição |
| `docs/HISTORICO.md` | diário das sessões (pedido, o que foi feito, commits) |
| `docs/TESTES.md` | o que só o dono confere na tela |
| `docs/IDEIAS.md` | ideias numeradas (o dono escolhe) |
| `docs/CONEXOES.md` | contratos entre os mods |
| `docs/ai/<id>.md` | ficha de cada mod: código, ganchos, notas, armadilhas |

Antes de sugerir ou investigar qualquer coisa: `python tools/jafeito.py <palavras>`.

## Estado

30 mods do Windhawk (um deles liga o fundo animado) + o conversor (`lv-convert`), todos instalados e medidos: nenhum defeito
conhecido nosso. A revisão geral de 21/12 mudou 18 mods e o conversor (HISTORICO; P-019 a P-033) e criou o `battle-sound-lv`. Se
um estranhar: `python tools/versoes.py voltar <id>`.

## Em andamento: lote de 22/12 (o dono escolheu; "faça o que achar melhor")

Marcar aqui a cada item pronto. Palavras dele em `DECISOES.md` ("Lote de 22/12").
- [x] A. **Dois popups na cópia:** a pílula da Barra de downloads em cima do Cartão de cópia. "O menor é inútil": tirar das cópias.
- [x] B. **Ilha fechando com a barra:** a barra encolhe antes de o painel fechar e ele fica sem lugar para ir (defeito visual).
- [x] C. **66 Voltar para a partida** (cartão de vidro com a contagem) e **67 Som ao terminar**: no Som da partida.
- [x] D. **70 Colar imagem como arquivo** (Ctrl+V numa pasta).
- [x] E1. **69 Filtrar digitando** (antes só pulava para o nome).
- [x] E2. **71 Cor das pastas.**
- [x] F. **72 Captura recriada:** desenho, formas (círculo, quadrado), cores, tintas, texto; "deixe cheia de funcionalidades".
- [x] G. **Noite, tela apagada** e H. **Noite, filme com volume máximo:** mod novo `night-lv` (Win+Alt+N). O desligar em 5 min do
  Windows não precisou mudar.
- [x] I. **Testes na tela** (22/12, com o ok dele): apagar a tela, a captura inteira, Voltar para a partida e a ilha fechando com a
  barra: OK. Dois consertos: a opção de desligar o monitor saiu do Noite (P-036) e o Esc da captura (2.0.1).
- [ ] J. **Medir de novo com o monitor ligado:** com ele fora do cabo, o painel da ilha marcou ~70 fps (antes 160 a 177) e a barra de
  captura ~50, com trabalho de 1 a 2,5 ms. `python tools/test/ilha.py` diz se é só o monitor.

## Espera o dono

- **Desligar o Windows Animations (oficial):** o nosso Window Motion já faz o mesmo. Com os dois ligados, um "fantasma" fica
  ~100 ms por cima da janela restaurada, e o oficial derruba jogos de tela cheia exclusiva (P-026, P-028; o World of Tanks já
  está na exclusão dele).
- **Desligar o PC em segundos (P-029):** o Windows zera 24 GB de arquivo de paginação a cada desligamento
  (`ClearPageFileAtShutdown`). Voltar ao padrão expõe os restos de memória nesse arquivo a quem levar o SSD.
- **Push** da revisão e do fim da noite (repositório público): só com o sim dele.

## Espera algo de fora

- **File Explorer Styler: voltar ao oficial** quando o Windhawk ou o `upstream-check` mostrar uma versão acima de
  1.7.2: `python tools/versoes.py ligar windows-11-file-explorer-styler`, desligar o `local@`, medir com
  `python tools/test/janelas.py 10` três vezes (deve ficar < 1 MB por janela). Contexto em P-008.

## Falta o dono ver

Os itens `[ ]` de `docs/TESTES.md`, o mais novo em cima (o `saude.py` conta). Antigos ainda sem resposta: microfone no Island,
atalhos por segurar Win, avisos de volume e brilho, Shift+roda = brilho, Window Motion (ainda pisca? pode ser o P-026), Shift+X na
miniatura, prateleira da Área de transferência. **Ele não quer rodada guiada** (DECISOES): só lembrar se ele perguntar.

## Não sugerir de novo

Feito, recusado ou decidido; detalhes em `PROBLEMAS.md` e `DECISOES.md`.
- Memória/vazamento do Explorer → feito (P-008). O que sobra por janela (~1 MB, 4,4 MB de vídeo) não é mod nosso (P-033).
- 180 fps e GPU nos mods → feito (P-009 a P-014, P-019 a P-023); o resto do Magic Pointer na GPU → não vale.
- World of Tanks não volta da área de trabalho → feito (P-028). Desligar lento → causa achada (P-029), é decisão dele.
- Hash no menu, renomear em lote, PDF, texto da imagem, mapa de espaço, remover fundo, favoritos → recusados.
- Cor de destaque tirada do fundo → testada e recusada (o roxo fica).
- Mover o Windhawk de disco → já está no NVMe.
- Rodada de testes guiada → só se ele pedir.
- Velocidade da internet no medidor, áreas de trabalho virtuais → recusados (21/12).

## Últimas sessões (detalhes no HISTORICO)

- **21/12 noite, fim:** World of Tanks (P-028), desligar lento (P-029), barra presa (P-031), conversão × tela cheia (P-032), mod
  novo Som da partida.
- **21/12 noite: revisão geral** (P-019 a P-027): vidro a 180, painel da ilha, barra escondida, laços eternos, processos
  que sumiam ao reinstalar.
- **21/12 noite:** cartão Desligar redesenhado, efeitos vivos no monitor inteiro, travas (P-018); Segurar Win 1.0.2.
- **21/12 tarde:** release v1.7 do conversor publicada (tag v1.7, e5268b2). Context Menu lv.22 (atualizar e desligar no cartão), Glass OSD 1.3 (disco cheio, GPU quente),
  Explorer medido por janela (0,95 MB e 71 alças: sem vazamento novo).
- **20/12 noite e 21/12:** lote 3 (Desligar de vidro, Win+D cortina, bateria, dicas de vidro, Menu Iniciar medido).
- **19 e 20/12:** lotes 1 e 2, molas tiradas, original 1.2.3 do Explorer GPU, vazamento por janela (P-008), ícones da barra (P-017).
