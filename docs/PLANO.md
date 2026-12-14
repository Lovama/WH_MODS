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

- [ ] **Teste em andamento (14/12, ~16:25): Explorer GPU desligado.**
  Sintoma: nos primeiros ~80 s depois de ligar, mouse a ~1 fps com 500 ms de
  atraso, o Explorer não abre, janelas com a cor de destaque, o Windhawk abre
  o "toolkit" (barra sem resposta); depois o Explorer cai (XAML) e a tela
  pisca preta (~17 s gravando o dump). O dono chegou a desligar no botão
  (16:08 e 16:15, "desligamento não esperado").
  - Translucent Windows **inocentado**: desligado, travou igual (16:09). Religado.
  - **As quedas do XAML começaram em 10/12 21:20**, 6 min depois de instalar o
    Explorer GPU (lv) (21:14); nos 14 dias antes, nenhuma, e os outros mods de
    10/12 rodavam havia horas. Ele engancha `DispatchMessageW` (toda mensagem
    do Explorer, barra incluída), `ShowWindow`, `SetWindowPos`,
    `CreateWindowExW` e `UiaRaiseStructureChangedEvent`.
  - Dumps completos (16:11, 16:17, 16:18): a queda nasce em `Taskbar.View.dll`
    (código da barra) com `0x80070005` ao tratar o mouse; o Taskbar Styler
    aparece nas exceções guardadas 3–4 (`0x80070057` em
    `GetElementInstanceSetters`, erro **capturado** pelo próprio Styler, código
    do original) — sinal, não a causa.
  - Explorer GPU **inocentado** (desligado, caiu 3× às 16:27). Os 4 mods da barra
    de 10/12 (Island, Smooth Motion, Styler lv, Autohide Instant Show)
    **inocentados** (desligados, o PC travou por inteiro às 16:47 — nem
    Ctrl+Alt+Del; desligado no botão). O Context Menu (lv) é de 12/12, depois
    da 1ª queda.
  - Achado maior: 6 travamentos do PC inteiro hoje (Kernel-Power 41), 8 dumps
    de travamento da placa de vídeo em `C:\Windows\LiveKernelReports\WATCHDOG*`
    desde 22/11 e 9 reinícios do driver NVIDIA (nvlddmkm 153, último 11/12).
    Driver 32.0.16.2147; há também o vídeo virtual do Parsec.
  - Resultado (17:10): **sem mods, nada trava** → são os mods. Run Dialog (lv)
    inocentado. **Culpado 1: Instant Taskbar Thumbnail Previews (lv)** (o mouse a
    1 fps sumiu ao desligá-lo; ganchos em `HoverFlyoutModel`/`TaskbarHost`).
    **Culpado 2: Island (lv) ou Taskbar Smooth Motion (lv)**: com os dois
    desligados (e o Thumbnail), zero quedas. Os dois tratam o mouse na barra.
  - Resultado (17:12): Smooth Motion inocentado → **culpado 2: Island (lv)**.
  - Island **oficial 1.0.15 também derruba** (17:19). Símbolos da barra (o PDB que
    o Windhawk guardou em `C:\ProgramData\Windhawk\Engine\Symbols`, lido com
    dbghelp): a queda é `TaskListButton::OnPointerPressed` → `UpdateIsPressed` →
    `SharedAnimations::StartItemPressedScaleAnimation` →
    `ElementCompositionPreview::GetElementVisual` → `E_ACCESSDENIED`. O Island
    (original e fork) cria escondido o `DesktopWindowXamlSource` do cartão no
    timer da barra quando há mídia tocando; depois disso a animação de clique
    dos ícones falha. **Corrigido em 1.0.15-lv.16:** o cartão nasce só no
    primeiro clique (escolha do dono). Falta o teste do dono ao ligar o PC.
  - **Antes (17:15):** todos os mods da lista religados, menos **Island (lv)** e
    **Thumbnail Previews (lv)**. Próximo: achar o erro no código dos dois
    (a queda nasce em `Taskbar.View.dll` com `0x80070005` tratando o mouse,
    nos primeiros ~2 min depois de o Explorer abrir) e testar cada um sozinho.
    Island: o original 1.0.15 é a mesma versão do fork; testar o original diz
    se o erro é nosso ou de lá.
  - O desligamento no botão zerou `.git/refs/heads/main` (e o `origin/main`):
    consertado escrevendo o hash do último commit enviado (`git ls-remote`).
  - Dumps do Explorer voltaram para pequenos (DumpType=1): cada dump completo
    congelava o Explorer ~17 s.
  - O vigia agiu pela 1ª vez (16:18): voltou o Styler para o DLL anterior
    (mesmo código). Reinstalar o Styler depois (`tools/install.sh`).
- [ ] **Queda do Explorer 0xc000027b continua** (14/12 15:31, 15:38, 15:39,
  depois de ligar, com os 48 tratadores já protegidos): a pilha não tem **nenhum
  código de mod**, só o XAML do sistema (`Windows.UI.Xaml`, a barra de tarefas)
  reagindo ao mouse e falhando por dentro. Padrão de estilo inválido aplicado
  num estado visual (ex.: `@PointerOver`) ou animação que falha no XAML. Os
  suspeitos são os mods que mexem no XAML da barra: Taskbar Styler (tema
  DockLike), Media Island, Smooth Motion. O File Explorer Styler (oficial) é
  WinUI 3 (`Microsoft.UI.Xaml`), outro DLL. **Dumps completos ligados**
  (`HKLM\...\Windows Error Reporting\LocalDumps\explorer.exe`, DumpType=2,
  3 guardados; os 9 dumps antigos foram para `CrashDumps\antigos`; backup da
  chave em `backups/wer-antes-dumps-completos-*.reg`): na próxima queda, a
  exceção guardada mostra a mensagem e a origem. Desfazer: apagar a subchave
  `explorer.exe`.
- O vigia não enxergava nenhuma queda (procurava `<Data>explorer.exe` e o
  Windows escreve `<Data Name='AppName'>`): corrigido em 14/12. Ele também só
  culpa o último mod instalado se foi há menos de 30 min.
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
