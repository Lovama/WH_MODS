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

30 mods do Windhawk (um deles liga o fundo animado) + o conversor (`lv-convert`) + o Leitor de `.md` (`lv-leitor`), todos instalados e medidos: nenhum defeito
conhecido nosso. A revisão geral de 21/12 mudou 18 mods e o conversor (HISTORICO; P-019 a P-033) e criou o `battle-sound-lv`. Se
um estranhar: `python tools/versoes.py voltar <id>`.

## Lote de 22/12 (o dono escolheu; "faça o que achar melhor")

Pronto. Palavras dele em `DECISOES.md` ("Lote de 22/12").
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
- [x] J. **Medido de novo com o monitor ligado:** painel da ilha a 177 e 168 fps. A queda para ~70 era só o monitor fora do cabo.

## Espera o dono

- **PDF → Markdown no conversor:** só se ele converte PDF toda semana (perguntado em 22/12).
- **Leitor (lv):** escolher como padrão dos `.md` (o Windows só deixa ele mesmo) e dizer se o vidro do Windows serve (DECISOES, "Leitor de .md").
- **Reiniciar o PC uma vez (P-029):** a paginação de 4 GB só vale depois disso. Conferir a linha "Último desligamento" do `saude.py` a partir do
  segundo.
- **Ideias 84, 85, 88 e 89** (IDEIAS.md): sugeridas em 22/12, não marcadas. Não repetir sem motivo novo.

## Espera algo de fora

- **File Explorer Styler: voltar ao oficial** quando o Windhawk ou o `upstream-check` mostrar uma versão acima de
  1.7.2: `python tools/versoes.py ligar windows-11-file-explorer-styler`, desligar o `local@`, medir com
  `python tools/test/janelas.py 10` três vezes (deve ficar < 1 MB por janela). Contexto em P-008.

## Falta o dono ver

Os itens `[ ]` de `docs/TESTES.md`, o mais novo em cima (o `saude.py` conta). Antigos ainda sem resposta: microfone no Island,
atalhos por segurar Win, avisos de volume e brilho, Shift+roda = brilho, Window Motion (ainda pisca? o P-026 foi resolvido em 22/12), Shift+X na
miniatura, prateleira da Área de transferência. **Ele não quer rodada guiada** (DECISOES): só lembrar se ele perguntar.

## Não sugerir de novo

Feito, recusado ou decidido; detalhes em `PROBLEMAS.md` e `DECISOES.md`.
- Memória/vazamento do Explorer → feito (P-008). O que sobra por janela (~1 MB, 4,4 MB de vídeo) não é mod nosso (P-033).
- 180 fps e GPU nos mods → feito (P-009 a P-014, P-019 a P-023); o resto do Magic Pointer na GPU → não vale.
- World of Tanks não volta da área de trabalho → feito (P-028). Desligar lento → feito (P-029), falta reiniciar.
- Windows Animations → desligado a pedido dele (P-026). Gerenciador de Tarefas → feito (P-041).
- Hash no menu, renomear em lote, PDF, texto da imagem, mapa de espaço, remover fundo, favoritos → recusados.
- Capa ampliada na ilha → tirada a pedido dele (22/12).
- Cor de destaque tirada do fundo → testada e recusada (o roxo fica).
- Mover o Windhawk de disco → já está no NVMe.
- Rodada de testes guiada → só se ele pedir.
- Velocidade da internet no medidor, áreas de trabalho virtuais → recusados (21/12).

## Últimas sessões (detalhes no HISTORICO)

- **23/12, meia-noite:** cópia diária de tudo no E: e `Restaurar.cmd`, provado num Windows limpo.
- **22/12, 23 h em diante:** programa novo, o Leitor (lv): `.md` em temas escuros, 180 fps (P-053).
- **22/12, 23 h:** ilha lv.26: cantos de 8 px como a barra, sem o brilho colorido que vazava.
- **22/12 fim da noite:** som do TIDAL na barra (P-050), volume do app em cima da miniatura, ilha lv.25 (clique abre o app maximizado, P-051), fundo
  animado 1.1 mais vivo. O Explorer caiu uma vez na troca da ilha (P-052, monitorando).
- **22/12 noite:** Barra de captura 2.1 (HDR, rolagem), Avisos de vidro 1.5 (calar, programa pesado), som ao lado do risco da barra, quem segura o
  desligamento, e os cartões que não devolviam a placa de vídeo (P-045 a P-047).
- **22/12 fim da tarde:** Som da partida 1.2.1 (P-042, P-044), Windows Animations desligado, paginação menor, Gerenciador de Tarefas.
- **21/12 noite, fim:** World of Tanks (P-028), desligar lento (P-029), barra presa (P-031), conversão × tela cheia (P-032), mod
  novo Som da partida.
- **21/12 noite: revisão geral** (P-019 a P-027): vidro a 180, painel da ilha, barra escondida, laços eternos, processos
  que sumiam ao reinstalar.
- **21/12 noite:** cartão Desligar redesenhado, efeitos vivos no monitor inteiro, travas (P-018); Segurar Win 1.0.2.
- **21/12 tarde:** release v1.7 do conversor publicada (tag v1.7, e5268b2). Context Menu lv.22 (atualizar e desligar no cartão), Glass OSD 1.3 (disco cheio, GPU quente),
  Explorer medido por janela (0,95 MB e 71 alças: sem vazamento novo).
- **20/12 noite e 21/12:** lote 3 (Desligar de vidro, Win+D cortina, bateria, dicas de vidro, Menu Iniciar medido).
- **19 e 20/12:** lotes 1 e 2, molas tiradas, original 1.2.3 do Explorer GPU, vazamento por janela (P-008), ícones da barra (P-017).
