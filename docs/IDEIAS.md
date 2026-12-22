# Ideias de mods (lista de 14/12/2026)

Sugestões para pedir em chats novos ("faça o item N do docs/IDEIAS.md"). Antes de mexer,
a IA pergunta ao dono como ele quer (com opções), segue as regras do `CLAUDE.md` e lê
a ficha do mod em `docs/ai/`. Recusadas pelo dono (não sugerir): copiar texto da imagem,
PDF, mapa de espaço, remover fundo com IA, favoritos no menu, Terminal aqui / copiar conteúdo.

Ao terminar um item, marcar aqui: **(feito em dd/mm)**.

## Barra de tarefas e Island

1. **Medidor do sistema na barra:** Números pequenos ao lado do relógio (ou dentro do Island) com o uso de CPU, GPU e RAM e a temperatura da placa de vídeo, atualizados a cada segundo. **(feito em 14/12)**
    - Feito com o oficial Taskbar Clock Customization + Taskbar Styler (lv) em duas colunas + mod novo `clock-meter-click-lv` (clique nos números → Gerenciador em Desempenho). Ficha: `docs/ai/clock-meter-click-lv.md`.
2. **Microfone no Island:** Um ícone de microfone aparece no Island quando algum app usa o microfone (Discord, jogo). Um clique deixa mudo ou tira o mudo.
3. **Trocar a saída de áudio pelo Island:** Botão direito no Island mostra fones e caixas de som; um clique troca para onde o som vai.
4. **Áreas de trabalho virtuais:** Pontinhos na barra mostram em qual área de trabalho (Win+Ctrl+setas) você está, e a troca desliza a 180 Hz.
5. **Atalhos por segurar Win:** Segurar a tecla Windows mostra um cartão de vidro com os atalhos do Windows e dos mods.
    - O PowerToys tem o Shortcut Guide (desligado no PC do dono): o mod só vale se for no estilo de vidro e com os atalhos dos mods.

## Janelas

6. **Window Motion (lv): corrigir e religar:** O mod existe e está desligado. Anima abrir, fechar, minimizar e maximizar. Achar o que estava errado e religar.
7. **Brilho na janela ativa:** Borda fina na cor de destaque na janela com foco, que passa suave de uma janela para outra.
8. **Modo foco:** Um atalho escurece de leve tudo menos a janela ativa. O mesmo atalho desliga.
9. **Fixar janela no topo:** Atalho que deixa a janela sempre por cima, com um selo discreto.
    - O PowerToys tem o Always On Top (desligado no PC do dono).
10. **Alt+` entre janelas do mesmo app:** Alterna só entre janelas do mesmo app (dois Chrome, dois Explorer). **(feito em 20/12)**
    - Feito no Flip 3D vsync.9 pelo **Ctrl+Alt+Tab** (escolha do dono), opção `sameAppCtrlAltTab`.
    - O PowerToys tem o Alt Window Cycle (desligado no PC do dono).
11. **Snap animado:** Encaixar a janela na borda desliza até o lugar, em vez de pular.

## Explorer e arquivos

12. **Janela de copiar e mover nova:** Cartão de vidro com velocidade e tempo restante no lugar da janela de progresso do Windows; progresso também no Island.
13. **Aviso de desfazer:** Depois de apagar, mover ou renomear, um aviso "Ctrl+Z para desfazer" por 4 s, com botão.
14. **Renomear em lote:** Numerar, trocar texto, data da foto.
    - **Já existe** no conversor (`rename`, botão direito com 2+ arquivos: Numerar, Substituir, Data, Ajustar).
15. **Coluna com o tamanho das pastas:** Calcula o tamanho de cada pasta em segundo plano, sem travar.
    - O oficial `explorer-details-better-file-sizes` faz isso, mas não está instalado (conferido em 21/12). Instalar é com o ok
      do dono; ou fazer no Explorer GPU, que já lê a pasta em segundo plano. Voltou à lista de sugestões em 21/12.
16. **Rolagem suave a 180 Hz:** A roda do mouse no Explorer e em listas antigas desliza suave, sem saltos.
17. **Miniaturas com fade:** As miniaturas de uma pasta surgem com um leve fade, em vez de aparecer de repente.
18. **Hash do arquivo no menu:** Botão direito mostra o SHA-256/MD5 do arquivo, com botão de copiar. **(recusada em 20/12: "não vi utilidade")**

## Ferramentas do conversor

19. **Conta-gotas de cor:** Clique em um ponto da tela e o código da cor é copiado.
    - Vai para dentro do item 34 (barra de captura). O PowerToys tem o Color Picker.
20. **Régua de tela:** Arraste entre dois pontos e vê a distância em pixels.
    - Vai para dentro do item 34 (barra de captura). O PowerToys tem o Measure Tool.
21. **Achar arquivos duplicados:** Acha arquivos iguais e manda as cópias para a Lixeira.
    - **Já existe** no conversor (`dupes`).
22. **Encolher vídeo para um tamanho-alvo:** Caber em 25 MB para o Discord, com a GPU.
    - **Já existe** no conversor ("caber em um tamanho").

## Sistema

23. **Modo jogo:** Com um jogo em tela cheia, os mods pausam animações e capturas de fundo; a GPU fica toda para o jogo.
24. **Avisos de volume e brilho de vidro:** O aviso de volume das teclas vira um cartão de vidro com entrada e saída suaves.
25. **Notificações com vidro:** As notificações do Windows ganham o vidro ao vivo e a entrada EaseInOut.
26. **Aviso de teclado:** Caps Lock ou troca de idioma do teclado mostram um aviso pequeno por 1 s.

## Melhorias dos mods atuais

27. **Thumbnail Previews (lv): corrigir:** Desligado porque deixava o mouse lento ao ligar o PC. Achar o erro e religar (ver o PLANO).
28. **Island: fila e letras:** Próximas músicas e letra sincronizada no cartão, quando o app oferece.
29. **Clipboard: fixar e procurar:** Fixar itens e buscar no histórico.
    - **Já existe** no Clipboard (lv): busca e itens fixados.
30. **Run Dialog: contas e unidades:** No Win+R, "15*3" ou "10 km em milhas" mostra o resultado enquanto digita; Enter copia.
31. **Tema (lv): cor do papel de parede:** A cor de destaque dos mods vem do papel de parede e muda junto com ele. **(feito e recusado em 20/12: o dono prefere o roxo)**
32. **Magic Pointer: atalhos por app:** Ações diferentes do Magic Pointer em cada app. **(feito em 20/12, lv.10)**
33. **Explorer GPU: pastas grandes mais rápidas:** Medir quanto demora para abrir pastas com milhares de arquivos (fotos, Downloads) e achar o gargalo: ler a pasta, ordenar, medir os textos, decodificar miniaturas ou subir para a GPU. Otimizar o maior e mostrar o tempo antes e depois. Só vale se o dono sente lentidão em pastas grandes.

## Pedidos novos do dono (14/12)

34. **Barra de captura (Ctrl+Shift+S):** O atalho de captura de tela vira uma barra de vidro com: recorte retangular, janela, tela inteira, atraso de 3 s, conta-gotas de cor (19), régua (20), gravar a tela em vídeo (H.264 pela GPU, NVENC, com ou sem áudio) e gravar um GIF curto. Salva numa pasta e copia para a área de transferência.
    - Conferir antes qual programa usa hoje o Ctrl+Shift+S no PC (o Windows usa Win+Shift+S). Copiar texto da imagem fica de fora (o Magic Pointer já faz).
35. **Shift + roda do mouse na barra muda o brilho:** Hoje a roda do mouse na barra muda o volume (mod oficial `taskbar-volume-control`, passo 2, fica como está). Com Shift, a roda muda o brilho do monitor em passos de 1% (o dono usa o brilho até ~10%), com o aviso de vidro do item 24.
    - Monitor externo: brilho por DDC/CI (`SetMonitorBrightness`); conferir se o monitor aceita. Provável fork do `taskbar-volume-control`.

## Pedidos novos do dono (19/12)

36. **Volume por app:** Ctrl + roda do mouse sobre o ícone de um app na barra muda o volume só daquele app (sessão de áudio do processo), com o cartão de vidro do Avisos (24).
37. **Apps abrem maximizados:** pronto (`center-new-windows-lv`, 19/12). toda janela nova que pode ser redimensionada abre maximizada (como o botão maximizar, não tela cheia F11); a que não pode só é centralizada. Hoje o oficial `center-new-windows` centraliza; provável fork dele ou opção a mais.
38. **Janelas no lugar:** guardar a posição das janelas quando a tela desliga e devolver quando volta. Só se desligar o Deep Sleep do monitor (LG UltraGear, DisplayPort; desligado em 19/12) não resolver.

39. **Reabrir aba fechada:** Ctrl+Shift+T no Explorer reabre a última aba/pasta fechada (Explorer GPU). Aprovada 19/12. Pronto: Explorer GPU (lv) lv.9 (Ctrl+Shift+T).
40. **Zoom suave das miniaturas:** Ctrl + roda no Explorer cresce e encolhe deslizando a 180 Hz, sem pulos. Aprovada 19/12. Já existia: o Explorer GPU anima o Ctrl+roda (ease-out, escolha do dono para roda e zoom); dono: "Seguir".
41. **Vídeo na miniatura:** mouse parado sobre um vídeo toca alguns segundos sem som na miniatura (GPU). Aprovada 19/12. Pronto: Explorer GPU lv.10 (500 ms, prévia em pulos, ícones médios a extra grandes).
42. **Downloads arrumada:** separa a pasta Downloads em Imagens, Vídeos, Instaladores, Compactados… só movendo (Ctrl+Z desfaz). Aprovada 19/12. Coberta pela ferramenta "Organizar pasta" do lv-convert (o dono: "basta a que existe").
43. **Prateleira de arquivos:** arrastar um arquivo até a borda da tela guarda numa prateleira de vidro; depois arrasta de volta em outra pasta. Aprovada 19/12. Pronto: Área de transferência (lv) 1.1 (borda direita, sempre mover, some ao reiniciar).
45. **Fechar app travado:** dois cliques no X de uma janela "Não está respondendo" fecham o programa na hora. Aprovada 19/12 ("insanamente útil"). Pronto: Window Motion (lv) lv.8, com um clique (o primeiro já é o pedido de fechar).
47. **Mouse sem atraso no jogo:** com jogo em primeiro plano, os ganchos de mouse/teclado de baixo nível dos mods param. Aprovada 19/12, se valer a pena (o dono não quer o jogo travando). **Não feita (19/12): não vale.** Medido com `tools/test/bin/latencia.exe` (SendInput → WM_INPUT, todos os 7 ganchos ligados): mediana 0,13 ms, p99 0,3 ms, pior < 0,7 ms em 3 × 3000 (um pico isolado de 50 ms numa rodada). Desligar os ganchos no jogo pararia atalhos e não daria ganho perceptível (1 quadro = 5,6 ms).
Pedido 19/12: atraso antes do fade do retângulo de seleção da área de trabalho (desktop-marquee-fade); "Esvaziar Lixeira" esmaecido no menu do Context Menu (lv) (o menu nativo vem ativado).

Recusadas em 19/12 (não sugerir de novo): esconder ícones da área de trabalho (44), abaixar o som do jogo fora dele (46, o jogo já faz), brilho por horário, selo de Hz na barra, bloquear Win no jogo (o teclado já tem), resumo da sessão de jogo, atalho para trocar a saída de áudio (usa Win+Ctrl+V), mover janela com o botão do meio, minimizar para a bandeja, pasta recente no Win+E, aviso de queda da internet.

## Pedidos do dono (20/12)

Marcados no widget: 13 (aviso de desfazer), 36 (volume por app) e um novo:
50. **Shift + X fecha todas:** app com várias janelas abertas; segurar Shift e clicar no X da miniatura da barra
    fecha todas as janelas daquele app.
14 (renomear em lote): o dono já tem. Não marcados (não sugerir de novo tão cedo): reabrir pastas depois de
reiniciar, pastas grandes, busca de arquivos e contas no Win+R, colar sem formatação, saída de áudio na ilha,
letra e fila, modo jogo, snap animado, aviso de Caps Lock, notificações com vidro.

## Lote de 20/12 (noite): sugestões novas

51. **Alt + arrastar:** segurar Alt e arrastar de qualquer ponto move a janela (direito redimensiona). Não escolhida.
52. **Win+D mais bonito:** as janelas somem e voltam juntas, num movimento só (Window Motion). **Feito (21/12, Window Motion lv.11).**
53. **Bateria dos aparelhos no Island:** nível ao passar o mouse e aviso abaixo de 15%. **Feito (21/12, Glass OSD 1.2, no aviso de vidro).**
54. **Câmera em uso no Island.** **Recusada (20/12).**
55. **Cronômetro e timer no Island** (pelo Win+R). Não escolhida.
56. **Dicas (tooltips) de vidro na barra:** na hora, no estilo dos cartões. **Feito (21/12, Taskbar Styler lv.6; atraso do Windows).**
57. **Menu Iniciar a 180 fps pela GPU** (o tema é o do Start Menu Styler). **Medido (21/12): já 180 fps; curva espera o dono.**
58. **Desligar/Reiniciar de vidro** (Alt+F4 na área de trabalho). **Feito (20/12, Context Menu lv.21).**
59. **Lupa suave (Win + roda).** Não escolhida.
60. **Lixeira na barra.** Não escolhida.

## Lista de 21/12 (o dono escolheu no formulário)

61. **Desligar de vidro com "Atualizar e desligar":** com atualização esperando, o cartão oferece instalá-la. **Feito (21/12, Context Menu lv.22 + cartão `power`).**
62. **Avisos do sistema:** disco quase cheio e GPU quente no aviso de vidro. **Feito (21/12, Glass OSD 1.3).**
63. **Velocidade da internet no medidor da barra.** **Recusada (21/12: "não").**
64. **Pontos das áreas de trabalho virtuais na barra (item 4).** **Recusada (21/12: "não uso").**

## Noite de 21/12 (depois da revisão geral)

65. **Som quando a partida do World of Tanks vai começar** (pedido do dono). **Feito (21/12, `battle-sound-lv` 1.0).**

Sugeridas, esperando ele escolher (cada uma diz onde entraria):
66. **[FEITO 22/12] Voltar para a partida:** quando o jogo pisca, um cartão de vidro com a contagem até a partida; clicar volta para o jogo.
    Opção de voltar sozinho. (Som da partida)
67. **[FEITO 22/12] Som ao terminar:** um dos mesmos sons quando acaba uma conversão, uma cópia ou um download longo. (Som da partida, lendo
    a tabela da Barra de downloads)
68. **Desligar quando terminar:** no cartão Desligar, "quando o download, a cópia ou a conversão acabar" ou "em 30 min / 1 h",
    com 60 s para cancelar. (lv-convert `power` + Barra de downloads)
69. **[FEITO 22/12] Filtrar digitando:** numa pasta, digitar deixa só os arquivos com aquele texto; Esc volta. Hoje o Windows só pula para o
    primeiro que começa com a letra. (Explorer GPU)
70. **[FEITO 22/12] Colar imagem como arquivo:** com uma imagem copiada, Ctrl+V numa pasta cria o PNG ali; Ctrl+Z desfaz. (Área de
    transferência)
71. **[FEITO 22/12] Cor das pastas:** botão direito → Cor; a pasta aparece naquela cor. (Explorer GPU)
72. **[FEITO 22/12] Desenhar na captura:** seta, texto, marcador e borrão antes de copiar. (Barra de captura)
73. **[RECUSADO 22/12: "já tenho iCAT nvidia para isso"] Comparar duas imagens:** duas fotos selecionadas + Espaço: uma sobre a outra, com uma divisória que se arrasta. Bom para
    ver o que uma conversão perdeu. (Espiar)
74. **Cercas na área de trabalho:** painéis de vidro que agrupam os ícones. Mod novo e grande; só vale com muitos ícones.

## Infraestrutura: feita (C, G, H, I)
Peças compartilhadas (`shared/`), medidor de quadros (`lv-quadros`), fiscal de animação na tela (`animacao.py`) e teste das
conversões (`conversoes.py`).
## Pedidos do dono fora da lista (22/12)
75. **[FEITO 22/12] Noite, tela apagada:** a tela apaga e o PC continua trabalhando. (Noite)
76. **[FEITO 22/12] Noite, volume máximo:** um teto para filmes, com um botão que toca nesse volume. (Noite)

## Sugestões de 22/12 (noite): ele marcou só a 82
O dono perguntou se dá para limitar o brilho da imagem como o volume máximo do Noite.
77. **Teto de brilho:** curva de cor da placa (`SetDeviceGammaRamp`): abaixo do limite nada muda, acima é comprimido. Sem custo por quadro. (Noite)
    - Não medido: até onde o Windows aceita a curva, se o World of Tanks em tela cheia a troca pela dele, e quanto demora para mudar.
    - Descartado: shader dentro do DWM (quebra em atualizações do Windows; um jogo já bloqueou o `dwm_lut`). Filtros da NVIDIA: só em jogos.
78. **Teto de brilho só em cena clara:** mede o brilho médio da tela e aperta a curva; o primeiro instante do clarão passa. (Noite)
79. **Escurecer uma janela só:** para um programa branco demais. (Noite)
80. **Janela em miniatura fixa:** uma janela ao vivo num canto, por cima. (Thumbnail Previews)
81. **Avisar quando outro programa piscar:** o dono escolhe os programas. (Som da partida)
82. **[FEITA 22/12, 2.1] Captura com rolagem:** a página inteira numa imagem. (Barra de captura)
83. **Duas pastas lado a lado:** um atalho abre a segunda na outra metade. (Explorer GPU)

Segunda lista (22/12, "sugerir mais mods antes de começar"); ele escolheu 86, 87, 90 e 91:
84. **Salvar na pasta que está aberta:** nas janelas Abrir e Salvar, um atalho pula para a pasta aberta no Explorador. Roda dentro dos outros
    programas: a mais arriscada da lista.
85. **Nova pasta com os selecionados:** botão direito; Ctrl+Z desfaz. (Context Menu)
86. **[FEITA 22/12, 1.5] Calar um programa pela barra:** Ctrl + clique do meio no ícone. (Avisos de vidro)
87. **[FEITA 22/12, lv.8] Ver quem está fazendo som:** um sinal ao lado do risco. (Taskbar Smooth Motion)
88. **Últimas capturas:** as fotos recentes numa fileira. (Barra de captura)
89. **Colar texto como arquivo:** Ctrl+V numa pasta cria o .txt. (Explorer GPU)
90. **[FEITA 22/12, 1.5] Aviso de programa pesado:** processador alto por minutos, em segundo plano. (Avisos de vidro)
91. **[FEITA 22/12] Quem segura o desligamento:** no cartão Desligar. (lv-convert `power`)
