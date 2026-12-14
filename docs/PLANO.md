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
- [ ] **Rodar `tools/test/cartoes.ps1` com o PC livre** (abre 16 cartões em
  primeiro plano, ~2 min; a primeira rodada, em 14/12, parou porque alguém
  abriu um jogo). Não rodar com jogo aberto.
- Violações de regra que ficaram (aceitas em `tools/regras-ok.txt`, perguntar
  ao dono antes de mexer): a física da Media Island é amortecida (não passa do
  ponto, mas não é EaseInOut); o indicador de deslize do Explorer GPU usa mola;
  o Flip 3D ainda tem passos de mola do original.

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
