# Problemas: o que deu errado, por quê, como resolvemos

Um registro por problema, com o mesmo formato sempre: **sintoma** (o que o dono viu ou a medida mostrou),
**causa**, **solução**, **resultado medido**, **como testar** e **lição**. O detalhe técnico fica na ficha do mod
(`docs/ai/<id>.md`); o dia a dia, no `HISTORICO.md`. Antes de investigar algo, procurar aqui:
`python tools/jafeito.py <palavras>`.

Problema novo: o próximo número, no topo da tabela e no topo da lista. Status: **aberto**, **monitorando**
(corrigido, mas ainda sem prova do uso real) ou **resolvido**.

| ID | Data | Mod | Problema | Status |
|---|---|---|---|---|
| P-072 | 23/12 | Explorer GPU | Ao voltar para uma pasta (Alt+Tab), Ctrl+A e Ctrl+Z não faziam nada até clicar na lista | resolvido |
| P-071 | 23/12 | Flip 3D, Window Motion | O Alt+Tab morreu até reiniciar o processo: o serviço de captura do Windows travou e segurou o mod | resolvido |
| P-070 | 23/12 | Cartão de cópia | O botão Desfazer não fazia nada se outra janela estivesse na frente | resolvido |
| P-069 | 23/12 | lv-convert | "Extrair aqui" gravava por cima de um arquivo fora da pasta, se o .zip trouxesse um caminho completo (defeito de 2 h de vida) | resolvido |
| P-068 | 23/12 | Fundo animado | O fundo podia cair quando o driver da placa é trocado, e sumia se um desligamento fosse cancelado | resolvido (parte só revista) |
| P-067 | 23/12 | lv-convert | "Caber em 10 MB" dizia que coube quando não coube; e o GIF de gravação de tela saía acelerado | resolvido |
| P-066 | 23/12 | lv-convert | Renomear: um arquivo em uso no meio de uma troca de nomes deixava os outros com um nome provisório | resolvido |
| P-065 | 23/12 | lv-convert | Compactar e Extrair aqui falhavam com emoji, japonês ou muitos arquivos, e travavam num .zip com senha | resolvido |
| P-064 | 23/12 | Media Island, Taskbar Styler | 16 tratadores da barra sem rede: um erro neles derrubaria o Explorer inteiro | resolvido |
| P-063 | 23/12 | Explorer GPU | Tirar o mouse de um vídeo travava a janela 40 a 270 ms | resolvido |
| P-062 | 23/12 | Barra de captura, Context Menu, Smooth Motion, Executar, relógio | Trocar ou desligar o mod no meio de algo deixava o Explorer com código que já não existe | resolvido |
| P-061 | 23/12 | os 10 mods de ferramenta | A trava "um processo só" não segurava nada: o processo velho e o novo ficavam juntos | resolvido |
| P-060 | 23/12 | Cartão de cópia | Dizia "Movido para a Lixeira" ao apagar num pendrive; Cancelar podia pegar a cópia errada | resolvido |
| P-059 | 23/12 | Área de transferência, conversor | Os itens fixados podiam se perder; e com ela ocupada, o Win+V colava o item errado | resolvido |
| P-058 | 23/12 | Explorer GPU | Depois de filtrar a pasta digitando, o Explorer podia ficar com itens dobrados ou já apagados na lista interna | resolvido |
| P-057 | 23/12 | Window Motion | Escrevia em memória de outro quando um programa fechava a janela no meio de um aviso (todo programa) | resolvido |
| P-056 | 23/12 | Noite | Cada tela apagada deixava uma placa de vídeo viva no processo | monitorando |
| P-055 | 23/12 | Barra de captura | A captura com rolagem às vezes saía sem um pedaço da página | resolvido |
| P-054 | 23/12 | Window Motion | Programas de console caíam ao abrir num terminal moderno (pseudoterminal do Windows) | resolvido |
| P-053 | 22/12 | Leitor, Translucent Windows | O Leitor abria cinza-claro e com a barra de título clara quando havia algo branco atrás | resolvido |
| P-052 | 22/12 | Media Island (suspeita) | O Explorer caiu uma vez ao trocar a ilha lv.24 pela lv.25 | monitorando |
| P-051 | 22/12 | Media Island | Abrir o TIDAL pela ilha o deixava numa janela pequena e fora do centro | resolvido |
| P-050 | 22/12 | Taskbar Smooth Motion, Avisos de vidro | TIDAL tocando sem o sinal de som na barra (e sem volume próprio) | resolvido |
| P-049 | 22/12 | Taskbar Smooth Motion | Do 5º app aberto e fechado em diante, o mod animava peças que já não estavam na tela | resolvido |
| P-048 | 22/12 | lv-convert | O conserto do P-047 travava a DLL do palco ao descarregar (pego no teste, antes de o dono usar) | resolvido |
| P-047 | 22/12 | lv-convert, mods de vidro | Cada cartão aberto deixava uma placa de vídeo viva no Explorer | resolvido |
| P-046 | 22/12 | Taskbar Smooth Motion | O risco do app esticava até 37 px antes de encolher | resolvido |
| P-045 | 22/12 | Barra de captura | Captura "meio esbranquiçada" com o monitor em HDR; cores fortes trocadas no vídeo | resolvido |
| P-044 | 22/12 | testes, Som da partida | Um teste meu abriu cartões por cima da partida do dono e tirou o jogo da frente | resolvido |
| P-043 | 22/12 | Som da partida, Noite | Cada abertura do cartão deixava uma placa de vídeo inteira viva no processo | resolvido |
| P-042 | 22/12 | Som da partida | A partida do World of Tanks começou e o mod não avisou | resolvido |
| P-041 | 22/12 | Windows (não é mod) | Gerenciador de Tarefas preso até ~5 s depois de aberto: não fecha antes disso | resolvido |
| P-040 | 22/12 | Avisos de vidro | Ctrl + roda não mudava o Opera, nem app que ainda não tocou; cartão atrás da miniatura | resolvido |
| P-039 | 22/12 | Avisos de vidro | Shift + roda mostrava o cartão e o brilho não mudava depois de o monitor apagar e voltar | resolvido |
| P-038 | 22/12 | Context Menu | Cor da pasta não aparecia | resolvido |
| P-037 | 22/12 | Center New Windows | Uma janela do Win+E abriu sem maximizar, uma vez em 20 | monitorando |
| P-036 | 22/12 | Noite, testes | Monitor desligado pelo cabo (DDC) some e nenhum comando o religa | resolvido (opção tirada) |
| P-035 | 22/12 | Media Island, Autohide | A barra se escondia antes de o painel da ilha fechar | resolvido |
| P-034 | 22/12 | Barra de downloads, Cartão de cópia | Dois avisos da mesma cópia, um em cima do outro | resolvido |
| P-033 | 21/12 | Explorer do Windows (não é mod nosso) | Cada janela de pasta deixa ~4,4 MB de memória de vídeo | aberto (baixo) |
| P-032 | 21/12 | lv-convert | Uma conversão contava como jogo em tela cheia: barra fora do topo, pílula sumia | resolvido |
| P-031 | 21/12 | Window Motion | Barra escondida não subia com o mouse depois de voltar da área de trabalho | resolvido |
| P-030 | 21/12 | testes | Um teste meu reiniciou o Explorer com o dono no PC | resolvido |
| P-029 | 21/12 | Windows (desligar) | Desligar leva 1 a 6 min: o Windows zera 24 GB de arquivo de paginação | monitorando |
| P-028 | 21/12 | Windows Animations (oficial), Window Motion, Flip 3D | World of Tanks em tela cheia não voltava da área de trabalho | resolvido |
| P-027 | 21/12 | Window Motion | O Windhawk recusava a página de configurações (texto com ": " sem aspas) | resolvido |
| P-026 | 21/12 | Windows Animations (oficial) × Window Motion | Dois mods animam minimizar e restaurar | resolvido |
| P-025 | 21/12 | vigia | Voltou a versão do mod errado num laço de quedas | resolvido |
| P-024 | 21/12 | Área de transferência, Segurar Win | Digitar esperava a área de transferência; atalhos mortos depois de Win+L | resolvido |
| P-023 | 21/12 | Cartão de cópia, Barra de downloads | Linhas acordando para sempre sem nada a fazer | resolvido |
| P-022 | 21/12 | vidro (todos), cartões do conversor | Preso em 60 fps, redesenhando sozinho; cartão parado a 180 quadros/s | resolvido |
| P-021 | 21/12 | Media Island | Painel a ~125 fps e 42–54% de um núcleo | resolvido |
| P-020 | 21/12 | Autohide, Media Island | Barra escondida: travadas de 0,8 s e queda do Explorer ao trocar a ilha | resolvido |
| P-019 | 21/12 | medidas, vidro | Tela apagada: compositor sem ritmo e medidas falsas | resolvido |
| P-018 | 21/12 | Cartão Desligar (teste meu) | Um teste desligou o PC do dono de verdade | resolvido |
| P-017 | 20/12 | Taskbar Smooth Motion | Ícones da barra tremiam ao abrir/fechar um app | resolvido |
| P-016 | 20/12 | Flip 3D (e Magic Pointer, Executar, Window Motion) | Alt+Tab 3D sumiu depois de instalar | resolvido (21/12) |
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

### P-072 · Ao voltar para uma pasta, Ctrl+A e Ctrl+Z não faziam nada · resolvido
- **Sintoma:** nenhum relatado; achado ao perguntar por que o Desfazer do P-070 se perdia. Voltando a uma pasta por Alt+Tab, clique ou barra, Ctrl+A e Ctrl+Z não
  funcionavam até clicar na lista. Setas, Ctrl+C, F2 e Delete, sim.
- **Causa:** o Explorer devolve o foco à lista dele, mas o Explorer GPU a esconde; o foco parava na moldura (`CabinetWClass`). Numa pasta em que o mod não age (Painel de
  Controle) o foco voltava certo: vem do desenho do mod original.
- **Solução (lv.21):** ao sair, o mod guarda se o foco era da lista; ao voltar, se ele ficou na moldura, devolve à lista com a função que o mod já tinha.
- **Resultado:** `foco_pasta.py`: antes Ctrl+A 1 de 4 e Ctrl+Z nada; agora 4 de 4 e desfeito, pelos três caminhos de volta.
- **Lição:** um teste que falha por "defeito do teste" (o foco) pode estar mostrando um defeito do mod.

### P-071 · O Alt+Tab morreu: o serviço de captura do Windows travou · resolvido
- **Sintoma:** no meio dos testes da noite, o Flip 3D parou de abrir, sem queda e sem aviso; o Alt+Tab não fazia nada, até trocar o processo.
- **Causa:** a pilha mostrou a linha principal parada em `GraphicsCaptureSession.Close()`, esperando o `CaptureService` (um svchost do Windows), em que duas linhas de
  `CapturePicker.Desktop.dll` esperavam uma pela outra. É uma corrida rara dentro do Windows: 320 aberturas e fechamentos seguidos não a repetiram, e as capturas dos outros
  programas seguiram funcionando.
- **Solução:** peça `lv-captura`: o `Close()` roda numa linha só para ele; se não volta, o mod segue e troca o próprio processo. No Flip 3D (vsync.14) e no Window Motion
  (lv.19), que capturam janelas. O Flip 3D também não espera mais para sempre ao ser trocado: a versão nova desistia e ficava sem nenhum.
- **Resultado:** `captura_presa.py` provoca a trava: o Flip 3D some em ~0,3 s mesmo assim, os dois processos renascem e tudo volta a funcionar.
- **Fica em aberto:** os cartões de vidro (`lv-vidro`) e a ilha capturam o monitor inteiro e fecham na linha deles. Nunca prenderam, nem com o serviço travado; se um dia
  prender, a peça está pronta.
- **Como testar:** `tools/test/bin/captura.exe` diz se o serviço responde agora.
- **Lição:** chamada a outro processo (um serviço, COM) pode nunca voltar. Nunca na linha que desenha ou ouve o teclado.

### P-070 · Desfazer não fazia nada com outra janela na frente · resolvido
- **Sintoma:** nenhum relatado; achado com um teste novo, ao reler as mudanças da noite.
- **Causa:** o botão trazia a pasta para a frente e simulava Ctrl+Z, mas o foco voltava para a moldura (`CabinetWClass`), não para a lista, e a tecla se perdia. Já era
  assim antes; a conferência da 1.4.2 (a pasta já está na frente?), feita na mesma hora, somou uma segunda falha.
- **Solução (1.4.3):** o comando de desfazer do Explorador (`WM_COMMAND` 0x701B) para o `SHELLDLL_DefView` da aba da frente.
- **Resultado:** `desfazer.py`: antes 0 de 3 arquivos voltavam com outra janela na frente; agora 3 de 3, em todas as voltas.
- **Lição:** simular teclas depende do foco, que não acompanha a janela da frente. Se há um comando para a janela certa, mandar o comando.

### P-069 · Extrair podia mexer num arquivo fora da pasta · resolvido
- **Sintoma:** nenhum visto pelo dono; achado por mim ao reler as mudanças da noite, e provado: um .zip com um nome começando por `/` (`/Users/...`) gravava
  por cima do arquivo verdadeiro desse caminho; estragado, o apagava. Valeu das 2h34 às 3h de 23/12, a versão que trocou o `tar.exe` pela biblioteca (P-065).
- **Causa:** pedi à biblioteca para recusar caminhos absolutos, e no Windows ela só recusa os com unidade (`C:\`). O `tar.exe` limpava o nome antes; eu não.
- **Solução:** `ArcInside`: todo nome perde a unidade e a barra do começo, e um com `..` é recusado com aviso; o mesmo para os elos (`hardlink`) de um .tar.
- **Resultado:** 33 casos (.zip e .tar, bons e estragados, `/`, `C:\`, `\\?\`, `..`, atalhos de arquivo e de pasta): 7 falhavam, agora 0.
- **Como testar:** `python tools/test/zip_fora.py` (não toma a tela).
- **Lição:** ao trocar uma ferramenta pronta por uma biblioteca, listar o que ela fazia calada (aqui, a segurança dos nomes) e testar com um arquivo hostil
  antes de instalar.

### P-068 · O fundo não aguentava a troca do driver nem um desligamento cancelado · resolvido (parte só revista)
- **Sintoma:** nenhum relatado; achado lendo o código.
- **Causa:** quando a placa some (atualizar o driver), o fundo tentava criar outra uma vez só; se ela ainda não existisse, seguia com um ponteiro vazio e
  caía. No aviso de desligamento cancelado (`WM_ENDSESSION` com 0) ele fechava do mesmo jeito.
- **Solução:** ele tenta de novo até a placa voltar; só fecha se a sessão acaba mesmo. Sem foto escolhida, passa a acompanhar a troca do papel de parede.
- **Resultado:** desligamento cancelado: continua vivo (testado). 180,0 fps, 0 perdidos. A placa que demora e a troca do papel de parede: só revistas
  lendo (testar pediria mexer no driver e no papel de parede do dono).
- **Lição:** "a placa sumiu" quase sempre é "ela volta daqui a uns segundos": tentar de novo, não uma vez só.

### P-067 · "Caber em 10 MB" não dizia a verdade, e o GIF mudava de velocidade · resolvido
- **Sintoma:** um vídeo de 12 minutos "Comprimido para 10 MB" ficava com 22 MB. Um GIF de 6 s com quadros irregulares durava 2,4 s.
- **Causa:** a taxa tinha um piso de 150 kbps em 360p, e o aviso do fim nunca olhava o tamanho. No GIF, todo quadro ganhava 0,08 s, mesmo quando no vídeo
  ele ficava mais (gravação de tela só grava quando algo muda).
- **Solução:** desce até 240p e 80 kbps; se mesmo assim não couber (no Explorer, 10 MB são 10 × 1024 × 1024), o aviso diz "Ficou com 17 MB · Vídeo longo demais
  para 10 MB". Cada quadro do GIF fica o tempo que ficou no vídeo.
- **Resultado:** 12 min: 22,1 → 17,4 MB, em 17 s em vez de 33 s, com o aviso certo. 2 min: igual ao de antes (9,6 MB). GIFs de 6, 6 e 8 s: 2,4, 5,8 e 7,7 → 6,0, 6,0 e 8,0 s.
- **Lição:** quem promete um resultado no nome do botão confere o resultado antes de dizer que conseguiu.

### P-066 · Renomear deixava nomes provisórios · resolvido
- **Sintoma:** nenhum relatado. No teste, "foto 01 a 06" numeradas a partir do 2, com uma presa por outro programa: três ficavam com o nome `~lv-14902140-0`.
- **Causa:** quando um nome novo é o nome atual de outro arquivo, tudo passa por um nome provisório; se a primeira volta parava no meio, ninguém desfazia.
- **Solução:** se não terminou, cada um volta ao nome de antes. Também: as comparações eram de cada arquivo com todos, a cada tecla.
- **Resultado:** os 6 com o nome original; 3000 arquivos: 568 → 72 ms por tecla.
- **Como testar:** `python tools/test/renomear.py` (toma o primeiro plano).

### P-065 · Compactar e Extrair aqui falhavam com nomes difíceis · resolvido
- **Sintoma:** nenhum relatado; achado testando. O `tar.exe` do Windows cai (0xc0000005) ao compactar um nome com emoji ou japonês e, ao extrair, para com erro.
  Com centenas de itens, a linha de comando estourava. Num .zip com senha, ele ficava esperando a senha para sempre, sem janela.
- **Causa:** o `tar.exe` converte os nomes para a página de código do PC. A biblioteca por baixo dele (`archiveint.dll`, do próprio Windows) aceita qualquer nome.
- **Solução:** `converter/tools/archive.inc` usa a biblioteca direto; o `tar.exe` fica de reserva se ela faltar. Falhou sem salvar nada: a pasta vazia é apagada;
  salvou uma parte: a pasta fica, e o aviso diz quantos saíram.
- **Resultado:** `arquivos.py`: versão velha 3 de 10, nova 10 de 10, igual byte a byte. 600 arquivos em 0,5 s.
- **Como testar:** `python tools/test/arquivos.py` (não abre janela).
- **Lição:** um programa de terceiros no meio do caminho precisa ser testado com os nomes que as pessoas usam, e com o que faz ele esperar uma resposta.

### P-064 · Tratadores da barra sem rede contra erro · resolvido
- **Sintoma:** nenhum relatado; achado lendo o código. É a mesma porta das quedas 0xc000027b de antes.
- **Causa:** o fiscal (`regras.py`) aceitava como protegido um tratador registrado com `auto_revoke`. Ele só se desregistra sozinho: a exceção escapa igual. Eram
  10 na Media Island (todo o mouse da ilha) e 6 no Taskbar Styler.
- **Solução:** ilha lv.27 e Styler lv.8, todos com `try`/`LvHandlerFailed`; e o fiscal agora lê o corpo de cada tratador com `auto_revoke`.
- **Resultado:** na versão velha da ilha o fiscal novo acusa os 10; hoje, 0 no projeto. Mesmo Explorer depois das trocas, `ilha.py` e `barra_topo.py` OK.
- **Como testar:** `python tools/regras.py <mod>`.
- **Lição:** uma trava só vale para o que ela lê; conferir o que ela deixa passar, não só o que ela pega.

### P-063 · Tirar o mouse de um vídeo travava a janela da pasta · resolvido
- **Sintoma:** nenhum relatado; achado lendo o código. Ícones grandes, mouse meio segundo sobre um vídeo e depois fora: a janela parava.
- **Causa:** ao sair, a linha da janela esperava a linha da prévia terminar (até 3 s). Abrir um vídeo não se interrompe.
- **Medido (o código do mod num programa à parte):** sair na hora em que o vídeo abria custava 270 a 130 ms; já tocando, 25 a 40 ms.
- **Solução:** Explorer GPU lv.20: a janela só avisa e segue; a linha termina sozinha e só o descarregamento a espera.
- **Resultado:** 24 saídas, a pior 2,7 ms.
- **Lição:** `WaitForSingleObject` numa linha de janela é uma trava, mesmo com limite; medir quanto o outro lado demora de verdade.

### P-062 · Código que ficava para trás ao trocar um mod · resolvido
- **Sintoma:** nenhum provado; achado lendo o código. Pode ser a causa do P-052 (o Smooth Motion foi trocado 53 s antes daquela queda), mas é só hipótese.
- **Causa:** o Windhawk tira a DLL quando o `Wh_ModUninit` volta. O que ainda ia rodar dela derruba o Explorer:
  - Barra de captura: salvar a foto ou o vídeo era uma linha solta (fechar um vídeo leva segundos), que ninguém esperava.
  - Context Menu: um menu aberto, um menu sumindo (120 ms), o voo e o renomear do "Novo", e o Abrir no Terminal. A limpeza destruía as janelas de
    outra linha de execução, o que o Windows recusa em silêncio.
  - Smooth Motion: desistia de limpar se a barra estivesse ocupada havia 1 s, e os avisos de som já na fila da barra ficavam.
  - Executar e relógio: o pedido de permissão da captura e o abrir da Luz noturna.
- **Solução:** Captura 2.1.3, Context Menu lv.27, Smooth Motion lv.10, Executar lv.9, relógio 1.3.2: o descarregamento espera tudo isso acabar. O menu
  conta o que está em uso (`InUse`); se algo ainda espera o dono (o pedido de administrador do Windows), a DLL fica na memória em vez de sair.
- **Mais dois, Explorer GPU lv.20:** a pergunta "Fechar N abas?" aberta (fecha sozinha e o mod espera) e uma imagem sendo colada com uma pergunta do Windows na
  tela (a DLL fica). Testado: mod trocado com a pergunta aberta 72 s, mesmo Explorer (`abas.ps1`).
- **Resultado:** mod trocado com um menu aberto na tela: o menu fecha, o Explorer é o mesmo, e o menu abre de novo.
- **Como testar:** `menu.ps1 -Segura 90` e, com o menu aberto, `tools/install.sh` do Context Menu.
- **Lição:** linha solta (`CloseHandle` logo depois de criar), `TryEnqueue`, timer e janela numa linha do Explorer: cada um precisa de quem o espere no
  `Wh_ModUninit`. `DestroyWindow` e `KillTimer` de outra linha não fazem nada.
- **23/12, segunda volta (P-062):** mais três do mesmo tipo: Executar lv.10 (apagava o motor do vidro com a linha ainda nele), Marquee lv.11 (o desligar podia
  esperar para sempre logo depois do ligar) e miniaturas lv.4 (não esperava o "fechar todas"). Nenhum tinha sido visto acontecer; achados lendo.

### P-061 · Dois processos do mesmo mod de ferramenta · resolvido
- **Sintoma:** nenhum relatado; o teste novo pôs um segundo processo do Tema de pé ao lado do primeiro, e os dois ficaram.
- **Causa:** erro meu no conserto do P-016: o novo esperava a **posse** da trava. Quem a pega é a linha principal, que o Windhawk encerra logo depois de
  carregar; a trava fica "abandonada" e a espera volta na hora. O velho e o novo rodavam juntos (dois donos do cursor, das luzes, do tema).
- **Solução:** a peça `lv-processo` (`LvToolAlone`): a trava é a **existência** do objeto, que dura até o último cabo do processo fechar. O novo tenta criá-lo
  por 10 s e desiste se ainda existir.
- **Resultado:** nos 9 instalados, o segundo processo desiste em 10,1 s. A troca de versão continua passando de um para o outro.
- **Como testar:** `python tools/test/dobro.py <id>`.
- **Lição:** "esperou e deu certo" não prova que esperou: medir quanto esperou.

### P-060 · Aviso falso de Lixeira e Cancelar na cópia errada · resolvido
- **Sintoma:** nenhum relatado; achado lendo o código.
- **Causa:** o aviso confiava no pedido (`FOF_ALLOWUNDO`), mas pendrive e rede não têm Lixeira: o Windows pergunta e apaga de vez. E os botões iam pelo número da
  linha, que muda quando outra cópia termina entre o clique e a próxima leitura (até 0,25 s).
- **Solução:** Cartão de cópia 1.4.2: conta pelo resultado de cada item (`PostDeleteItem` sem item novo = apagado de vez) e acha a cópia pelo título.
- **Resultado:** num programa à parte: para a Lixeira 0, de vez 1, pasta para a Lixeira 0.
- **Lição:** o que se diz ao dono sai do que aconteceu, não do que foi pedido.

### P-059 · Fixados que podiam se perder e colagem do item errado · resolvido
- **Sintoma:** nenhum relatado; achado lendo o código.
- **Causa:** (1) índice que existe e não abre por um instante era tratado como vazio, e a próxima cópia (ou a limpeza ao ligar o PC) gravava o vazio por cima;
  (2) com a Área de transferência presa por outro programa por mais de 0,1 s, o cartão seguia em frente e o Ctrl+V colava o que já estava nela.
- **Solução:** Área de transferência 1.2.2 e conversor: "não deu para ler" é diferente de "não existe", e quem não leu não grava; quem não abriu não cola.
- **Resultado:** com o índice preso por 0,2 s, lê os itens; por 0,9 s, desiste sem gravar; o fixado continua lá.
- **Lição:** leitura que falha nunca vira "lista vazia" quando depois se grava por cima.

### P-058 · Itens dobrados e fantasmas depois do filtro da pasta · resolvido
- **Sintoma:** na bateria, `filtro.ps1` contou 24 itens onde havia 12, e 656 onde havia 322. Na tela não se via (quem desenha é a nossa lista), mas a
  lista do Explorer é a que o Ctrl+A e o copiar usam.
- **Causa:** o filtro tira da lista do Explorer o que não casa e devolve depois. Se nesse meio tempo o Explorer relista a pasta sozinho (muita coisa mudou de
  uma vez), as duas mãos mexem juntas: sobra um arquivo já apagado. Repetido com o aviso `SHCNE_UPDATEDIR`: 5 de 12 voltas com um fantasma, para sempre.
  O dobro visto na bateria não se repetiu sozinho; a mesma conferência o cobre.
- **Solução:** Explorer GPU lv.19: ao limpar o filtro, ele ainda confere a lista por ~2 s (300 ms e 2 s): tira os repetidos, põe o que falta e tira
  o que já não está no disco. E se a listagem do disco falhar, ninguém é dado como apagado.
- **Como testar:** `$env:LV_TESTE_JA=1; powershell -NoProfile -File tools/test/filtro.ps1 -Voltas 12`.
- **Lição:** um teste que imprime o esperado e o achado sem comparar passa por bom; este agora dá OK ou RUIM.

### P-057 · Window Motion escrevia em memória de outro · resolvido
- **Sintoma:** nenhum visível; achado lendo o código. Pode dar queda sem explicação em qualquer programa (o mod entra em todos).
- **Causa:** a função que vigia a janela chamava o programa (`DefSubclassProc`) e depois usava o seu estado (`WinState`). Se o programa destruía a janela
  nessa chamada, o `WM_NCDESTROY` já tinha apagado o estado, e o mod escrevia num pedaço de memória que já era de outro. Provado: 40 de 60.
- **Solução:** lv.16: quem está no meio de uma chamada marca o estado; apagado, só quem está mais por fora o solta, e ninguém mais mexe nele.
- **Resultado:** 0 de 60.
- **Como testar:** `tools/test/bin/janela-some.exe` (não toma a tela; enche a memória solta com uma marca e vê se alguém mexeu).
- **Lição:** depois de `DefSubclassProc`, a janela pode já não existir: nada do estado dela vale sem conferir. Os outros mods foram conferidos.

### P-056 · Noite deixava uma placa de vídeo a cada tela apagada · monitorando
- **Sintoma:** o processo do Noite tinha 257 linhas de execução e 1400 alças depois de seis noites; os parecidos têm 42 a 49 linhas.
- **Causa:** a mesma do P-043 e do P-047: `CloseDarks` soltava os visuais sem `Commit`, e o compositor guardava a placa inteira (41 linhas do driver).
- **Solução:** Noite 1.0.4: cada janela preta guarda o aparelho que a fez, faz o `Commit` nele e só então o solta. A troca de tela não tem mais clarão.
- **Resultado:** no teste, 82 linhas no fim → 0; troca de tela: 147 olhadas, 0 com luz.
- **Como testar:** `python tools/test/noite.py escuro`; no uso, `python tools/test/alcas.py --pid <do Noite> --linhas` depois de algumas noites.

### P-055 · A captura com rolagem perdia pedaços · resolvido
- **Sintoma:** 6 de 11 capturas compridas do teste saíam sem 240 a 480 px, sem aviso.
- **Causa:** a página demorava a andar depois do giro da roda; o laço a achava parada, girava de novo, o salto dobrava, e numa página de linhas
  parecidas a emenda casava no lugar errado (nota 0,75 aceita).
- **Solução:** Barra de captura 2.1.1: espera a página sair do lugar antes de dizer que parou; giros de 42% da janela; a emenda recusa um lugar longe
  do esperado com nota abaixo de 0,82 (os certos, com um vídeo no meio, ficam entre 0,84 e 0,87).
- **Resultado:** 4 de 4 voltas de `rolagem.py` e 3 de 3 capturas compridas inteiras. 7200 px: 7,4 → 8,4 s.
- **Como testar:** `python tools/test/rolagem.py` (toma a tela) e `tools/test/bin/costura.exe` (só contas).
- **Lição:** "parado" depois de um pedido não prova que o pedido foi atendido: esperar primeiro a mudança, depois o repouso.

### P-054 · Programa de console caía ao abrir · resolvido
- **Sintoma:** ninguém tinha notado: 21 quedas do `pwsh.exe` nos eventos do Windows entre 20 e 23/12 (o `saude.py` só olhava o Explorer). Repetido
  em teste: **33 de 33** programas (pwsh, powershell, cmd) caíam ao abrir num pseudoterminal (`CreatePseudoConsole`).
- **Causa:** a janela do terminal (`PseudoConsoleWindow`) é do `conhost.exe`, mas o Windows a dá como do programa de console, até na linha de execução.
  O Window Motion a prendia de dentro do programa: o `SetWindowSubclass` seguia um ponteiro da memória do conhost (0xc0000005 em
  `comctl32.dll+0x26f34`, ou 0xc0000409). A `ConsoleWindowClass`, com o mesmo truque, já era pulada. Vem da lv.8 (19/12).
- **Solução:** Window Motion lv.15 pula a `PseudoConsoleWindow`.
- **Resultado:** 36 de 36 abrem e fecham sem cair.
- **Como testar:** `python tools/test/console.py 15` (não toma a tela). Pelo Git Bash, um `/c` vira `C:/`: usar `MSYS_NO_PATHCONV=1`.
- **Lição:** "a janela é deste processo" (`GetWindowThreadProcessId`) mente para janelas de console. E mod que entra em todo programa (`*`) se confere
  pelas quedas de **todos** os programas, não só do Explorer.

### P-053 · O Leitor abria cinza-claro · resolvido
- **Sintoma:** com uma janela branca atrás, ~400 ms de cinza-claro ao abrir (14% da luz do branco) e a barra de título #505050 no tema Sépia.
- **Causa:** o Translucent Windows põe o vidro dele assim que o `CreateWindowEx` volta; a marca `LvOwnGlass` posta depois já não adianta.
- **Solução:** a marca entra no `WM_NCCREATE`; a barra de título e a faixa da rolagem levam a cor do tema.
- **Resultado:** a foto mais clara ao abrir tem 1,2% da luz do branco (o próprio texto); barra #1a1510, igual ao fundo.
- **Como testar:** `python tools/test/leitor_tela.py`.
- **Lição:** janela nova nossa com cor própria: `LvOwnGlass` no `WM_NCCREATE`, e testar com algo branco atrás.

### P-052 · Explorer caiu ao trocar a ilha · monitorando
- **Sintoma:** 22/12 22:47:34, no instante em que a lv.25 entrou: 0xc0000409 (motivo 10: chamada para um endereço inválido) na linha da barra, vinda do
  layout de `Windows.UI.Xaml.dll` (+0x1af39e, +0x1a80d6). Voltou sozinho.
- **Causa:** não provada. Nenhum mod na pilha. Naquela sessão a lv.24 tinha sido usada e outros dois mods tinham acabado de ser trocados.
- **O que se testou depois:** 9 trocas com a barra escondida e 6 depois de abrir e clicar no cartão (lv.25 e cópias de teste): nenhuma queda.
- **Se voltar:** `dumpstack.py`; ver se a versão que saía era a lv.24 (então não há o que consertar) ou a lv.25.

### P-051 · O TIDAL abria pequeno pela ilha · resolvido
- **Sintoma:** o dono: "abre o Tidal em janela reduzida toda descentralizada".
- **Causa:** o nome do TIDAL (`com.squirrel.TIDAL.TIDAL`) só existe no atalho dele; nem a janela nem o processo o dizem. A ilha não achava a janela
  aberta e mandava iniciar o app outra vez; o TIDAL então se mostrava no tamanho "normal" guardado (164, −23). E a ilha nunca maximizava ninguém.
- **Solução:** ilha lv.25: a janela é achada também pelo atalho, e abre maximizada, inclusive se o app estava na bandeja.
- **Resultado:** `ilha.py --abre TIDAL`: minimizado, pequeno e na bandeja → maximizado e na frente.
- **Lição:** é o P-040 em outro mod: quem procura "a janela deste app" usa a peça `lv-som-app`, não uma comparação própria.

### P-050 · TIDAL sem o sinal de som · resolvido
- **Sintoma:** tocando, nenhuma barrinha ao lado do risco. O Ctrl + roda também não achava o som dele.
- **Causa:** quem toca é `TIDALPlayer.exe`, filho do `TIDAL.exe`. A peça `lv-som-app` só subia para um pai com o mesmo nome (Chrome, Discord).
- **Solução:** sobe também de um ajudante: mora na pasta do pai e não tem janela (`IsHelperOf`). Um jogo na pasta da Steam tem janela: não vira Steam.
- **Resultado:** o sinal aparece; Ctrl + roda: 100 → 98 → 100 na sessão do TIDALPlayer.
- **Como testar:** `avisos.py app tidal --foto`, com o TIDAL aberto.

### P-049 · Botões reciclados da barra: o mod olhava para as peças velhas · resolvido
- **Sintoma:** o sinal de som novo aparecia nas primeiras vezes e depois não aparecia mais. O teste passou várias vezes antes de falhar.
- **Causa:** o Windows guarda 4 botões de apps fechados e remonta o botão por dentro ao reaproveitá-lo. O ícone e o risco guardados pelo mod ficavam
  soltos: o risco dava x = −1137 e a cor parada, e o sinal ia parar longe. Defeito antigo: valia também para o tamanho do ícone no hover e no aperto.
- **Solução:** lv.8: conferir a cada passada se a peça guardada ainda está dentro do botão (`IsInside`).
- **Resultado:** `som_fundo.py`: antes, falha exata da 5ª vez em diante; depois, 10 de 10.
- **Lição:** o que mexe com botões da barra se testa com mais de 5 apps abertos e fechados. E, num defeito intermitente, registrar os valores antes de
  consertar: três suposições minhas (Win+V, avisos do Windows, desenho preso) estavam erradas ou eram só parte.

### P-048 · A placa de vídeo morrendo dentro do FreeLibrary trava tudo · resolvido
- **Sintoma:** depois do conserto do P-047, uma conversão de teste no hospedeiro acabou a animação e o processo nunca fechou. A versão ficou instalada
  ~15 minutos, com o dono longe; no Explorer, a primeira conversão o teria congelado.
- **Causa:** as miniaturas do palco (`sg`, um global) viraram as últimas a segurar a placa. Globais são destruídos no `FreeLibrary`, com a trava do
  carregador na mão; o driver espera as linhas dele acabarem, e elas esperam essa trava. Antes a placa nunca morria, e isso escondia o problema.
- **Solução:** `sg = {}` antes do `ReleaseWin`; e a última referência sai no fim do `LvStageRun` (`LetGpuGo`): se algum global ainda segura a placa, ela
  fica viva de propósito e o log diz "gpu: erro". A mesma guarda nos Avisos de vidro e na Barra de captura.
- **Resultado:** `sobras.py`: 11 de 11 (9 cartões e 2 conversões), 0 linhas e nenhuma trava.
- **Lição:** quem conserta um vazamento muda a hora em que as coisas morrem: testar o descarregamento de todos os caminhos, não só dos cartões. E um
  processo de teste que não fecha é um defeito até prova em contrário.

### P-047 · Cada cartão aberto deixava uma placa de vídeo no Explorer · resolvido
- **Sintoma:** o Explorer com 1,6 GB e 566 linhas do driver da NVIDIA (`nvwgf2umx.dll`), num dia de muito uso e teste.
- **Medido:** a hora em que cada linha nasceu: grupos de ~19 na mesma hora em que o diário do conversor mostra um cartão abrindo (Win+V, Desligar), e no
  primeiro uso de um mod de vidro depois de reinstalado.
- **Causa:** a mesma do P-043 (faltava o `Commit` do DirectComposition ao soltar os visuais). Lá só os dois mods novos foram consertados; achei que os
  outros só perdiam uma placa por reinstalação, e o conversor ficou de fora.
- **Solução:** o `Commit` no `ReleaseWin` do conversor (vale para todos os cartões e o palco), nos Avisos de vidro 1.5 e na Barra de captura 2.1.
- **Resultado:** no hospedeiro, ~20 linhas por cartão → 0; Win+V 3 vezes no Explorer: 566 antes e depois; reinstalar os dois mods depois de usados:
  607 → 566. As 566 antigas só saem quando o Explorer reiniciar.
- **Não explicado:** no hospedeiro a versão velha deixava só uma placa pendente, sem somar; no Explorer somava.
- **23/12:** os cinco que faltavam (Cartão de cópia, Área de transferência, Barra de downloads, Segurar Win, Context Menu) também devolvem: 210 linhas antes e
  depois de reinstalar todos.
- **Lição:** um defeito de uma peça se procura em todos os lugares com o mesmo código, no mesmo dia.

### P-046 · O risco do app esticava antes de encolher · resolvido
- **Sintoma:** achado ao fotografar a barra para o sinal de som: ao perder a frente, o risco ia de 16 a 37 px e só então a 6.
- **Causa:** duas animações multiplicadas: a do Windows e a nossa (`AnimateIndicator`).
- **Solução:** Taskbar Smooth Motion lv.8: a nossa saiu.
- **Resultado:** só desce (16 → 5 px) ou só sobe, em ~200 ms.
- **Como testar:** `risco.py`.
- **Lição:** antes de animar algo do Windows, medir se ele já anima.

### P-045 · Capturas "meio esbranquiçadas" com o monitor em HDR · resolvido
- **Sintoma:** o dono: "uso HDR no monitor e sempre sai meio estranho na tela, tudo meio esbranquiçado".
- **Medido:** janela comum: a captura de 8 bits sai idêntica (diferença 0). Conteúdo HDR (jogo com Auto HDR, vídeo): tudo acima do branco comum
  virava 255 por canal, laranja virava amarelo claro. Vídeo gravado: cores fortes até 40 fora, e nenhuma informação de cor no arquivo.
- **Causa:** duas. A captura em 8 bits corta o que passa do branco comum; e o conversor do Media Foundation passa para NV12 em BT.601, que os
  leitores mostram como 709.
- **Solução:** Barra de captura 2.1: captura em ponto flutuante e curva de tons quando há algo acima do branco (sem isso, idêntico); conversão do
  vídeo na GPU em 709 e o arquivo diz isso.
- **Resultado:** foto e GIF com diferença 0, vídeo 2; tons acima do branco separados; 59,8 quadros/s em tela inteira.
- **Como testar:** `bin/cores.exe`, `gravacao.py`, `ritmo_video.py`. Fotos feitas por outros programas (Print Screen do Windows) não passam por aqui.
- **Lição:** cinza certo não prova cor certa: a matriz errada só aparece nas cores fortes.

### P-044 · Um teste tirou o jogo do dono da frente, no meio da partida · resolvido
- **Sintoma:** 22/12, 16:34:58 e 16:35:34: 0,3 s depois de cada cartão do `partida.py`, o World of Tanks calou o som (perdeu a frente). O dono
  tinha voltado ao PC e entrado numa partida enquanto eu repetia o teste.
- **Causa:** uma janela "sempre visível" nova por cima de um jogo em tela cheia exclusiva tira o jogo da tela. E o teste em "segundo plano" não
  olhava se o jogo de verdade estava aberto; o de mentira ainda tomou o lugar dele no mod.
- **Junto, um defeito da 1.2:** ao voltar, o jogo é anunciado como ativo quando ainda conta como minimizado, e o mod seguia achando que ele estava
  fora (às 16:35:18 avisou de novo, no meio da partida).
- **Solução:** `tela.jogo_aberto()`: `partida.py` e `voltar.py` se recusam. Som da partida 1.2.1: vale o que o Windows anunciou, e o mod confere de novo a
  cada segundo; nunca abre o cartão com uma tela cheia na frente (só o som).
- **Resultado (22/12, à noite, jogo fechado):** `partida.py` e `voltar.py` passaram na 1.2.1. O item das saídas de som deu RUIM primeiro por culpa do teste:
  o dono trocou o som para "Sonar", comprido, e os toques emendados contam como um; o critério passou a ser por grupo de toques.
- **Lição:** "em segundo plano" não basta para um teste que mostra uma janela: conferir se o dono voltou e se há um jogo aberto.

### P-043 · O cartão de vidro não devolvia a placa de vídeo · resolvido
- **Sintoma:** o processo do Som da partida com 218 linhas e o do Noite com 258, parados. Cada abertura do cartão somava 20 a 42 linhas do
  driver da NVIDIA, que nunca saíam.
- **Causa:** ao soltar os visuais do DirectComposition, as remoções ficam pendentes até o próximo `Commit`, e seguram o compositor, que segura
  a placa (209 referências depois de "soltar tudo").
- **Solução:** peça `lv-cartao`: `LetGo()` dá um `Commit` antes de `g_gfx = Gfx{}`. Som da partida 1.2, Noite 1.0.3.
- **Resultado:** 0 referências; 10 linhas depois de três aberturas, 11 MB.
- **Falta:** os outros mods com vidro soltam a placa só ao descarregar, sem esse `Commit`: cada reinstalação deixa uma para trás no Explorer (uma
  parte do que o `saude.py` chama de possível vazamento em dias de muito teste). Pôr o `Commit` quando cada um for mexido. Feito no conversor, nos
  Avisos de vidro e na Barra de captura (P-047).
- **Lição:** soltar a GPU se confere contando as linhas do processo, não só a memória.

### P-042 · A partida começou e o mod ficou calado · resolvido
- **Sintoma:** o dono perdeu uma partida em 22/12: "o mod não me avisou quando a thumbnailzinha começou a piscar". O diário do jogo diz que ela
  carregou às 15:51:37 e começou às 15:52:15.
- **O que se provou:** nem o cartão abriu (cada abertura deixa linhas com hora de nascimento, P-043, e não há nenhuma nessa hora). E a saída
  padrão do Windows, das 15:48 às 15:52:30, não era a do monitor: o som, se tocasse, só sairia lá.
- **Causa (reproduzida com um jogo de mentira; a da partida dele não deixou registro):** o Windows só manda "piscou" (0x8006) quando o botão
  estava apagado. Se ele já estava aceso por outro motivo (o jogo pediu a frente e o Windows negou), a piscada da partida chega como
  "redesenhou" (6), que a 1.1 jogava fora. O mesmo com `FLASHW_ALL`.
- **Solução (1.2):** três gatilhos em vez de um: o diário do jogo (a partida começa a carregar, ~30 s antes), "piscou", e "redesenhou" com
  a partida já carregada. Som em todas as saídas ativas; insiste até ele voltar; e o `lv-partida.log` conta o que o mod viu e fez.
- **Resultado:** `partida.py` 7 de 7: carregar → aviso em 0,5 s; botão já aceso → 0 ms; 4 saídas tocando. **Numa partida de verdade (22/12,
  16:34:36):** aviso 34 ms depois de ela começar a carregar, e o dono no jogo 1,2 s depois. **Com a 1.2.1, combinado com ele (16:49:56):** som em
  0,9 s, cartão em 1,2 s, o clique trouxe o jogo em 72 ms. "Deu certo, sensacional".
- **Lição:** um aviso que não pode falhar precisa de mais de um gatilho e de um registro. Um teste de som tem de olhar todas as saídas: o
  antigo ficou "RUIM" só porque a padrão trocou no meio.

### P-041 · O Gerenciador de Tarefas demora a fechar · resolvido (22/12)
- **Sintoma:** "às vezes leva uns segundinhos para fechar". Medido: fechado 1,2 / 2,5 / 4 s depois de abrir, some em 3,6 / 2,3 / 0,8 s;
  aberto há 8 s, some em 38 ms. Sempre ~5,3 s depois de **abrir**.
- **Causa:** ao abrir, uma linha dele pergunta o histórico de uso dos programas ao serviço DPS (Política de Diagnóstico). O serviço tenta ligar
  e sai com "Acesso negado", a pergunta só desiste depois de ~5 s, e ao fechar o Gerenciador espera essa linha. Nenhum mod na
  pilha. O serviço não grava desde julho: uma permissão do Windows neste PC está fora do padrão (detalhe só em `backups/`).
- **Solução:** a permissão padrão voltou, com o ok do dono ("Pode fazer os três"); o serviço liga. Como desfazer: `backups/`.
- **Resultado:** fechado 3 s depois de abrir, a janela some em 56 a 95 ms (era ~1,9 s) e o processo sai em 116 a 165 ms.
- **Lição:** `fecha_app.py` mede; o retrato pequeno (MiniDump) lido por `dumpstack.py --todas` diz em que cada linha espera; `wpr` +
  `xperf` (já instalados) mostram qual arquivo foi negado.

### P-040 · Volume de um app: Opera e app calado · resolvido
- **Sintoma:** Ctrl + roda no Opera mostrava "—" ou nada; o cartão às vezes ficava atrás da miniatura.
- **Causa:** o botão se chama `OperaSoftware.OperaWebBrowser.…` (o nome vem do atalho), mas a janela e o processo não dizem isso. App sem som
  não tem volume no Windows. A miniatura vive numa faixa acima das janelas comuns.
- **Solução:** Avisos 1.4 e Miniaturas lv.3 (fichas). **Resultado:** Opera 98 → 96 → 98; programa de teste calado, pedido 90, começou em 90;
  cartão acaba em y=842, miniatura começa em 867.

### P-039 · O brilho parava de obedecer · resolvido
- **Sintoma:** o cartão do Shift + roda andava e o monitor não; só o botão dele funcionava. Depois do Noite, e no passado depois de 5 min parado.
- **Causa:** a alça do monitor morre quando ele sai do cabo e volta, e a linha do brilho guardava a primeira para sempre; pior, dava a ordem
  por cumprida mesmo quando falhava. Reproduzido: 1, 1, 1, 1 com +1 +1 −2.
- **Solução:** Avisos 1.4: reabre, relê, confere e insiste (ficha). **Resultado:** 1 → 2 → 3 → 1 no monitor dele; 9 casos com monitor falso.
- **Lição:** o teste com o monitor falso achou o caso da alça que diz "sim" e não faz nada; o de verdade não mostraria.

### P-038 · A cor da pasta não aparecia · resolvido
- **Sintoma:** pintar uma pasta gravava o `desktop.ini`, mas ela seguia amarela em ícones médios e grandes.
- **Causa:** nesses tamanhos o Windows mostra a *prévia* da pasta, guardada pelo caminho; mudar o ícone, a data ou avisar o shell não a renova.
- **Solução:** Context Menu lv.25 pede a prévia uma vez à força. **Resultado:** verde na hora, visto na tela.

### P-037 · Uma janela do Win+E abriu sem maximizar · monitorando
- **Sintoma:** no `rede.ps1` de 22/12 (13h40) a primeira janela do Win+E não ficou maximizada. Não se repetiu em 18 aberturas, com pausas de
  0,3 a 8 s e com a mesma sequência de testes antes.
- **O que se sabe:** o Windows 11 deixa uma janela do Explorer pronta e escondida e a mostra no Win+E (~50 ms; sem ela, ~190 ms). As duas
  formas maximizam. Causa não achada.
- **Se voltar:** `python tools/test/wine.py` diz se a janela já existia escondida e por que estados passou.

### P-036 · O monitor desligado pelo cabo não religa por programa · resolvido
- **Sintoma:** no teste com o ok do dono (22/12, 13h), VCP D6 = 4 apagou o monitor e ele ficou preto depois de D6 = 1.
- **Causa:** desligado assim, o monitor dele (LG UltraGear) sai do cabo: o Windows segue com uma tela fantasma de 1920×1080 a 180 Hz e não
  há mais aparelho para receber o comando. Cortar e devolver o sinal (`SC_MONITORPOWER`) e refazer a detecção também não o acordam.
- **Solução:** a opção `monitorOff` saiu do Noite (1.0.1); só preto + brilho 0. Ele voltou minutos depois, sem comando nosso;
  o brilho só obedeceu ~20 s depois, e a 1.0.2 insiste.
- **Lição:** o monitor dizer que aceita um comando não garante a volta. Antes de um teste sem volta por programa, avisar o que o dono pode ter
  de fazer com a mão, e saber como avisá-lo com a tela preta (o aviso no celular dele está desligado).

### P-035 · A barra se escondia antes de o painel da ilha fechar · resolvido
- **Sintoma (o dono, 22/12):** "Quando eu fecho a ilha e a taskbar encolhe antes de a ilha fechar, a ilha fica meio bugada pois
  não tem para onde ir"; só visual, some depois.
- **Causa:** fechar o painel anima de volta para a ilha, que mora na barra; o clique fora do painel também conta como "o mouse
  saiu da barra", e o Autohide a escondia no meio da animação.
- **Solução:** a ilha marca a barra com `LvKeepBar` enquanto o painel existe (lv.24) e o Autohide adia o esconder (vsync.6). Se a
  barra já saiu, o painel fecha de uma vez.
- **Conferido (22/12):** `python tools/test/ilha.py --fecha`, três vezes: o painel some em 303 a 329 ms e a barra começa a descer 76 a
  101 ms depois.
- **Lição:** o que anima até a barra tem de segurar a barra.

### P-034 · Dois avisos da mesma cópia · resolvido
- **Sintoma (o dono, 22/12, com foto):** "tenho dois popups aí, o menor é inútil".
- **Causa:** o Cartão de cópia e a Barra de downloads nasceram separados e os dois mostram cópias do Explorer.
- **Solução:** o Cartão de cópia avisa que cuida delas; a pílula deixa as cópias para ele e fica acima dele quando tem um
  download para mostrar.
- **Resultado:** `pilula.py`: nada na cópia; com um download, a pílula termina 12 px acima do cartão.
- **Lição:** ao criar um mod que mostra algo, procurar quem já mostra a mesma coisa.

### P-033 · Cada janela de pasta deixa memória de vídeo no Explorer · aberto (baixo)
- **Sintoma:** medido em 21/12: cada janela de pasta aberta e fechada deixa ~4,4 MB de memória de vídeo, 0,7 MB de memória e
  36 a 95 alças no Explorer (Início: 8,8 MB). Não volta sozinho; some quando o Explorer reinicia.
- **Causa:** não é mod nosso. Na pasta **Rede**, onde o Explorer GPU não desenha nada, sobra o mesmo que na Lixeira, onde ele
  desenha; no Painel de Controle, que não tem a barra de comandos nova, sobra zero. É a interface nova (WinUI) do Explorer:
  do Windows ou do File Explorer Styler, que a pinta. Só desligando o Styler por um minuto para saber qual.
- **23/12:** umas 13 das ~39 alças de cada janela são do Explorer para ele mesmo (`Process`, acesso 0x1410). Nenhum mod carregado, nosso ou oficial, pede
  essa alça: essa parte é do Windows. Win+V e menu de contexto repetidos não somam nada.
- **23/12, fim da revisão:** igual a 21/12 (4,4 MB de vídeo; 32 a 57 alças; o mesmo em Rede). Mas uma noite de testes abriu centenas de pastas e deixou o Explorer com
  3,1 GB de vídeo: depois de uma bateria dessas, reiniciar o PC (ou o Explorer, com o ok do dono).
- **Peso real:** 50 janelas num dia são ~220 MB de 12 GB. Não vale mexer.
- **Como testar:** `powershell -File tools/test/janelas-fundo.ps1 [-Folder "shell:NetworkPlacesFolder"]` (fora da tela).
- **Lição:** para saber se um mod é o culpado sem desligá-lo, repetir num lugar onde ele não age.

### P-032 · Uma conversão contava como jogo em tela cheia · resolvido
- **Sintoma:** durante uma conversão, a barra de tarefas saía do topo, os avisos calavam e a pílula da Barra de downloads
  sumia aos 0,9 s, com a conversão ainda no meio.
- **Causa:** a janela do palco cobre o monitor inteiro (transparente, invisível ao mouse, nunca ativa). Para o Windows, basta
  isso para ser um programa em tela cheia; o nosso `LvFullScreen()` acreditava nele.
- **Solução:** a propriedade `NonRudeHWND` na janela do palco. **Resultado:** estado normal e barra no topo o tempo todo; a
  pílula fica até o fim da conversão.
- **Como testar:** `python tools/test/tela_cheia.py 20` (e abrir o que se quer conferir) ou `tela_cheia.py -- <comando>`.
- **Lição:** janela nossa do tamanho do monitor muda o comportamento do Windows inteiro (CONEXOES).

### P-031 · A barra escondida não subia mais com o mouse · resolvido
- **Sintoma:** voltar da área de trabalho (Win+D, Win+M) para uma janela, e a barra que se esconde não atendia o mouse na borda
  de baixo até outra janela ser ativada.
- **Causa:** com a área de trabalho na frente, o Explorer tira a barra do topo e a devolve quando avalia a próxima janela
  ativada. O Window Motion esconde a janela (cloak) enquanto anima a volta; escondida, ela não conta, e ele não olha de novo.
- **Solução:** Window Motion lv.14 repete o aviso de janela ativada quando a janela aparece (`BringTaskbarBack`).
  **Resultado:** presa em 4 de 4 antes; nenhuma depois.
- **Como testar:** `python tools/test/barra_topo.py` (toma a tela; `--isolar` testa cada combinação de mods).

### P-030 · Um teste meu reiniciou o Explorer com o dono no PC · resolvido
- **Sintoma:** 21/12 21:05: ao provar a trava nova dos testes de tela, ela disse "não pode" e os testes rodaram assim mesmo:
  o Explorer foi reiniciado, pastas e o Paint abriram e fecharam, um Esc foi para o app do Claude. Nada se perdeu.
- **Causa:** a trava era um script incluído com `.`, e o `exit` lá dentro **não para quem o incluiu**.
- **Solução:** o `exit` fica em cada teste (`if (-not $livre) { exit 1 }`); o `clique-barra.ps1` só reinicia o Explorer com
  `-ReiniciarExplorer`. Junto: `cartoes.ps1` e `rede.ps1` com `-Only a,b` pelo Bash rodavam **zero** testes e diziam OK.
- **Lição:** provar uma trava com um teste que não faça mal se ela falhar. Teste que toma o PC: avisar e esperar o ok
  (DECISOES).

### P-029 · Desligar e reiniciar levam de 1 a 6 minutos · monitorando
- **Sintoma:** os últimos 11 desligamentos: 223, 64, 124, 344, 161, 62, 58, 71, 157, 65 e 60 s. O dono passou a desligar no
  botão da torre.
- **Causa:** `ClearPageFileAtShutdown = 1` (em `HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Memory Management`):
  o Windows escreve zeros no arquivo de paginação inteiro, de 24 GB fixos, a cada desligamento. Fechar programas e serviços
  leva só 4 a 14 s. O SSD quase cheio não é a causa, mas deixa a escrita mais lenta e irregular.
- **Solução (22/12, ok do dono):** o arquivo de paginação passou de 24 GB (até 48) para **4 GB (até 16)**, e continua sendo zerado: a proteção
  fica. O uso máximo medido foi 452 MB. Vale depois do próximo reinício; esse primeiro desligamento ainda zera os 24 GB.
- **Se faltar:** aviso de pouca memória ou um programa que fecha sozinho. A chave antiga está em `backups/`.
- **Como testar:** a linha "Último desligamento" do `saude.py` (acima de 30 s ela diz LENTO).
- **Lição:** desligar no botão da torre no meio disso corta gravações: foi assim que o `main` zerou (P-003).

### P-028 · World of Tanks em tela cheia não voltava da área de trabalho · resolvido
- **Sintoma (o dono):** "quando está em tela cheia e eu vou para a área de trabalho e tento voltar para o jogo ele não
  consegue, abre por meio segundo e volta". No `game.log`: "Unexpectedly lost exclusive fullscreen: minimising!", 31 vezes.
- **Causa:** o jogo usa a tela exclusiva. Ao voltar, ele a toma; se nesse instante alguém esconde a janela dele (cloak) ou a
  restaura de fora com `ShowWindowAsync`, ele perde a tela e se minimiza. Três faziam isso: o oficial **Windows Animations**
  (todo programa), o nosso **Window Motion** (idem) e o **Flip 3D** (pelo Alt+Tab).
- **Solução:** Window Motion lv.13 e Flip 3D vsync.11 e vsync.12 deixam jogos em paz (peça `lv-jogo`); no Windows Animations,
  `WorldOfTanks.exe` na lista de exclusão (Windhawk → Windows Animations → Avançado; desfazer: tirar de lá). Nada foi mexido
  no jogo.
- **Resultado:** pela barra, 0 de 5 antes e 10 de 10 depois; por Alt+Tab, 0 de 3 e 10 de 10; versão final, 12 de 12 (barra,
  Alt+Tab, ida e volta rápidas, Win+D → Alt+Tab).
- **Como testar:** `python tools/test/foco.py --teste` (jogo de mentira com tela exclusiva); com o jogo de verdade aberto na
  garagem, `foco.py --volta 3` (também `--flip`, `--rapido`, `--area`) e contar as linhas novas no `game.log`.
- **Lição:** minha primeira teoria (uma janela por cima) estava errada; só tirar um mod de cada vez mostrou os três.
  Outro jogo de tela exclusiva sofre o mesmo com o Windows Animations ligado: mais um motivo para o P-026.

### P-027 · Window Motion: página de configurações recusada pelo Windhawk · resolvido
- **Sintoma:** nenhum visível; o `check.sh` acusou em 21/12, com a lv.11 já no GitHub.
- **Causa:** descrição "Win+D: as janelas…" sem aspas: em YAML, ": " no meio de um texto começa outro campo.
- **Solução:** aspas (lv.12) e a regra `config` no fiscal, que a trava de commit também roda.
- **Lição:** a conferência que só existia no `check.sh` não protegia o commit.

### P-026 · Dois mods animam minimizar e restaurar · resolvido (22/12)
- **Sintoma:** medido em 21/12: com o oficial **Windows Animations** e o **Window Motion** ligados, a janela "fantasma" do
  oficial fica ~100 ms por cima da janela já aberta. Com o oficial desligado, só a nossa (230 e 244 ms).
- **Mais um efeito (P-028):** o oficial derruba jogos em tela cheia exclusiva ao voltar para eles. O World of Tanks está na
  lista de exclusão dele; qualquer outro jogo assim teria de entrar também.
- **Solução:** o oficial foi desligado, com o ok do dono (voltar: `python tools/versoes.py ligar windows-animations`). Podia ser a causa do
  "Window Motion ainda pisca?" que ele não respondeu.
- **Lição:** o `conflicts.py` só olhava os nossos mods; agora olha também os 13 oficiais ligados.

### P-025 · O vigia voltou a versão do mod errado · resolvido
- **Sintoma:** 21/12 18:43: duas quedas causadas por um teste meu na ilha, e o vigia voltou o Autohide para a vsync.2.
- **Causa:** o `SetTimer_Hook` do Autohide está na pilha de quase toda queda da barra (só repassa a chamada), e o vigia
  aceitava qualquer mod da pilha.
- **Solução:** funções que só repassam não contam (`PASSA`), o mod tem de estar perto do topo (`PERTO`), e com o marcador
  `%LOCALAPPDATA%\lv-teste-em-curso` (menos de 5 min) ele só anota. **Resultado:** nas quedas seguintes não mexeu em nada.

### P-024 · Teclado: digitar esperava, e atalhos morriam depois de Win+L · resolvido
- **Causa:** (1) o gancho de teclado do Win+V morava na linha que lê e grava a área de transferência; o Windows espera o
  gancho a cada tecla do PC inteiro. (2) A soltura do Win acontece com o PC bloqueado e não chega ao gancho: o mod achava
  que ele continuava apertado (o cartão de atalhos não abria; o próximo "v" abria a Área de transferência).
- **Solução:** gancho em linha própria (Área de transferência 1.2); a repetição só vale por 1,5 s (Segurar Win 1.0.3);
  `GetAsyncKeyState` no lugar da memória do mod.
- **Lição:** gancho `WH_KEYBOARD_LL` ou `WH_MOUSE_LL`: linha só dele, que não faz mais nada.

### P-023 · Linhas acordando para sempre sem nada a fazer · resolvido
- **Sintoma:** Explorer parado: 874 despertares por segundo e 3,1% de um núcleo.
- **Causa:** o Cartão de cópia lia 4 vezes por segundo a janela de cópia que o Explorer guarda escondida; a Barra de
  downloads lia a tabela 5 vezes por segundo e vigiava 1 vez por segundo em cada navegador; a prateleira, 1 por segundo.
- **Solução:** dormir até um aviso (evento `Local\lv-convert-progress-changed`, subclasse na janela da cópia, relógio só
  com itens). **Resultado:** 46 despertares por segundo e 1,7%.
- **Como testar:** `python tools/test/parado.py` (tela ligada, ninguém mexendo).

### P-022 · Vidro preso em 60 fps e redesenhando sozinho; cartão parado a 180 quadros/s · resolvido
- **Causa:** a captura da tela (WGC) entrega no máximo 1 quadro a cada 16 ms por padrão (`MinUpdateInterval`); e a janela
  excluída da captura ainda conta como mudança: o cartão se desenhava, a captura avisava, ele se desenhava de novo. Os
  cartões do conversor refaziam 180 quadros iguais por segundo.
- **Solução:** `MinUpdateInterval(1 ms)`; a peça `lv-vidro` compara os pixels atrás do cartão e só avisa se mudaram; o
  `RunLoop` do conversor descansa meio segundo depois da última entrada (acorda na hora).
- **Resultado:** cartões 60 → 179 fps com algo se mexendo atrás; cartão parado: renomear 28,5% → 4,3% de um núcleo, foto no
  Espiar 42,6% → 4,3%, organizar ~35% → 0,8%, Área de transferência 47,9% → 2,3%; o dwm, de 13–20% para ~0.
- **Como testar:** `tools/test/bin/vidro.exe` e `python tools/test/cartao_parado.py`.
- **Correção de um engano:** as fichas diziam que o ritmo do vidro "é o do fundo". Era o teto de 60.

### P-021 · Media Island: painel a ~125 fps e 42–54% de um núcleo · resolvido
- **Causa:** (1) três texturas do brilho do progresso refeitas na CPU 30 vezes por segundo (13,6 ms cada vez); (2) um
  `SetTimer` de 30 ms refazia o cartão inteiro com ele parado; (3) o Taskbar Styler rodava o leitor de XAML a cada mudança
  de largura da bandeja (45% do layout da barra).
- **Solução:** ilha lv.23 (cada textura só quando muda; quadro leve com o cartão parado) e Styler lv.7 (números
  convertidos direto). **Resultado:** abrir e fechar a 169–176 fps, painel aberto ~21% de um núcleo.
- **Como testar:** `python tools/test/ilha.py --log` (com `--perfil`, onde o tempo vai).

### P-020 · Barra escondida: travadas de 0,8 s e queda do Explorer · resolvido
- **Sintoma:** com a barra escondida, a música começar ou acabar prendia a barra ~0,8 s (266 vezes em dois dias de uso). E
  instalar a ilha com a barra escondida derrubava o Explorer (`Windows.UI.Xaml.dll+0x2a2170`).
- **Causa:** com a barra escondida, cada mudança de largura da bandeja chama, de dentro do layout do XAML,
  `TrayUI::VerifySize` → `InvisibleUnhide` → `SlideWindow`. (1) O Autohide animava essa janela invisível. (2) Isso atende
  mensagens no meio do layout; a ilha era tirada da árvore por um `SendMessage`, e o XAML continuava a arrumar um
  elemento já destruído.
- **Solução:** Autohide vsync.4 (janela invisível → a função original); peça `lv-na-linha` (`LvOnWindowThread`): o que
  mexe na barra roda só pelo laço de mensagens dela. Ilha lv.23 e Smooth Motion lv.7.
- **Resultado:** nenhuma travada acima de 30 ms; 9 trocas da ilha com a barra escondida, nenhuma queda (antes, sempre).
- **Como testar:** `python tools/test/ilha.py --troca 9`.
- **Custo:** meus testes derrubaram o Explorer 6 vezes em 21/12 (18:42 a 19:21) até achar a causa.
- **Lição:** nunca mexer na árvore da barra, nem fazer trabalho pesado, dentro de um `SendMessage` de outra linha.

### P-019 · Tela apagada: compositor sem ritmo e medidas falsas · resolvido
- **Sintoma:** medidas de 0 quadros/s ou de milhares, e o dwm a um núcleo inteiro, com o PC parado.
- **Causa:** sem a tela não há vblank. Com uma captura aberta e algo se mexendo (o progresso de uma cópia longa), o
  compositor gira sem esperar: 6.865 quadros/s.
- **Solução:** os cartões de vidro e o conversor fecham a captura quando a tela apaga (`LvGlassWatchScreen`,
  `WatchScreen`) e voltam sozinhos. Cartão do conversor com a tela apagada: 64% + 66% (dwm) → 2% + 3%.
- **Nos testes:** `python tools/test/tela.py` diz se a tela está ligada e há quanto tempo ninguém mexe; `acordar` liga.
- **Lição:** antes de medir, conferir a tela.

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

### P-016 · Flip 3D: o Alt+Tab 3D sumiu depois de instalar · resolvido (21/12)
- **Sintoma:** o dono: "meu Alt+Tab perdeu os cartões 3D". O processo de ferramenta (`windhawk.exe -tool-mod
  "local@alt-tab-flip-3d-vsync"`) não estava rodando. Voltou a acontecer em 21/12, na hora de instalar a vsync.10.
- **Causa:** uma corrida na troca de versão. O processo novo nascia antes de o velho fechar, encontrava a trava
  `windhawk-tool-mod_<id>` ocupada e desistia; o velho terminava de fechar e não sobrava nenhum. O código padrão dos
  mods de ferramenta tem isso; o Flip 3D demora mais para fechar (solta a GPU), então perdia mais vezes.
- **Solução (refeita em 23/12, P-061: esta espera não esperava):** o novo espera o velho por até 10 s (`WaitForSingleObject` na trava). O mesmo no Magic Pointer lv.11,
  Executar lv.7 e Window Motion lv.12; Fundo, Tema, RGB e Smooth Cursor já esperavam. O `verify.sh` confere o processo, e
  o fiscal (regra `processo`) acusa um mod novo sem a espera.
- **Resultado:** sem a espera sumiu; com ela, 4 instalações seguidas e o processo voltou nas 4.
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
