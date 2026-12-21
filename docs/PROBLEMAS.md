# Problemas: o que deu errado, por quê, como resolvemos

Um registro por problema, com o mesmo formato sempre: **sintoma** (o que o dono viu ou a medida mostrou),
**causa**, **solução**, **resultado medido**, **como testar** e **lição**. O detalhe técnico fica na ficha do mod
(`docs/ai/<id>.md`); o dia a dia, no `HISTORICO.md`. Antes de investigar algo, procurar aqui:
`python tools/jafeito.py <palavras>`.

Problema novo: o próximo número, no topo da tabela e no topo da lista. Status: **aberto**, **monitorando**
(corrigido, mas ainda sem prova do uso real) ou **resolvido**.

| ID | Data | Mod | Problema | Status |
|---|---|---|---|---|
| P-018 | 21/12 | Cartão Desligar (teste meu) | Um teste desligou o PC do dono de verdade | resolvido |
| P-017 | 20/12 | Taskbar Smooth Motion | Ícones da barra tremiam ao abrir/fechar um app | resolvido |
| P-016 | 20/12 | Flip 3D | Alt+Tab 3D sumiu depois de instalar a vsync.9 | monitorando |
| P-015 | 20/12 | testes | Teste abria `explorer.exe` a mais | resolvido |
| P-014 | 20/12 | Magic Pointer | Onda (Ripple) gastava 4 ms de CPU; animações a 135 fps | resolvido |
| P-013 | 20/12 | Window Motion | Quadros de 4,8–5,4 ms | resolvido |
| P-012 | 20/12 | Explorer GPU | Mais de 180 fps com o mouse; janela/aba nova travava 21–44 ms | resolvido |
| P-011 | 20/12 | Explorer GPU | 205–314 fps nas transições | resolvido |
| P-010 | 20/12 | Magic Pointer | Animações presas em 60 Hz | resolvido |
| P-009 | 20/12 | Smooth Cursor (e o relógio de todos) | 1939 fps: laço sem esperar | resolvido |
| P-008 | 20/12 | File Explorer Styler (oficial) | Explorer +16 MB por janela (chegou a 2,2 GB) | resolvido (provisório) |
| P-007 | 19/12 | Explorer GPU | Cor de destaque rosada depois do original 1.2.3 | resolvido |
| P-006 | 19/12 | Window Motion | Não animava (gancho falhava com 126) | resolvido |
| P-005 | 15/12 | Taskbar Smooth Motion | Explorer caía ao ligar o PC (1º clique na barra) | resolvido |
| P-004 | 14/12 | Barra de captura | Vazamento a cada reinstalação | resolvido |
| P-003 | 14/12 | git | Desligar no botão zerou o `main` | resolvido |
| P-002 | 14/12 | Windows (dumps) | Tela preta de ~17 s a cada queda | resolvido |
| P-001 | 10–14/12 | Island, Instant Thumbnail Previews | Travamento ao ligar o PC; quedas do XAML | resolvido |

---

### P-018 · Um teste meu desligou o PC do dono · resolvido
- **Sintoma:** 21/12 16:56, o dono: "seu engraçadinho, você desligou meu PC". Log: `[6872] ferramenta: power` às
  16:56:32.087 e `desligar: Desligar` (sem "teste") às 16:56:34.024, no Explorer.
- **Causa:** abri o cartão de verdade no Explorer para conferir, e lá a `LVCONVERT_POWER_DRY` do meu terminal não
  vale. Anel + efeito somam 1,7 s: a confirmação veio ~0,2 s depois de abrir, antes do Esc do teste. O mais provável
  (não provado): o cartão tomou o teclado enquanto o dono digitava e um Espaço/Enter confirmou o Desligar.
- **Solução:** (1) o cartão ignora teclas e cliques nos primeiros 400 ms, menos o Esc; (2) só o Enter confirma, nunca
  o Espaço; (3) modo de teste que vale no Explorer: `%LOCALAPPDATA%\\lv-power-dry` mexido há menos de 2 min; (4) o
  `keys.ps1` se recusa a mandar teclas com o cartão na frente sem esse arquivo.
- **Resultado:** no hospedeiro: Enter ao abrir → nada; Espaço → nada; só o arquivo, sem a variável → "teste, nada
  feito"; `keys.ps1` recusou.
- **Lição:** ação sem volta nunca se testa no processo real; a trava de teste tem de valer onde o teste roda.

### P-017 · Ícones da barra tremiam ao abrir ou fechar um app · resolvido
- **Sintoma:** o dono: abrir ou fechar um app que não está fixado e encostar o mouse na barra faz os ícones "darem
  uma tremida". Log (`debugLog` + `LoggingEnabled`, `tools/test/dbwin.py`): ao abrir o Paint, o grupo ia +22, 0,
  +22, 0 px em ~0,4 s e voltava de novo no próximo segundo; ao fechar, +9, -1, -8 px.
- **Causa:** o próprio mod. `RectOf` media a posição com `TransformToVisual`, que **conta a `Translation` que o mod
  põe no elemento**. Com um ícone deslizando, a passada de layout seguinte o via fora do lugar e mandava deslizar de
  volta, e assim por diante. Primeiro achei que fosse o Windows (o vai e vem "acertava" no tique do relógio) e
  testei segurar os ícones até o layout assentar e forçar um re-layout: nada disso era a causa, e foi desfeito.
  Com o Taskbar Styler desligado acontecia igual (não é ele).
- **Solução (lv.6):** `RectOf` soma a posição do pai (`TransformToVisual` do pai) ao `ActualOffset` do elemento,
  que é só layout. Uma linha de mudança; o resto igual à lv.5.
- **Resultado:** duas rodadas abrindo e fechando o Paint: só o fundo da barra alarga e estreita (497,5 ↔ 541,5 px),
  nenhum ícone vai e volta. Falta o dono ver com o mouse de verdade (TESTES).
- **Lição:** ao medir um elemento que o próprio código anima, usar a posição de layout (`ActualOffset`,
  `LayoutInformation`), nunca `TransformToVisual` do próprio elemento. E medir antes de inventar remédio: a
  primeira hipótese (o Windows) custou três versões jogadas fora.

### P-016 · Flip 3D: o Alt+Tab 3D sumiu depois de instalar a vsync.9 · monitorando
- **Sintoma:** o dono: "meu Alt+Tab perdeu os cartões 3D". O Alt+Tab era o do Windows.
- **Causa:** o processo de ferramenta (`windhawk.exe -tool-mod "local@alt-tab-flip-3d-vsync"`) não estava
  rodando. O mais provável é que tenha fechado na troca de versão: o teste com teclas simuladas, feito logo depois
  da instalação, já caiu no Alt+Tab nativo, antes de alguém usar o atalho novo. O `verify.sh` disse OK porque achou
  a DLL no `explorer.exe` e não olhava o processo de ferramenta. Não dá para descartar que o Ctrl+Alt+Tab novo
  derrube o processo.
- **Solução:** reinstalado às 15:06 (overlay "Flip 3D (ready)" de volta). O `verify.sh` agora confere o processo
  de ferramenta de todo mod com `@include windhawk.exe` e diz RUIM sem ele.
- **Resultado:** depois disso o dono usou o Alt+Tab (179 quadros no `lv-quadros.log`).
- **Como testar:** Ctrl+Alt+Tab e depois Alt+Tab. Se o 3D sumir de novo: desligar `sameAppCtrlAltTab` e investigar.
- **Lição:** num mod de ferramenta, "carregou" não basta: o processo próprio tem de estar vivo.

### P-015 · Teste abria `explorer.exe` a mais · resolvido
- **Sintoma:** três processos `explorer.exe` extras durante os testes do Explorer GPU.
- **Causa:** `Start-Process explorer.exe <pasta>` pelo shell elevado cria outro processo, com todos os mods.
- **Solução:** abrir janela com Win+E (`tools/test/keys.ps1 "win+e"`) e aba com Ctrl+T. Fechados só os três do
  teste (o shell do dono, PID 5840, ficou).
- **Lição:** está nas armadilhas do CLAUDE.md. Nunca fechar processo ou janela que o teste não abriu.

### P-014 · Magic Pointer: a onda gastava 4 ms de CPU por quadro · resolvido
- **Sintoma:** medidor: onda (Ripple) com 4,24 ms de CPU por quadro (pior 9,18) e animações a 135 fps, 113 de 388
  quadros atrasados.
- **Causa:** o original calcula a onda pixel a pixel na CPU e entrega por `UpdateLayeredWindow`.
- **Solução (lv.9):** pixel shader com a mesma fórmula da onda, numa swap chain de composição (DComp), compilado
  com `D3DCompile`. A onda roda numa linha própria com `LvFrameClock`, porque o `Present` bloqueava ~3 ms na linha
  principal.
- **Resultado:** onda a 179 fps (1 atrasado em 297); animações a 177 fps, trabalho 1,81 ms, 21 atrasados em 477.
- **Lição:** o `check.sh` só compila 64 bits. Uma lambda como rotina do `CreateThread` quebrou o build x86 e o
  `install.sh` manteve a versão velha, calado. Sempre conferir "installed" na saída do install. A pílula, a
  moldura e o cartão continuam na CPU (do original): **não vale reescrever** (~177 fps; ver DECISOES).

### P-013 · Window Motion: quadros de 4,8–5,4 ms · resolvido
- **Sintoma:** o medidor mostrava quadros com ~4,8 ms de trabalho, perto do limite de 5,6 ms.
- **Causa:** sonda: miniaturas 0,05 ms, desenho 0,13 ms, **Commit do DComp 5,45 ms**. O laço acordava logo depois
  do pulso do compositor e o Commit esperava o quadro inteiro seguinte (fase errada).
- **Solução (lv.10):** uma linha de pulso no relógio do compositor (peça `lv-relogio`) acorda o laço na hora certa.
- **Resultado:** Commit ~2 ms (com sombra e imagem; ~0 sem), trabalho real 0,25 ms, 180–183 fps, 0 perdidos.
- **Lição:** tempo alto no Commit não é desenho caro, é espera. Medir as partes antes de otimizar.

### P-012 · Explorer GPU: mais de 180 fps com o mouse e travadinha em janela/aba nova · resolvido
- **Sintoma:** com o mouse mexendo, as transições passavam de 180 fps (240–289). Picos de 21–44 ms no começo das
  transições.
- **Causa:** (1) uma exceção de 50 ms "depois de entrada" deixava duas pinturas no mesmo ciclo do compositor;
  (2) os picos eram o primeiro quadro de cada janela ou aba nova: o `EnsureTarget` levava 20–38 ms, dos quais
  23–28 ms eram o `D3D11CreateDevice`.
- **Solução (lv.17):** qualquer segunda pintura no mesmo ciclo é adiada para o próximo pulso. Um **dispositivo de
  reserva** fica pronto e aquecido (criado 1,5 s depois, em prioridade baixa; um desenho D2D e um Flush para o
  driver terminar a preparação) e é usado pela próxima janela; outro é criado depois.
- **Resultado:** 177–182 fps navegando com o mouse a ~1 kHz. Em 7 aberturas de janela ou aba, só a primeira
  depois de instalar passou de 10 ms.
- **Lição:** um dispositivo de reserva frio só muda o custo para o primeiro `Present`. É preciso aquecer, e fora
  de hora (o lock do driver).

### P-011 · Explorer GPU: 205–314 fps nas transições · resolvido
- **Sintoma:** o medidor mostrava a apresentação acima de 180 fps ao navegar.
- **Causa:** contando o motivo de cada pintura, ~12 de ~58 por navegação eram pacotes do modelo da pasta chegando
  no mesmo ciclo do compositor.
- **Solução (lv.16):** pintura repetida no mesmo ciclo fica para o próximo pulso (com a exceção de entrada, que a
  lv.17 tirou; P-012).
- **Resultado:** 180–183 fps, pior 5,6 ms.

### P-010 · Magic Pointer preso em 60 Hz · resolvido
- **Sintoma:** medidor: ~62 fps.
- **Causa:** o temporizador do `windhawk.exe` fica em 15,6 ms e os componentes do original pediam 1000/60.
- **Solução (lv.7):** espera o relógio do compositor. **Resultado:** ~150 fps; 177 com a lv.9 (P-014).

### P-009 · Smooth Cursor a 1939 fps · resolvido
- **Sintoma:** medidor: ritmo abaixo de 1 ms (laço girando sem esperar).
- **Causa:** `DCompositionWaitForCompositorClock` volta na hora num processo de ferramenta do `windhawk.exe`.
- **Solução:** medir o intervalo e cair no `DwmFlush` se voltou em < 3 ms. Virou a peça `shared/lv-relogio.h`
  (`LvFrameClock`), usada por todo laço de animação (Marquee, Smooth Cursor, Smooth Scroll, Magic Pointer, Window
  Motion).
- **Resultado:** 180 fps. **Lição:** ritmo < 5 ms no `lv-quadros.log` = laço sem esperar (o `saude.py` acusa).

### P-008 · Explorer crescendo 16 MB por janela · resolvido (provisório)
- **Sintoma:** Explorer com 2,2 GB e 44 mil alças; +16 MB e +450 alças a cada janela aberta e fechada.
- **Causa:** achada desligando um mod por vez (`tools/test/janelas.py`): o oficial **Windows 11 File Explorer
  Styler 1.7.2**, mesmo sem regras (IID errado da interface de diagnóstico do WinUI 3.2.1; issue 7662 do
  windhawk-mods).
- **Solução:** com o "sim" do dono, roda a versão corrigida do autor como `local@windows-11-file-explorer-styler`
  (o oficial desligado, não apagado; backup em `backups/`).
- **Resultado:** 0,65 MB e 63 alças por janela; Explorer reiniciado: 245 MB e 5 mil alças.
- **Pendente:** voltar ao oficial quando sair uma versão acima de 1.7.2 (passos no PLANO).
- **Lição:** medir vazamento por ação (`janelas.py`), não por reinstalação; bisseção com `versoes.py
  desligar/ligar`. Os 833 MB de 20/12 à tarde são de uso, não esse vazamento: **não sugerir de novo** sem uma
  medida nova que mostre crescimento por janela.

### P-007 · Explorer GPU: cor de destaque rosada · resolvido
- **Causa:** o original 1.2.3 passou a ler a cor da `UISettings` (mais clara, rosada).
- **Solução (lv.12):** voltou a ser a cor do DWM.

### P-006 · Window Motion não animava · resolvido
- **Causa:** o gancho em contexto falhava com o erro 126. **Solução:** lv.8 (junto do "fechar programa travado com
  o X").

### P-005 · Explorer caía ao ligar o PC (Taskbar Smooth Motion) · resolvido
- **Sintoma:** 4 quedas seguidas depois de reiniciar (0xc000027b em `Windows.UI.Xaml.dll`).
- **Causa:** o aumento do ícone no hover usava as propriedades do `UIElement`; depois disso o XAML recusa o
  `GetElementVisual` (E_ACCESSDENIED) que o Windows usa para animar o aperto do botão.
- **Solução (lv.5):** ícone e indicador animados sempre pelo visual.
- **Resultado:** 6 reinícios sem queda. **Como testar:** `tools/test/clique-barra.ps1` (reinicia o Explorer e
  aperta um botão).
- **Lição:** E_ACCESSDENIED de `GetElementVisual` = algum mod mexeu no elemento XAML antes do Windows.

### P-004 · Barra de captura: vazamento ao reinstalar · resolvido
- **Causa:** o dispositivo D3D ficava vivo a cada recarga. Em 19/12 não reproduzia mais (3 reinstalações sem
  crescer).

### P-003 · Desligar no botão zerou o `main` do git · resolvido
- **Solução:** refeito com o hash de `git ls-remote origin main`.

### P-002 · Tela preta de ~17 s a cada queda do Explorer · resolvido
- **Causa:** dumps completos (`DumpType=2`) congelavam o Explorer. **Solução:** dumps pequenos (`DumpType=1`, em
  `%LOCALAPPDATA%\CrashDumps`; backup do registro em `backups/`).

### P-001 · Travamento ao ligar o PC e quedas do XAML · resolvido
- **Sintoma:** nos primeiros minutos depois de ligar: mouse a ~1 fps com 500 ms de atraso, Explorer em laço de
  quedas (0xc000027b), o PC travando por inteiro (desligado no botão 6 vezes em 14/12).
- **Causa:** eliminação com o dono reiniciando; todos os mods desligados → nada trava. **Instant Taskbar
  Thumbnail Previews (lv)** = o mouse lento; **Island** = as quedas: criava escondido o `DesktopWindowXamlSource`
  do cartão no timer da barra e quebrava a animação de clique dos ícones.
- **Solução:** Island 1.0.15-lv.16 cria o cartão só no 1º clique. Se o mouse travar de novo nos primeiros minutos:
  desligar primeiro o Marquee (ficha do Instant Thumbnail).
- **Resultado:** o dono testou com mídia tocando, clicando nos ícones: sem travar.
- **Ferramenta:** `tools/test/simbolos.py` lê as pilhas com nome (PDBs guardados pelo Windhawk, sem baixar nada).
