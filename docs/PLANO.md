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

- [ ] **Queda do Explorer 0xc000027b** em `Windows.UI.Xaml.dll+0x90d4d3`
  (erro não tratado num callback do XAML) desde 10/12, 25 vezes até 13/12
  (19:19 a última, sem nenhum mod na pilha). Os dumps em
  `%LOCALAPPDATA%\CrashDumps` não guardam a pilha do erro. Próximo passo,
  só com o OK do dono: dumps completos (LocalDumps DumpType=2, no HKLM) e os
  símbolos da Microsoft (download), para achar a origem. Leitor de dumps:
  `tools/test/dumpstack.py`.
- [ ] **Testes do dono** que faltam (detalhes em `docs/TESTES.md`): ejetar
  um pendrive em uso de verdade (Em uso); capa ampliada e um download de
  verdade (Media Island / Progresso na ilha); miniaturas da barra; Win+V no
  dia a dia.
- [ ] **Release v1.6 do conversor** (`release/lv-convert-1.6-win-x64.zip`):
  aprovada; espera o "pronto" do dono para conferir o formulário no GitHub e
  publicar.
- Pendências pequenas que precisam de pergunta ao dono antes: `hoverSpring`
  do Taskbar Smooth Motion ainda é mola; o fade do Desktop Marquee ainda usa
  timer de 16 ms; o Flip 3D ainda tem passos de mola do original.

## Depois (só se o dono pedir)

- Itens 23–27 e 29 do lote de 2026-12-13.
- A lista de 50 ideias de 2026-12-14 (mods novos e melhorias): o dono ainda
  não escolheu.
- Recusados (não fazer sem ele pedir): 17 (favoritos no menu), 18 (Terminal
  aqui / copiar conteúdo), e os do `CLAUDE.md` (copiar texto da imagem, PDF,
  mapa de espaço, remover fundo).
