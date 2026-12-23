# Window Motion (lv) (`window-motion-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/window-motion/window-motion-lv.wh.cpp` (3840 linhas) · versão 1.0-lv.19 · roda em `*`
- **O que faz:** Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar
- **Configurações** (14): `open`, `dialog`, `minimize`, `swellMs`, `maximize`, `maximizeMs`, `close`, `closeMs`, `showDesktopCascade`, `cascadeStepMs`, `shadow`, `excludedApps`, `killHung`, `debugLog`
- **Ganchos e escutas** (5):
  - 741: `g_eventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_OBJECT_HIDE, nullptr, OnEvent, 0, 0,`
  - 1615: `HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TrackHookProc, nullptr,`
  - 1694: `if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &g_createWindowExWOrigina`
  - 1695: `!WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &g_createWindowExAOriginal)) `
  - 3707: `Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);`
- **Mapa** (126 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/window-motion/window-motion-lv.wh.cpp`): 109 LvToolAlone · 127 LvIsGameWindow · 310 LvHandlerFailed · 343 LvThreadStart · 359 LvThread · 394 LvCaptureClose · 406 LvCaptureStuck · 410 LvToolReborn · 1595 TrackHookProc · 1674 CreateWindowExW_Hook · 1682 CreateWindowExA_Hook · 1989 LvTickProc · 2001 LvTickStart · 2010 LvTickStop · 2018 LvWaitForTick · 3653 EntryPoint_Hook · 3667 Wh_ModInit · 3792 Wh_ModAfterInit · 3807 Wh_ModSettingsChanged · 3818 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 159 (Window Motion (lv) lv.8: fechar programa) · `docs/TESTES-antigos.md`: 225 (Conexões (2026-12-12): Tema, Espiar com ), 248 (Ferramentas (2026-12-13): context-menu-l)

<!-- /auto -->

## Notas

- **Por que existe:** substitui o windows-animations do ReDrag (o dono usava Swell a 256 ms). Um processo de ferramenta desenha na GPU com miniaturas do DWM; os apps só escondem a janela (cloak).
- **Decisões do dono:**
  - abrir, diálogos, minimizar, restaurar e Win+D com a sensação **Swell** (118%→100% com fade, ~220 ms);
  - fechar: a janela é "comida" por um círculo radial do ponto do clique (captura WGC logo antes de sumir);
  - maximizar e restaurar: a imagem velha fica embaixo e o conteúdo novo entra com fade (300 ms);
  - Snap, arrastar, redimensionar, F11 e troca de janela ficam com o Windows (ele achou o morph do lv.2 feio e brusco). Não reintroduzir sem perguntar.
- **`LvMotionSkip`:** a janela com essa propriedade não é animada de novo (os cartões do lv-convert já se animam).
- **Religado em 14/12 (ideia 6).** O dono lembra que "as janelas piscavam"; ele preferiu religar
  e ajustar depois do teste dele. Medido com `CabinetWClass` + `WindowMotionLv.Overlay` (estado
  visível/cloak a cada 5 ms), abrindo e fechando uma pasta:
  - abrir: janela criada já escondida (cloak) → **~150 ms sem nada na tela** → a imagem aparece e
    anima ~210 ms → a janela real aparece → a imagem some 2 quadros depois (por projeto, para não
    ficar um buraco). Os 150 ms vazios são o suspeito nº 1 do "pisca/atrasa";
  - fechar: a imagem fica ~340 ms e some.
  - Nas fotos da ferramenta de teste a tela fica cinza durante a animação (a sobreposição é de um
    processo fora da lista dela), não é defeito.
- **lv.8 (19/12): fechar programa travado (ideia 45).** Clicar no X de uma janela "Não está respondendo"
  fecha o programa na hora (`killHung`, ligado). O dono aprovou "dois cliques"; virou **um clique**
  porque o primeiro já é o pedido de fechar e o Windows só esperaria.
  - Roda só no Explorer (`hung::Start` no agente quando `InExplorer()`), numa linha de execução com
    `SetWinEventHook` fora de contexto: o fantasma (`Ghost`, do `dwm.exe`) aparece → guarda
    `HungWindowFromGhostWindow`; o fantasma é escondido sem minimizar → 300 ms depois, se uma janela do
    processo ainda está travada (`IsHungAppWindow`, não manda nada à janela) → `TerminateProcess`.
    Nunca encerra explorer, dwm, csrss, winlogon, windhawk, lsass, services, sihost.
  - **Gancho do mouse não serve:** com um programa travado, um `WH_MOUSE_LL` no Explorer não recebe
    nada (medido). Por isso só eventos de janela.
  - **Não dá para testar o clique automaticamente:** o fantasma é do `dwm.exe` (nível de sistema) e o
    Windows descarta clique simulado, `ShowWindow` e mensagens vindos de fora; só o mouse de verdade.
    Conferido: no fantasma o mod vê o programa travado e consegue abri-lo para encerrar
    (`debugLog` mostra `frozen 1, can end 1`). O clique real fica com o dono (TESTES).
  - Armadilhas do teste: o "escondido" que aparece no log ao fim do teste é o fantasma sumindo porque o
    teste matou o programa; abrir a janela de teste por `explorer.exe` cria um segundo Explorer (com
    todos os mods: tudo aparece duas vezes no log); um leitor de log (`dbwin.py`) preso segura as
    versões velhas do mod carregadas no Explorer (conferir com `(Get-Process explorer).Modules`).
- **Consertado em 19/12 (lv.8): as animações estavam paradas em tudo.**
  - O agente se prendia às janelas novas por `SetWinEventHook(EVENT_OBJECT_CREATE, WINEVENT_INCONTEXT)`, que
    agora falha com **126 em todo processo** (por processo, por linha de execução e global; a lv.7 também):
    o `Init` devolvia FALSE e o mod não ficava em nenhum app. Troca: gancho em `CreateWindowExW`/`A`
    (`WindhawkUtils::SetFunctionHook`), depois da chamada, na mesma linha de execução; a subclasse fica antes
    de a janela aparecer. Uma janela criada já com `WS_VISIBLE` pula a animação de abrir.
  - O processo central (`windhawk.exe -tool-mod window-motion-lv`) não subiu no boot de 19/12 (os outros
    mods de ferramenta subiram às 18:12; nenhuma queda registrada). O lançador agora vigia o processo
    (`LauncherWatchProc`): saída diferente de 0 → abre de novo em 2 s, até 5 vezes seguidas (1 min rodando
    zera a conta). Saída 0 = mod desligado/recarregado. Log: "The animation process ended (0x…)".
  - Testado: Bloco de Notas abrindo → `WindowMotionLv.Overlay` visível ~240 ms; central encerrado à força →
    voltou em ~2 s e a animação seguiu. Ferramenta: `wmopen.ps1` (scratchpad; mede a sobreposição).
- **lv.9 (20/12): medidor de quadros** (`shared/lv-quadros.h`): cada animação grava uma linha "animação" no
  `lv-quadros.log`. Medido: 40 e 60 quadros, ritmo 5,52 ms (181 fps), 0 perdidos, trabalho até 4,4 ms.
- **lv.10 (20/12): o relógio do compositor (folga por quadro).** O medidor mostrava "trabalho" de até 4,8–5,5 ms
  (o quadro tem 5,6). Medido por partes (sonda temporária, tirada): miniaturas 0,05 ms, `BeginDraw` 0,03, desenho
  0,1, e o **`Commit` do DComp 5,45 ms**: espera, não conta. O relógio próprio (`NextSlot`: vblank + 20 % do
  quadro, pelo `DwmGetCompositionTimingInfo`) acordava logo depois de o compositor pegar o quadro, e cada `Commit`
  esperava o próximo, com a linha surda às mensagens dos apps. Agora uma linha `LvTick` (peça `lv-relogio`,
  `TIME_CRITICAL`) espera o relógio do compositor enquanto há animação e sinaliza `g_lvTick` uma vez por quadro; a
  linha da animação espera esse evento com `MsgWaitForMultipleObjectsEx` (continua atendendo os apps) e usa
  `Now()` como tempo do quadro. Sem a linha (falhou ao criar), volta ao `NextSlot`/`WaitForSlot` antigo.
  Medido: `Commit` 2,1 ms com sombra/imagem (o DWM só pega a transação ~2 ms depois do tique; continua sendo
  espera) e ~0 sem; conta real ~0,25 ms; 180–183 fps, 0 perdidos. O "trabalho" do `lv-quadros.log` deste mod
  inclui essa espera do `Commit`.
- **lv.11 (20/12): Win+D "como uma cortina" (ideia 52; o dono: "já tenho mais ou menos isso, mas deixe mais bonito").**
  Antes, cada janela só desinchava no lugar com 15 ms de diferença. Agora (`showDesktopCascade`, mesmo nome de
  chave): cada janela desliza para fora, do centro do monitor pela linha do seu centro até a borda mais próxima
  (22% do lado menor da área de trabalho; a do meio desce, para a barra), encolhe para 90% e some (`Parted`,
  `StartPart`: 300 ms, `kInOut`, fade até 85% do tempo); a volta faz o caminho contrário (fade até 70%).
  **Como reconhece o Win+D:** as janelas chegam até ~100 ms uma da outra e a tecla Windows só está apertada nas
  primeiras (medido com `debugLog`): visto o Win (ou duas em menos de 60 ms), tudo o que minimizar/restaurar nos
  400 ms seguintes entra (`g_partMinimizeUntil`/`g_partRestoreUntil`); a primeira de um lote sem o Win, já em
  swell, é trocada para a cortina quando chega a segunda. Efeito colateral: Win+↓ (minimizar com a tecla Windows)
  também sai pela borda. Medido (Paint + uma janela): esconder 57 quadros, voltar 57 quadros, 182 fps, 0 lentos.
  O `animacao.py` não serve aqui: o fundo animado (lv-fundo) entra na região e estraga a curva.
- **lv.12 (21/12):**
  - O processo de ferramenta espera o velho sair ao reinstalar (P-016; era a mesma corrida do Flip 3D).
  - A descrição do Win+D nas configurações tinha ": " sem aspas: o Windhawk recusava a página de configurações inteira. O
    fiscal agora acusa (regra `config`).
- **Dois mods animam minimizar e restaurar (21/12):** o oficial **Windows Animations** faz o mesmo que este. Com os dois
  ligados, a janela "fantasma" do oficial fica ~100 ms por cima da janela já aberta; com ele desligado, só a nossa (230 e
  244 ms). O oficial foi desligado em 22/12, com o ok do dono.
- **lv.13 (21/12): jogo em tela cheia fica de fora (P-028).** A janela dele nunca é escondida (cloak) nem animada, ao abrir,
  minimizar ou voltar (peça `lv-jogo`, `LvIsGameWindow`); com um jogo na frente, o processo central também não anima as outras
  janelas por cima (`GameOnScreen`: deixa com o Windows). Escondido enquanto toma a tela exclusiva, o jogo a perde e se
  minimiza de novo.
- **lv.14 (21/12): a barra presa debaixo das janelas depois da área de trabalho (P-031).** Escondida para animar, a janela não
  conta quando o Explorer avalia a que voltou, e a barra que se esconde fica sem o "por cima". No fim da animação
  (`g_msgAck`), `BringTaskbarBack` repete ao Explorer o aviso de janela ativada, só se a barra estiver mesmo embaixo.
  O `NextSlot` ganhou o mesmo conserto do relógio do Autohide vsync.5 (é a reserva, usada só sem a linha `LvTick`).
- **Medido (21/12, lv.14):** 297 animações, 178 a 184 fps, 0,02% de quadros atrasados.
- **lv.15 (23/12): programas de console caíam ao abrir num pseudoterminal (P-054).** A `PseudoConsoleWindow` é do `conhost`, mas o Windows
  a dá como do programa: a subclasse posta de dentro dele lia memória de outro processo. Entrou na lista de classes puladas. Antes: 0 de 33
  sobreviviam; depois: 36 de 36 (`tools/test/console.py`).
- **lv.16 (23/12): escrevia em memória de outro quando a janela morria no meio de um aviso (P-057).** Depois do `DefSubclassProc` o mod seguia mexendo no
  `WinState`, que o `WM_NCDESTROY` já tinha apagado (um diálogo que se fecha ao ser mostrado, um programa que destrói a janela ao mudar de tamanho).
  Agora quem está no meio de uma chamada marca (`inside`), o `Forget` só avisa (`gone`) e quem está mais por fora apaga. Teste: `janela-some.exe`
  (não toma a tela): 40 de 60 escreviam em memória alheia, agora 0 de 60.
- **lv.17 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
- **lv.18 (23/12):** ao soltar a placa (animações desligadas nas configurações, ou erro), faltava o `Commit` do P-047: ela ficava viva no processo.
- **lv.19 (23/12): a foto da janela que fecha não pode mais prender as animações (P-071).** O `Close()` da captura roda numa linha só para isso (peça `lv-captura`);
  se o serviço de captura do Windows travar, o processo é trocado por um novo assim que nada estiver na tela. Teste: `captura_presa.py`; 181 fps, igual.
