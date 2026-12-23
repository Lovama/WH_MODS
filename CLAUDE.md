# WH_MODS: a rede (lv)

> **Comece por `docs/PLANO.md`** (o painel: o que está vivo) e `docs/DECISOES.md` (o que o dono
> decidiu e recusou). Antes de mexer num mod, leia a ficha dele em `docs/ai/<id>.md` (índice em
> `docs/ai/README.md`). Antes de sugerir ou investigar qualquer coisa: `python tools/jafeito.py <palavras>`.

Mods do Windhawk e o conversor `lv-convert`, feitos para funcionarem juntos
como uma rede. Autor: Lovama (github.com/Lovama/WH_MODS, público). O dono
fala português do Brasil: toda a interface e as respostas em pt-BR.

## Regras do dono (valem para tudo)

- **180 Hz, nem mais nem menos.** Monitor de 179,961 Hz (RTX 3060). Todo
  quadro preso ao vsync/relógio do compositor; movimento calculado pelo tempo
  do quadro, nunca passos fixos de 16 ms nem `SetTimer`. Um laço que gira
  sem esperar (milhares de fps) também é erro: veja o `RunLoop` do conversor.
- **GPU sempre que possível** (D3D11 + D2D + DirectComposition). Trabalho de
  conversão pesado vai para a CPU, só onde a GPU não ganha.
- **Sem mola.** Animações devagar-rápido-devagar (`EaseInOut` cúbico) com um
  leve fade. Nada de overshoot ou bounce.
- **Mouse instantâneo.** Tudo o que o mouse faz (hover, clicar, selecionar itens) aparece e some no mesmo
  quadro. O único atraso + fade é o retângulo de seleção da área de trabalho (Desktop Marquee Fade); qualquer
  outro fade ligado ao mouse, se houver, no máximo ~50 ms.
- **Tamanhos nativos do Windows.** Texto 12–14 px Segoe UI Variable a 100%;
  nunca aumentar a interface.
- **Vidro ao vivo** (captura WGC + blur D2D), com `WDA_EXCLUDEFROMCAPTURE`;
  nunca congelar o fundo numa imagem.
- **Qualidade máxima** (sombras, filtros, blur): a GPU sobra.
- Nada que apague dados sem volta: Lixeira, `FOF_ALLOWUNDO` (Ctrl+Z na pasta)
  ou uma cópia nova ao lado do original.
- Antes de mudar um mod, perguntar ao dono o que ele quer (com opções). Quando ele já escolheu uma lista
  e disse para fazer tudo (20/12: "sem ficar perguntando"), seguir até o fim com padrões sensatos dentro
  destas regras e só perguntar o que for irreversível, publicar, ou decisão só dele.

## Gerente do projeto (o dono, 20/12: "você é meu agente... sem se esquecer")

A IA é a gerente do projeto: mantém os registros sozinha, sem o dono pedir. A memória entre sessões são estes
arquivos; o que não estiver neles se perde.

- **Começo da sessão:** ler o resumo do `saude.py` (traz o painel), o `docs/PLANO.md` e o `docs/DECISOES.md`.
- **Antes de sugerir qualquer coisa** (ideias, melhorias, investigações): `python tools/jafeito.py <palavras>`.
  O que já foi feito, recusado ou decidido não volta como sugestão. Se voltar a fazer sentido, dizer por que
  (o que mudou) em vez de sugerir como novo.
- **Ao terminar cada item** (no mesmo commit):
  - ficha do mod: nota nas **Notas** (nunca dentro do bloco `<!-- auto -->`, que o `ficha.py` apaga) com a versão,
    o que mudou, por quê e o resultado medido;
  - `docs/HISTORICO.md`: a sessão do dia, no formato do topo do arquivo;
  - `docs/PROBLEMAS.md`: se havia um problema (sintoma → causa → solução → resultado → lição), com o próximo P-NNN;
  - `docs/DECISOES.md`: toda escolha ou recusa do dono, com a data e as palavras dele;
  - `docs/PLANO.md`: o painel (tirar o que acabou, pôr o que ficou esperando);
  - `docs/TESTES.md` (o que só o dono vê), `docs/IDEIAS.md` (marcar feito/recusado), `docs/CONEXOES.md`.
- **Travas:** a de commit recusa versão nova de um mod sem nota na ficha e sem o HISTORICO (`tools/registro.py`);
  o `saude.py` acusa painel velho (mod mudou depois do PLANO).
- **Erro meu** (sugerir o que já existe, esquecer um registro, afirmar sem conferir): registrar no HISTORICO da
  sessão e, se ensinar algo, virar regra aqui ou uma trava.

## Como trabalhar aqui

- Achar código sem ler arquivos inteiros: `python tools/where.py <nome>` (onde é
  definido) e `python tools/where.py -f <arquivo> [filtro]` (sumário com linhas).
- Compilar e instalar eu mesmo, depois de cada mudança, pelo Bash (elevado; o
  `bash` do PowerShell é o WSL e falha):
  - mods: `tools/check.sh <arquivo .wh.cpp>` (compila 32 e 64 bits) e `tools/install.sh <arquivo>` (grava os
    padrões das configurações novas e refaz o bloco automático da ficha).
  - conversor: `tools/build-converter.sh` (gera `lv-convert.exe` e
    `lv-stage.dll` em `%LOCALAPPDATA%\Programs\lv-convert`).
- Conferências automáticas (não pular):
  - `tools/check.sh` roda o **fiscal das regras** (`tools/regras.py`: mola,
    animação por timer, hover com fade, `BrushTransition`, tratador XAML sem
    `try`, linha de execução com WinRT sem `try`, mod de ferramenta com
    `@architecture` ou que não espera o processo velho, texto > 14 px, configuração que
    o Windhawk recusaria, janela escondida ou restaurada sem saber se é de um jogo). Caso novo
    para o build; um caso conferido e aceito vai para `tools/regras-ok.txt`.
  - `tools/install.sh` termina com `tools/verify.sh`: a DLL nova carregou? o
    processo caiu? algum tratador falhou? Uma linha, OK ou RUIM.
  - No começo de cada sessão o hook roda `tools/saude.py` (Windhawk rodando?
    quedas e laços de quedas, `%LOCALAPPDATA%\lv-erros.log`, instalado ≠
    repositório, fichas velhas, PLANO). Ler o resumo antes de começar.
  - A trava de commit (`tools/githooks/pre-commit`, ligada por
    `git config core.hooksPath tools/githooks`) recusa `backups/`, `release/`,
    `.reg`, e-mail pessoal, casos novos do fiscal e fichas velhas.
- Rede de segurança: o `install.sh` guarda cada versão (`python tools/versoes.py
  voltar <id>` reinstala a anterior). A tarefa `lv-vigia` (`tools/vigia.py`)
  volta sozinha o mod suspeito num laço de quedas do Explorer, mede o Explorer
  (vazamentos) e tira retratos das configurações (`tools/config.py mudou`). Uma vez por dia copia tudo para outro disco
  (`tools/copia.py`; ao lado, o `Restaurar.cmd`). Pasta ou chave nova de um mod ou programa: pôr no `files()` ou `regs` dele.
- **Teste que toma o mouse, o teclado, a tela ou a janela da frente: avisar o dono e esperar o ok**, e dizer quando
  acabou. Se ele disse que saiu, vale até ele voltar. Os testes têm trava (`livre.ps1`, `tela.py`); com o ok, `LV_TESTE_JA=1`.
- **Desligar um mod (até o oficial, até por um minuto) ou mudar o Windows: só com o ok dele.** Para isolar um defeito,
  antes procurar outra prova (`barra_topo.py --isolar`; repetir onde o mod não age).
- Depois de mexer na base dos cartões (`ui.inc`) ou antes de uma release:
  `powershell -NoProfile -File tools/test/cartoes.ps1` (todos os cartões).
- Todo tratador de evento XAML (e `TryEnqueue`) começa com `try {` e termina em
  `catch (...) { LvHandlerFailed(...) }`: uma exceção que escapa derruba o
  Explorer inteiro (0xc000027b). O `LvHandlerFailed` grava em `lv-erros.log`.
  Linha de execução nova: `LvThread(L"Nome", [] { ... })`, que não deixa a
  exceção virar `std::terminate`. `auto_revoke` só desregistra: não dispensa o `try` (P-064).
- **Sair limpo:** o que o mod deixa numa linha do Explorer (linha solta, `TryEnqueue`, timer, janela) precisa ser esperado no `Wh_ModUninit`; se ainda roda,
  prender a DLL (P-062). A linha da janela nunca espera outra linha terminar (P-063).
- **Peças compartilhadas** (`shared/*.h`): copiadas para dentro dos mods entre
  marcadores `// ==lv-shared <peça>==` por `tools/shared.py` (o `check.sh`
  atualiza; a trava recusa cópia divergente). Corrigir em `shared/`, nunca no
  mod. Mod novo: `python tools/shared.py inserir <mod> lv-base`.
- Receitas (skills do projeto em `.claude/skills/`): `testar-cartao`,
  `mod-novo` (também fork e versão nova), `queda-explorer`, `publicar-release`.
- Testes: o `tools/test/README.md` diz qual ferramenta usar para cada mudança. Não recriar no scratchpad. O que só se
  confirma vendo a tela vai para o topo do `docs/TESTES.md` (o dono testa).
- Relógio: todo laço de animação numa linha própria espera o quadro com a peça `lv-relogio`
  (`LvFrameClock clock; ... if (!clock.Wait(stop)) break;`), nunca uma cópia da espera do compositor.
- Medidor de quadros: todo laço de animação novo usa a peça `lv-quadros`
  (`Begin`/`End`/`Report`); o `saude.py` lê o `%LOCALAPPDATA%\lv-quadros.log`. Ritmo
  abaixo de 5 ms = laço sem esperar (erro). O que só desenha quando algo muda (vidro com o fundo parado, barra de
  captura) é julgado pelo trabalho (< 5,6 ms): lista `ON_DEMAND` no `saude.py`.
- **Só trabalhar quando algo muda:** nada de laço ou timer eterno perguntando; dormir até um evento. Conferir com
  `python tools/test/parado.py`.
- Antes de mexer no registro de um mod, exportar a chave para `backups/`
  (só local, no `.gitignore`). Git Bash converte `/y` e `HKLM\…` em caminhos:
  `MSYS_NO_PATHCONV=1 reg …`. A chave de um mod é
  `HKLM\SOFTWARE\Windhawk\Engine\Mods\local@<id>`.
- `python tools/conflicts.py` (o `check.sh` já roda) olha os ganchos dos nossos mods e dos oficiais ligados;
  versão nova de um original: `python tools/upstream-merge.py <id>`.
- Ao terminar algo importante: atualizar as **Notas** da ficha, o
  `docs/PLANO.md` e o que mais o item tocar. O que não estiver num `.md` se
  perde na próxima sessão.
- Commits como Lovama, com a linha `Co-Authored-By` do Claude. Nunca pôr o
  e-mail real nem `backups/` no repositório.
- Armadilhas que valem para tudo:
  - `windhawk.exe` é 32 bits: mod de ferramenta sem `@architecture x86-64`,
    e com uma linha de execução própria, senão o processo fecha.
  - Janela de um jogo em tela cheia não se esconde nem se restaura por fora (P-028), quem esconde uma janela que volta
    avisa a barra (P-031), e janela nossa do tamanho do monitor leva a marca `NonRudeHWND` (P-032): ver CONEXOES.
  - Processo sem a janela em primeiro plano: o DWM aceita só 30 quadros/s.
    Por isso as animações do conversor rodam dentro do Explorer (`lv-stage.dll`).
  - Um Explorer aberto pelo shell elevado é outro processo, com todos os mods,
    e os fps de lá não valem.
  - O cartão Desligar (`power`) só se testa no hospedeiro com `LVCONVERT_POWER_DRY=1`. No Explorer de verdade, nunca
    sem o arquivo `%LOCALAPPDATA%\lv-power-dry` recém-mexido: um teste já desligou o PC do dono (P-018).
  - Um erro numa ferramenta do conversor derruba o Explorer (ela roda dentro
    dele): testar pelo hospedeiro da DLL antes de instalar (`testar-cartao`).
  - `DCompositionWaitForCompositorClock` pode voltar na hora (visto no `windhawk.exe`):
    medir o intervalo e cair no `DwmFlush` se voltou em < 3 ms.
  - O dono deixa janelas abertas (Bloco de Notas, pastas): teste só fecha o que ele
    mesmo abriu. O Bloco de Notas abre como aba; para "janela nova" usar o Paint.
  - Mods oficiais em uso também entram na investigação (vazamentos, quedas). Hoje
    o File Explorer Styler roda como `local@` com a correção do autor (ver PLANO).

## Mapa

```
mods/<mod>/<id>.wh.cpp   os mods (forks com -lv.N / -vsync.N; próprios 1.x)
upstream/                originais dos forks, para comparar
converter/lv-convert.cpp conversor + Espiar (um arquivo, duas saídas:
                         lv-convert.exe e lv-stage.dll com LV_STAGE_DLL)
converter/tools/*.inc    ferramentas e cartões (ui.inc é a base; ver a ficha lv-convert)
fundo/lv-fundo.cpp       o fundo animado (programa à parte; tools/build-fundo.sh; MEDIDAS.md)
leitor/                  o Leitor de .md (programa à parte, WebView2; tools/build-leitor.sh; ficha lv-leitor)
tools/                   check, install, build-converter, conflicts, upstream-check,
                         seed_settings, where (índice), ficha (fichas da IA),
                         regras (fiscal), verify (depois de instalar), saude (estado),
                         versoes (voltar), vigia (tarefa lv-vigia), config (retratos),
                         shared (peças), upstream-merge (original novo → fork),
                         jafeito (já fizemos isso?), registro (trava das notas)
tools/githooks/          trava de commit
shared/                  peças compartilhadas (lv-base: LvHandlerFailed, LvThread; lv-vidro: o vidro
                         ao vivo dos cartões; lv-quadros: medidor de quadros → lv-quadros.log;
                         lv-relogio: LvFrameClock, o relógio de 180 Hz para laços de animação;
                         lv-um-so: um Explorer só; lv-processo: um processo só por mod de ferramenta; lv-na-linha: rodar na linha da barra;
                         lv-cartao: um cartão de vidro pronto; lv-tela-cheia: há um jogo na frente?; lv-jogo: esta janela é de um jogo?;
                         lv-hdr: a cor certa de um monitor em HDR; lv-costura: emenda fotos de uma página que rola;
                         lv-som-app: este som é de qual botão da barra?; lv-captura: fechar uma captura sem prender a linha)
tools/test/              ferramentas de teste (README lá: o que rodar para cada mudança)
.claude/skills/          receitas: testar-cartao, mod-novo, queda-explorer, publicar-release
docs/ai/                 uma ficha por mod (ler antes do código)
docs/PLANO.md            o painel: o que está vivo (primeiro arquivo da sessão)
docs/DECISOES.md         o que o dono decidiu, escolheu e recusou; como ele quer que eu trabalhe
docs/PROBLEMAS.md        cada problema: sintoma, causa, solução, resultado, lição (P-NNN)
docs/IDEIAS.md           ideias de mods para pedir (numeradas)
docs/HISTORICO.md        diário das sessões (pedido, o que foi feito, commits)
docs/CONEXOES.md         os contratos entre os mods (ler antes de ligar dois mods)
docs/TESTES.md           o que só o dono vê, o mais novo em cima (TESTES-antigos.md: arquivo)
```

## Como as peças conversam

- **Context Menu (lv)** monta o menu. Itens de conversão e ferramentas têm
  ids `kConvertBase + i` e um "destino" (string) em `ss.convertTargets`.
  `StartConvert` copia o `lv-stage.dll` e roda `LvStageRun("<flags> <destino> @lista")`
  numa linha de execução dentro do Explorer (180 Hz porque o Explorer está em
  primeiro plano).
- **lv-convert / lv-stage** (`Main`): destino de conversão → palco (animação
  no Explorer) + processo `--worker` que converte e publica o progresso pelo
  `Wire` e na tabela da ilha; `--options`, `--peek`, `clip` e as ferramentas →
  um cartão de vidro desenhado dentro do Explorer. A tabela das ferramentas
  e onde aparecem no menu: `docs/ai/lv-convert.md`.
- **Tema (lv)**, item-rect do Explorer GPU, `LvMotionSkip`, progresso na
  Media Island, `LvOwnGlass`, o histórico da Área de transferência: ver
  `docs/CONEXOES.md`.

Ideias que o dono recusou (não fazer sem ele pedir): copiar texto da imagem
(o Magic Pointer já faz), PDF (extrair/dividir), mapa de espaço (ele usa o
TreeSize), remover fundo com IA, favoritos no menu.
