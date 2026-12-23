# Conexões entre os mods

Os mods conversam por contratos pequenos e públicos: uma chave do registro,
uma mensagem registrada, uma memória compartilhada com nome ou uma
propriedade de janela. Cada lado funciona sozinho; o contrato só acrescenta.
Se um lado não estiver instalado, o outro faz o que sempre fez.

`python tools/conflicts.py` avisa quando dois mods interceptam a mesma função
no mesmo processo sem um acordo já conferido (e sai com erro).

## Tema único — `Tema (lv)`

Quem grava: o mod **Tema (lv)** (`lv-theme`), num processo próprio do
Windhawk, enquanto está ligado. Desligado, a chave some e cada mod volta ao
padrão dele.

`HKCU\Software\Lovama\Tema`, valores DWORD:

| Valor | Conteúdo | Sem ele |
|---|---|---|
| `Accent` | cor de destaque `0xRRGGBB` (desde o Tema 1.1 pode vir da foto do fundo e mudar sozinha, com o `LvThemeChanged`) | a cor de destaque do Windows |
| `GlassTint` | tinta do vidro `0xRRGGBB` | `0x161616` |
| `GlassVeil` | opacidade do véu, 0–100 | 74 |
| `GlassBlur` | desfoque (sigma em DIPs), 0–120 | 40 |

Depois de cada mudança, um broadcast da mensagem registrada
`LvThemeChanged` (`RegisterWindowMessage`, wParam/lParam 0).

Quem lê:
- **Context Menu**: destaque e vidro, a cada menu aberto.
- **lv-convert** (palco, Mais opções…, Espiar): destaque e vidro, ao abrir.
- **Explorer GPU**: destaque; refaz as cores ao receber `LvThemeChanged`.
- **Flip 3D Alt+Tab** e **Desktop Marquee**: destaque.
- **Miniaturas da barra**: `GlassTint` e `GlassVeil` no fundo do cartão de
  miniaturas (acrílico), a cada vez que ele abre ou muda de botão.

## Posição exata de um item — Explorer GPU

O Explorer GPU desenha a lista por cima da nativa, então a posição nativa
de um ícone não é a da tela. Quem quer pousar algo num ícone pergunta ao
overlay (`local@explorer-gpu-lv-overlay`, filho da janela do Explorer):

1. Cria a memória `Local\lv-explorer-gpu-item-rect-<cookie>` com
   `{DWORD size; RECT icon; RECT cell; wchar_t path[1024];}` e preenche
   `size` e `path` (caminho completo).
2. `SendMessageTimeout(overlay, RegisterWindowMessage("lv-explorer-gpu-item-rect"), 0, cookie)`.
3. Resultado diferente de 0: `icon` e `cell` em pixels de tela. 0: o
   overlay ainda não tem o item (tente de novo logo depois).

Usam: **lv-convert** (os arquivos voam do ícone e pousam no ícone novo) e o
**Context Menu** ("Novo" pousa no ícone exato do item criado).

## Progresso do conversor — Barra de downloads

`Local\lv-convert-progress`: `{DWORD size; DWORD version; Slot slots[8];}`,
com `Slot = {LONG pid; LONG seq; double progress; wchar_t title[128]; wchar_t detail[192];}`.

- O **lv-convert** pega uma linha livre (`pid` 0, ou de um processo que já
  saiu) com `InterlockedCompareExchange`, escreve a cada ~50 ms e devolve
  (`pid` = 0) ao terminar. `seq` fica ímpar durante a escrita (seqlock).
  A ferramenta **Achar duplicados** usa a mesma tabela enquanto compara
  ("Procurando duplicados", a pasta, a barra).
- **Quem pega ou devolve uma linha avisa** pelo evento `Local\lv-convert-progress-changed` (automático, `SetEvent`; o
  lv-convert e a Barra de downloads fazem isso). Sem tarefa, a barra dorme nele e confere a cada 3 s; quem esquecer de
  avisar aparece com até 3 s de atraso.
- A **Barra de downloads** (`taskbar-progress-lv` 1.3, no Explorer) lê a
  tabela 5 vezes por segundo enquanto há tarefa e mostra a linha que mudou por último numa pílula
  de vidro acima da barra de tarefas (e "+N" com mais linhas). Uma linha sem
  campos (o lv-convert) mostra o `title` e o texto do `detail`.
- A **Media Island** não lê mais a tabela desde a lv.19 (19/12, pedido do dono:
  a ilha é só música).

## Uma animação só — `LvMotionSkip`

Uma janela com a propriedade `LvMotionSkip` (`SetProp`, valor 1) já está
sendo animada por outro mod: o **Window Motion** (1.0-lv.7) não anima a
abertura, o fechamento, a maximização nem a restauração dela.

- O **Flip 3D** põe a propriedade numa janela minimizada que ele traz de
  volta e a tira quando a sessão acaba: a janela aparece onde o cartão
  pousou, sem o "inchar" por cima.
- O **lv-convert** põe a propriedade nos cartões das ferramentas (classe
  `LvConvertTool`), que são janelas comuns (barra de tarefas, Alt+Tab) e
  animam a si mesmos. Ao fechar, esconde a janela com a propriedade ainda
  posta e só então a tira.

## Vidro próprio — Translucent Windows

O Translucent Windows deixa em paz as janelas que já desenham o próprio
vidro: as que têm a propriedade `LvOwnGlass` e as classes que começam com
`ContextMenuLv`, `LvConvert`, `ExplorerGpuLv`, `local@explorer-gpu-lv`,
`WindhawkIslandMedia`, `MagicPointer`, `ModernRunLv`,
`WindhawkModernRunFluentMenu`, `WindowMotionLv`, `WindhawkFlip3D` e `LvPeek`.
A propriedade tem de entrar no `WM_NCCREATE`: ele age assim que o `CreateWindowEx` volta (P-053).

## Espiar com Espaço — lv-stage.dll

O mod **Espiar com Espaço** (`space-peek-lv`) não desenha nada: ao apertar
Espaço numa pasta, ele carrega uma cópia nova do `lv-stage.dll` (como o
palco do conversor) e chama
`LvStageRun(L"--peek --index <n> --view <lista> \"@<arquivo da lista>\"")`
numa linha de execução própria dentro do Explorer. Sem o DLL, abre
`lv-convert.exe` com a mesma linha. A janela é da classe `LvPeek`.

- A lista (`%TEMP%\lv-peek-*.txt`, UTF-16) tem a pasta na ordem da tela
  (`IFolderView2::Items` com `SVGIO_FLAG_VIEWORDER`), só itens com caminho,
  até 1500 para cada lado do selecionado; `--index` diz qual abre. O
  conversor apaga a lista ao ler.
- `--view` é a `DirectUIHWND` da pasta (em decimal). Quando ←/→ trocam de
  arquivo, o cartão manda `PostMessage(lista, RegisterWindowMessage(L"LvPeekSelect"), posição, 0)`.
  O mod pega essa mensagem no gancho do `TranslateMessage` e chama
  `IShellView::SelectItem` com o PIDL guardado daquela posição
  (selecionar, desmarcar os outros, mostrar, focar). Os PIDLs ficam com o
  mod até a próxima espiada.

## Barra de downloads — a mesma tabela do conversor

O mod **Barra de downloads** (`taskbar-progress-lv`, antes "Progresso na ilha") escreve na tabela
`Local\lv-convert-progress` (acima) do jeito do lv-convert: uma linha com o
`pid` do processo (Explorer ou o navegador), seqlock em `seq`, `progress`
0..1, `title` ("Copiando arquivos" ou "Baixando · Chrome") e `detail`
("45% · faltam 2 min", "Pausado · 45%", "Falhou · 45%", "Calculando…", "Pronto").
Desde a 1.1 (19/12) o `title` é o nome do arquivo quando o download é achado
na pasta Downloads, e o `detail` ganha, depois do texto, campos separados por
U+001F: `s=` estado (0 andando, 1 começando, 2 pausado, 3 falhou, 4 pronto),
`v=` velocidade ("12,4 MB/s"), `l=` tempo que falta ("faltam 2 min"), `a=` app
("Opera", "Explorer"). A barra flutuante (1.2) usa os campos; uma linha
sem campos (o lv-convert) mostra o texto como antes. "Pronto" fica 4 s e
"Falhou" 6 s antes de a linha ser devolvida. Pega a
linha quando o botão da barra ganha progresso
(`ITaskbarList3::SetProgressValue/State`) e devolve (`pid` = 0) quando volta
a `TBPF_NOPROGRESS` ou a janela some (conferido a cada 1 s). Como o Explorer
nunca sai, devolver a linha é obrigação deste mod; a ilha não precisou mudar.

## Em uso — lv-stage.dll e o modo disco do `locks`

O mod **Em uso** (`in-use-lv`) também não desenha nada. Ele carrega uma cópia
do `lv-stage.dll` (`%TEMP%\lv-stage\lv-inuse-*.dll`) e chama
`LvStageRun("[--beside <janela>] locks \"@lista\"")`, como o Espiar.

- **Ejetar**: gancho em `CM_Request_Device_Eject(_Ex)W` e
  `CM_Query_And_Remove_SubTree(_Ex)W` (cfgmgr32). Só quando o aparelho tem
  uma letra de disco embaixo (o nó do disco ou um ancestral dele): o pedido
  segue com um lugar para o motivo (o Windows não mostra o próprio aviso) e,
  se vier `CR_REMOVE_VETOED`, a lista é a raiz do disco (`E:\`).
- **Arquivo em Uso**: um WinEvent (SHOW…NAMECHANGE, só deste processo) vê a
  `OperationStatusWindow` mudar o título para "Arquivo em Uso"/"Pasta em
  Uso"/"File In Use"; os itens são os selecionados na pasta mais acima na
  tela (`IShellWindows`, ou a área de trabalho). `--beside <hwnd>` põe o
  cartão ao lado do diálogo (borda visível a 16 px, topos alinhados), e o
  cartão fecha quando o diálogo fecha ou troca de título.

O `locks` com uma raiz de disco (`E:\`, também pelo menu "Quem está usando o
disco?" do Context Menu 1.0-lv.17) entra no modo disco:

- Quem recusou a ejeção vem do evento 225 do Kernel-PnP (até 2 min atrás).
- Os programas que rodam do disco vêm do Toolhelp.
- As alças abertas vêm de um processo ajudante, `lv-convert.exe --handles E`
  (abaixo do normal, sem janela), que lê a tabela de alças do sistema e
  escreve no stdout (pipe herdado só por ele) um bloco
  `pid\tquantos\tum caminho` por volta. Pergunta sobre pipes síncronos trava
  até no modo do arquivo, por isso nunca dentro do Explorer: no ajudante, cada
  pergunta tem 50 ms numa linha auxiliar, que morre com ele. O cartão encerra
  o ajudante ao fechar; se o Explorer cair, a escrita no pipe falha e ele sai.
- O Explorer ganha "Fechar janelas" (as pastas abertas no disco, por
  `IShellWindows`).

## Ferramentas — Context Menu e lv-convert

O submenu **Ferramentas** do Context Menu (1.0-lv.15) usa o mesmo caminho do
"Converter para": o item tem um id `kConvertBase + i`, o destino (`locks`,
`rename`, `strip`, `trim`, `organize`, `dupes`) vai em `ss.convertTargets` e
os caminhos em `ss.toolPaths` (os itens, ou a pasta no menu do fundo).
`StartConvert` roda `LvStageRun("--at x,y --from janela <destino> @lista")`
dentro do Explorer.

- `locks`, `rename`, `organize`, `dupes`: só o cartão, dentro do Explorer;
  nada vai para o processo do conversor (o lv-convert aquecido pelo menu é
  liberado na hora). Mover e renomear usam `IFileOperation` com
  `FOF_ALLOWUNDO` (Ctrl+Z na pasta desfaz); duplicados vão para a Lixeira.
- `trim`: primeiro o cartão (trecho em `g_opt.trimStart/trimEnd`, 100 ns,
  passado ao worker no fim de `--opts`), depois o palco e o worker, como uma
  conversão.
- `strip`: direto para o palco e o worker, como uma conversão.

## Área de transferência — o mod guarda, o cartão `clip` mostra

O mod **Área de transferência** (`clipboard-lv`, explorer.exe) não desenha
nada. Ele guarda o histórico numa pasta que o cartão `clip` do lv-stage lê e
muda. Quem mexer num dos dois mantém este formato:

- Pasta `%LOCALAPPDATA%\lv-clipboard\`. `index.txt` em UTF-8: a primeira
  linha é `lv-clipboard\t2\t<quando o Windows ligou, ms desde 1970>`; depois
  um item por linha, o mais novo primeiro: `id \t tipo (t, i, f) \t fixado
  (0/1) \t ms desde 1970 \t hash \t extra \t prévia`. `extra` é `LxA` numa
  imagem e a contagem nos arquivos; a prévia não tem tabulação nem quebra.
  O conteúdo fica em `<id>.txt` (UTF-8), `<id>.png` ou `<id>.lst` (caminhos,
  um por linha).
- Quem lê ou grava o índice segura o mutex `Local\lv-clipboard`; a gravação
  vai para `.tmp` e troca (`MoveFileEx`).
- Só um `explorer.exe` escuta (`Local\lv-clipboard-listener`): o mod
  carrega em todo Explorer (pastas em processo separado, um aberto como
  administrador), e dois apagariam e brigariam pelo Win+V.
- Win+V: o mod engole o V e roda
  `LvStageRun("--near x,y,topo --from <janela> clip \"<pasta>\"")` numa
  cópia `lv-clip-*.dll`. `--near` (lv-convert) põe o cartão abaixo do ponto
  (acima, com `topo`, se não couber). O cartão é `popup` no `ToolUi` (sem
  botão na barra, por cima) e pega o primeiro plano com `GrabForeground`.
  Win+V com o cartão aberto manda `WM_CLOSE` a ele (classe `LvConvertTool`,
  título "Área de transferência").
- Colar: o cartão põe o item na área de transferência com o formato
  `LvClipboardOwn` (o id); o mod vê o formato e só sobe o item. Depois o
  cartão fecha e manda Ctrl+V à janela do `--from`.
- Apagar no cartão renomeia o conteúdo para `<id>.del.<ext>` (Ctrl+Z volta);
  o cartão apaga os `.del` ao fechar, e o mod os que sobrarem ao começar.

## Volume pela ilha

Girar a roda do mouse sobre a Media Island envia `VK_VOLUME_UP`/`DOWN`: o
mesmo passo e o mesmo indicador das teclas de volume do teclado.

## Medidor na barra — relógio oficial + Styler + Clique no medidor

O **Taskbar Clock Customization** (oficial) escreve os números na linha de cima do relógio
(`TimeInnerTextBlock`) e a hora e a data na de baixo (`DateInnerTextBlock`). O **Taskbar
Styler (lv)** põe as duas em colunas (`controlStyles` 0–2). O **Clique no medidor (lv)** acha
o `TimeInnerTextBlock` dentro do botão do relógio e só age com o `StackPanel` na horizontal:
mudar o nome dos blocos, a ordem ou tirar o estilo do Styler desliga o clique (o relógio volta
a abrir o calendário). Detalhes: `docs/ai/clock-meter-click-lv.md`.

## Fundo animado — o mod grava, o `lv-fundo.exe` desenha

O mod **Fundo animado (lv)** (`lv-fundo`, em `windhawk.exe`) grava as configurações em
`HKCU\Software\Lovama\Fundo` (`Image`, texto: o caminho da foto, vazio = papel de parede do Windows; DWORDs em %: `Twinkle`,
`Breath`, `Drift`, `Waves`, `Speed` (até 1000); `BreathSeconds` em s (2–600); `Marcador` = 1 só durante o `tools/test/fundo.py`) e manda a mensagem registrada `LvFundoChanged` para a janela de
mensagens `LvFundoMsg` do `lv-fundo.exe` (que relê e muda em 600 ms). `WM_CLOSE` nessa janela fecha o
programa (é o que `lv-fundo.exe --sair` faz). Sem o mod, o exe roda com os valores do registro ou os
padrões. O vidro dos cartões (`shared/lv-vidro.h`) captura a tela ao vivo, então mostra o fundo animado
atrás sem nada a mais.

## Prateleira — arrasto do Explorador

Todo `explorer.exe` com o **Área de transferência (lv)** prende `ole32!DoDragDrop`: ao começar um arrasto,
`PostMessage(FindWindow("LvShelf"), WM_APP+0x610, 1, 0)`; ao acabar, `wParam` 0. Só um Explorer tem a janela
(mutex `Local\lv-shelf`). A janela tem `LvOwnGlass` e `LvMotionSkip`.

## Alt+F4 → cartão Desligar (20/12)
O Context Menu (lv) lv.21 intercepta o `ExitWindowsDialog` (shell32 #60) no Explorer e abre o destino `power` do
lv-stage (`converter/tools/power.inc`), procurando um aberto pela classe `LvConvertTool` + título "Desligar".
Desde a lv.22 o cartão abre também com atualização esperando: quem decide e lê a `RebootRequired` é o cartão
(`PowerUpdatePending`), não o mod.
Mudar o título do cartão quebra essa busca.

## Mexer na barra de tarefas — só pelo laço de mensagens dela (21/12)
Mudar a árvore XAML da barra (pôr ou tirar elementos) ou fazer trabalho pesado dentro de um `SendMessage` vindo de outra
linha derruba ou trava o Explorer: com a barra escondida, o próprio layout atende mensagens no meio (P-020). Peça
`shared/lv-na-linha.h`: `LvOnWindowThread(janela, função, dado)`. Usam: Media Island, Taskbar Smooth Motion. Com a barra
escondida, cada mudança de largura da bandeja custa caro: quem anima a largura vai direto ao fim (`LvTaskbarOffScreen`, na
ilha).

## Quem é o único — vários `explorer.exe` (21/12)
Todo mod de Explorer carrega em todo `explorer.exe` (pastas em processo separado). O que deve existir uma vez só espera a
vez na peça `lv-um-so` (`LvOnlyOne::Wait(nome, sair)`): se o Explorer dono fecha, outro assume.
| Trava | Quem |
|---|---|
| `Local\lv-clipboard-listener`, `Local\lv-shelf` | Área de transferência (travas próprias, mais antigas) |
| `Local\lv-glass-osd-battery`, `Local\lv-glass-osd-system` | avisos de bateria e de disco/GPU |
| `Local\lv-taskbar-progress-bar` | Barra de downloads |
| `Local\lv-win-hold-shortcuts` | cartão de atalhos |
| `windhawk-tool-mod_<id>` | o processo de um mod de ferramenta; o novo **espera** o velho sair (P-016) |

## Foto e gravação da tela com o monitor em HDR (22/12)
- A captura do Windows em `B8G8R8A8` corta tudo que passa do branco comum. Quem salva ou mostra uma foto da tela usa a peça `lv-hdr`
  (`LvHdrMonitor`, `LvHdrShot`, `LvHdrMap`; pede `-ld3dcompiler`). O vidro não precisa: ele é borrado e escurecido.
- Vídeo: dizer sempre de que cores se trata (BT.709, 16–235) e converter para NV12 com a matriz explícita (`VideoColors` na Barra de
  captura). O conversor do Media Foundation usa BT.601 sem avisar (P-045).

## Jogo em tela cheia (21/12)
- **Há um jogo na frente?** Peça `lv-tela-cheia` (`LvFullScreen()`): D3D exclusivo, apresentação, ou uma janela sem título
  cobrindo o monitor. Não usar `SHQueryUserNotificationState` direto: depois de voltar da área de trabalho, o Windows contava
  a janela maximizada como ocupada (P-031). Usam: avisos, Barra de downloads, prateleira, cantinho do relógio.
- **Esta janela é de um jogo?** Peça `lv-jogo` (`LvIsGameWindow(hwnd)`), que vale também com ele minimizado ou voltando.
  Quem anima, esconde ou traz janelas de volta pergunta antes (P-028):
  - **nunca esconder (cloak) a janela de um jogo:** ele perde a tela exclusiva e se minimiza;
  - **trazer de volta como a barra faz:** `SwitchToThisWindow(hwnd, TRUE)` ou `SC_RESTORE`, sem nada por cima; nunca
    `ShowWindowAsync(SW_RESTORE)`. Usam: Window Motion, Flip 3D.
- **O oficial Windows Animations** esconde a janela de todo programa: o `WorldOfTanks.exe` está na lista de exclusão dele
  (Avançado). Outro jogo de tela cheia exclusiva que caia ao voltar: pôr na mesma lista.

## Barra de tarefas por cima depois da área de trabalho (21/12)
Com a área de trabalho na frente, o Explorer tira a barra do topo e a devolve ao avaliar a próxima janela **ativada**. Uma
janela escondida (cloak) nesse instante não conta, ele não olha de novo, e a barra que se esconde não atende mais o mouse
(P-031). **Quem esconde uma janela que está voltando repete o aviso quando ela aparece:** `SHELLHOOK` com
`HSHELL_WINDOWACTIVATED` para a `MSTaskSwWClass` (o `BringTaskbarBack` do Window Motion). Conferir: `barra_topo.py`.

## Janela nossa do tamanho do monitor (21/12)
Para o Windows, qualquer janela que cubra o monitor (mesmo transparente e sem nunca ser a ativa) é um programa em tela
cheia: a barra sai do topo e os avisos calam, os nossos também (P-032). Logo depois de criá-la:
`SetPropW(hwnd, L"NonRudeHWND", (HANDLE)TRUE)`. Têm a marca: palco do lv-convert e o preto do Noite. Ficam sem, de propósito (calar avisos ali
ajuda): Flip 3D e Barra de captura. Conferir: `python tools/test/tela_cheia.py`.

## Quem estava na frente (21/12)
O `EVENT_SYSTEM_FOREGROUND` às vezes falta quando um jogo toma a tela. O certo é o *shell hook* (`RegisterShellHookWindow`
numa janela de topo escondida + a mensagem registrada `SHELLHOOK`): 4 = ativada, 0x8004 = ativada em tela cheia, 0x8006 =
botão piscando. Usam: Flip 3D (a ordem do Alt+Tab), Som da partida (a piscada).
**O 0x8006 não é garantido:** só vem se o botão estava apagado; já aceso, ou com `FLASHW_ALL`, chega um 6 ("redesenhou"), o mesmo de um título novo
(P-042). Ver ao vivo: `python tools/test/piscadas.py`.

## Quem mostra a cópia — Cartão de cópia e Barra de downloads (22/12)
A janela `CopyCardLv` tem a propriedade `LvCopyCard` (o cartão cuida das cópias do Explorer: a pílula não as mostra) e, com o
cartão à vista, `LvCopyCardTop` (o topo dele em pixels: a pílula fica acima). Teste: `tools/test/pilula.py`.

## Segurar a barra — `LvKeepBar` (22/12)
Quem anima até a barra põe a propriedade `LvKeepBar` em `Shell_TrayWnd` e a tira ao acabar (e ao descarregar); o Autohide não
esconde enquanto ela estiver lá. Usa: Media Island (painel aberto ou fechando).

## Som ao terminar — Barra de downloads avisa, Som da partida toca (22/12)
`PostMessage` de `WM_APP+0x701` para a janela da classe `LvBattleSound`: `wParam` 0 conversão, 1 cópia, 2 download; `lParam`
quantos segundos durou. Quem decide se toca (tempo mínimo, jogo na frente) é o Som da partida.

## A noite — `LvNightHost` (22/12)
`PostMessage` de `WM_APP+0x701` para a janela da classe `LvNightHost`: `wParam` 0 abre ou fecha o painel, 1 apaga a tela, 2 acende. No
escuro a tela continua "ligada" para o Windows: capturas, animações e testes funcionam, e `SendInput` não acende. As janelas pretas
(`LvNightDark`) têm `NonRudeHWND`, `LvOwnGlass` e `LvMotionSkip`.

## Mods oficiais ligados ao lado dos nossos (21/12)
`tools/conflicts.py` olha todos. O único que brigava, o Windows Animations, foi desligado em 22/12 (P-026: animava o mesmo que o Window
Motion). Convivem: Taskbar Auto-Hide When Maximized (decide quando esconder; o Autohide anima), Taskbar Clock
Customization (escreve o medidor que o Clique no medidor lê).
## A miniatura e o cartão do volume de um app (22/12)
Na horizontal o cartão fica em cima do botão do app (Avisos 1.5.1).
As Miniaturas (lv) põem na barra (`Shell_TrayWnd`) a propriedade `LvThumbTop` = y do topo da última miniatura + 0x10000. Os Avisos de vidro
e o Som da partida (24 px a mais, para não cobrir o volume) a leem para pôr o cartão acima dela; sem a propriedade, usam 176 px a 100%. É a última posição conhecida, não "há uma aberta".
- **De quem é este som?** A peça `lv-som-app` (`ProcessOfApp`, `ShortcutTarget`) liga um processo com som ao botão da barra ("Appid: ..."). Usada pelos
  Avisos de vidro (Ctrl + roda, Ctrl + clique do meio), pela Taskbar Smooth Motion (o sinal de som) e pela Media Island (achar a janela do app que toca): corrigir em `shared/`.
- Calar pelos Avisos de vidro muda o mudo da sessão no Windows; o sinal da barra percebe pelo aviso do próprio Windows, sem os mods se falarem.
- Quem solta uma placa com DirectComposition dá um `Commit` depois de soltar os visuais e antes de soltar o dispositivo (P-043, P-047).
- E solta o que é da GPU antes de a DLL descarregar: nunca num destrutor de global (P-048).
- Quem captura **janelas** (Flip 3D, Window Motion) fecha a captura com a peça `lv-captura`, nunca na linha que desenha: o serviço do Windows pode não responder nunca mais (P-071).
  Mod de ferramenta: se `LvCaptureStuck()`, trocar o próprio processo (`LvToolReborn`) quando nada estiver na tela; o novo espera o velho pela peça `lv-processo`.
- O Cartão de cópia desfaz mandando o comando 0x701B à vista da aba da frente, não com Ctrl+Z: o teclado iria para a janela que estiver na frente (P-070).
