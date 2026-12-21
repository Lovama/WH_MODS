# Painel do projeto

Atualizado em 21/12/2026, noite. **Primeiro arquivo de toda sessão.** Mostra só o que está vivo; cabe numa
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

28 mods do Windhawk (um deles liga o fundo animado) + o conversor (`lv-convert`), todos instalados. 18 mods e o conversor
mudaram na revisão geral de 21/12 (no HISTORICO); se um estranhar: `python tools/versoes.py voltar <id>`. As 6 quedas do
Explorer de 21/12 (18:42 a 19:21) foram testes meus, com a causa corrigida (P-020).

## Em andamento: revisão geral (21/12)

Correções prontas, instaladas e registradas. Falta, nesta ordem:
1. Revisar CLAUDE.md, o README das ferramentas e as receitas.
2. Com o dono **longe do PC** (os testes mexem no mouse, no teclado e na janela da frente): `flip3d.py 4 3`, `cartoes.ps1`,
   `rede.ps1`, `mods-novos.py`, `parado.py`, `janelas.py 10`.
3. Perguntar do push.

## Espera o dono

- **Windows Animations (oficial) × Window Motion (nosso):** os dois animam minimizar e restaurar; com os dois ligados, a
  janela "fantasma" do oficial fica ~100 ms por cima da já aberta. Desligar o oficial resolve. Os dois estão ligados.
- **Push da revisão geral** (repositório público): só com o sim dele.
- **15. Coluna com o tamanho das pastas:** o oficial `explorer-details-better-file-sizes` 1.6 está ligado; falta ele
  dizer se basta (fork só se faltar algo).

## Espera algo de fora

- **File Explorer Styler: voltar ao oficial** quando o Windhawk ou o `upstream-check` mostrar uma versão acima de
  1.7.2: `python tools/versoes.py ligar windows-11-file-explorer-styler`, desligar o `local@`, medir com
  `python tools/test/janelas.py 10` três vezes (deve ficar < 1 MB por janela). Contexto em P-008.

## Falta o dono ver

Os itens sem `[x]` em `docs/TESTES.md` (o `saude.py` conta). O lote mais novo é a seção "21/12: revisão geral", no fim. Antigos
ainda sem resposta: microfone no Island, atalhos por segurar Win, avisos de volume e brilho, Shift+roda = brilho, Window
Motion (ainda pisca? pode ser o P-026), Shift+X na miniatura, prateleira da Área de transferência. **Ele não quer rodada
guiada** (DECISOES): só lembrar se ele perguntar o que falta testar.

## Não sugerir de novo

Feito, recusado ou decidido; detalhes em `PROBLEMAS.md` e `DECISOES.md`.
- Memória/vazamento do Explorer → feito (P-008); medido de novo 21/12: 0,95 MB e 71 alças por janela (normal).
- 180 fps e GPU nos mods → feito (P-009 a P-014, P-019 a P-023); o resto do Magic Pointer na GPU → não vale.
- Hash no menu, renomear em lote, PDF, texto da imagem, mapa de espaço, remover fundo, favoritos → recusados.
- Cor de destaque tirada do fundo → testada e recusada (o roxo fica).
- Mover o Windhawk de disco → já está no NVMe.
- Rodada de testes guiada → só se ele pedir.
- Velocidade da internet no medidor, áreas de trabalho virtuais → recusados (21/12).

## Últimas sessões (detalhes no HISTORICO)

- **21/12 noite: revisão geral** (P-019 a P-027): vidro a 180, painel da ilha, barra escondida, laços eternos, processos
  que sumiam ao reinstalar.
- **21/12 noite:** cartão Desligar redesenhado, efeitos vivos no monitor inteiro, travas (P-018); Segurar Win 1.0.2.
- **21/12 tarde:** release v1.7 do conversor publicada (tag v1.7, e5268b2). Context Menu lv.22 (atualizar e desligar no cartão), Glass OSD 1.3 (disco cheio, GPU quente),
  Explorer medido por janela (0,95 MB e 71 alças: sem vazamento novo).
- **20/12 noite e 21/12:** lote 3 (Desligar de vidro, Win+D cortina, bateria, dicas de vidro, Menu Iniciar medido).

- **20/12 fim da tarde:** tremida dos ícones da barra resolvida (Taskbar Smooth Motion lv.6, P-017).
- **20/12 tarde:** lote 2 (Explorer GPU lv.17, Window Motion lv.10, Magic Pointer lv.9 e lv.10, Flip 3D vsync.9,
  Tema 1.1 desligado) e este painel.
- **20/12 manhã:** volume por app, Shift+X na miniatura, aviso de desfazer, medidor de quadros em todos os laços,
  peças `lv-relogio` e `lv-vidro`, Explorer GPU lv.16.
- **19–20/12:** pedidos 39–47, molas tiradas, original 1.2.3 do Explorer GPU, vazamento por janela (P-008).
