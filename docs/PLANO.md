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

- [ ] **Windhawk parado desde 13/12 22:48.** Depois do laço de quedas de
  22:44–22:48 o serviço `windhawk` ficou parado (o dono fechou, ou ele parou):
  nenhum mod está carregado. Religar só com o OK do dono, depois das
  correções abaixo (já instaladas no disco, carregam quando ele voltar).
- [ ] **Queda do Explorer 0xc000027b** em `Windows.UI.Xaml.dll+0x90d4d3`.
  Duas famílias (2026-12-14, `tools/test/dumpstack.py`):
  - **A, laços depois de ligar o PC** (12/12 23:56, 6×; 13/12 22:44, 5×): a
    pilha é entrada de ponteiro (InputHost → XAML). O
    `HookedRealDefWindowProcWorker` do Translucent Windows aparece, mas só
    repassa (todo `DefWindowProc` passa por ele). Um tratador XAML que lança
    exceção dá exatamente isso. **Feito:** os 48 tratadores e `TryEnqueue` sem
    proteção (Media Island 31, Styler 10+, Smooth Motion 2) ganharam `try` +
    `LvHandlerFailed` (grava `%LOCALAPPDATA%\lv-erros.log`). Se o laço parar e
    o arquivo mostrar um tratador, achamos o culpado.
  - **B, quedas soltas** (18:50, 19:19 de 13/12 e antes): só código do
    Explorer na pilha, nenhum mod.
  - Próximo passo se voltar a cair, só com o OK do dono: dumps completos
    (LocalDumps DumpType=2 no HKLM), que guardam a exceção guardada com a
    pilha de origem. Não precisa baixar símbolos: as DLLs dos mods exportam os
    nomes (`--export-all-symbols`).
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
