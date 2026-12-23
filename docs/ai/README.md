# Fichas para a IA

Uma por mod. **Leia a ficha antes de abrir o código**: diz o arquivo, os ganchos, o mapa com linhas, o que mudou em relação ao original e as notas (decisões do dono, armadilhas, como testar). O bloco automático é refeito por `python tools/ficha.py` (o `install.sh` já roda); as notas, fora dele, são escritas à mão e devem ser atualizadas quando algo importante mudar.

| Ficha | Id e versão | O que faz |
|---|---|---|
| [Flip 3D Alt+Tab (lv)](alt-tab-flip-3d-vsync.md) | `alt-tab-flip-3d-vsync` 1.8.0-vsync.13 | Alt+Tab com janelas ao vivo em 3D, travado no vsync do monitor, sem flashes ao trocar de janela |
| [Som da partida (lv)](battle-sound-lv.md) | `battle-sound-lv` 1.2.3 | Um som curto e um cartão para voltar quando a partida do World of Tanks vai começar e você está fora do jogo; e um som ao terminar uma conversão, cópia ou download longo |
| [Barra de captura (lv)](capture-bar-lv.md) | `capture-bar-lv` 2.1.3 | Win+Shift+S abre uma barra de vidro: recorte, janela, tela inteira e um editor na própria tela (setas, formas, caneta, texto, números, desfoque, cores, fixar), atraso de 3 s, conta-gotas, régua, captura com rolagem, gravar vídeo (H.264 pela GPU, com o som do PC) e GIF; salva em Capturas e copia |
| [Centralizar Novas Janelas (lv)](center-new-windows-lv.md) | `center-new-windows-lv` 1.0.1.1-lv.2 | Janelas novas abrem maximizadas quando podem ser maximizadas; as outras abrem centralizadas |
| [Área de transferência (lv)](clipboard-lv.md) | `clipboard-lv` 1.2.2 | Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados |
| [Clique no medidor (lv)](clock-meter-click-lv.md) | `clock-meter-click-lv` 1.3.2 | Clicar nos números de CPU, GPU e RAM ao lado do relógio, ou no cantinho da barra, abre o Gerenciador de Tarefas (clique direito no cantinho: Luz noturna) |
| [Context Menu (lv)](context-menu-lv.md) | `context-menu-lv` 1.0-lv.27 | Menu do botão direito em vidro desfocado ao vivo, desenhado pela GPU no Explorer, na área de trabalho e na barra de tarefas: animações suaves, itens organizados |
| [Cartão de cópia (lv)](copy-card-lv.md) | `copy-card-lv` 1.4.3 | As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho; depois de apagar, mover ou renomear, um aviso de desfazer |
| [Desktop Marquee (lv)](desktop-marquee-fade-lv.md) | `desktop-marquee-fade-lv` 1.0.0-lv.11 | Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar |
| [Explorer GPU (lv)](explorer-gpu-lv.md) | `explorer-gpu-lv` 1.2.3-lv.20 | Explorador de Arquivos desenhado pela GPU: listas fluidas, transições de pasta e aba, cores sólidas em camadas |
| [Avisos de vidro (lv)](glass-osd-lv.md) | `glass-osd-lv` 1.5.1 | Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele), Ctrl + clique do meio (cala só ele) e Shift + roda na barra (brilho, passo de 1%); bateria dos fones sem fio ao conectar e quando acaba; disco quase cheio, GPU quente e programa pesado esquecido |
| [Em uso (lv)](in-use-lv.md) | `in-use-lv` 1.0.1 | Quando o Windows não deixa ejetar um pendrive ou apagar um arquivo, mostra quem está usando e deixa fechar |
| [Miniaturas da barra (lv)](instant-taskbar-thumbnail-previews-lv.md) | `instant-taskbar-thumbnail-previews-lv` 1.2.1-lv.4 | Miniaturas da barra de tarefas sem atraso, com movimento sem mola e vidro do Tema |
| [Media Island (lv)](island-media-controls-lv.md) | `island-media-controls-lv` 1.0.15-lv.27 | Ilha de mídia na barra de tarefas: capa, título e controles, com cartão de vidro ao vivo |
| [Fundo animado (lv)](lv-fundo.md) | `lv-fundo` 1.1.1 | A sua foto atrás dos ícones, viva e devagar: estrelas cintilando, núcleo respirando, nuvens de sombra e gás ondulando, e uma deriva suave |
| [Tema (lv)](lv-theme.md) | `lv-theme` 1.1.2 | Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só |
| [Magic Pointer (lv)](magic-pointer-lv.md) | `magic-pointer-lv` 1.0.6-lv.12 | Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini |
| [Run Dialog (lv)](modern-run-dialog-ui-lv.md) | `modern-run-dialog-ui-lv` 7.0.1.0-lv.10 | Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios |
| [Noite (lv)](night-lv.md) | `night-lv` 1.0.4 | Win+Alt+N: apaga a tela com o PC ligado e trabalhando, e um volume máximo que nenhum filme passa, com um botão para ouvi-lo |
| [Luzes RGB (lv)](rgb-lights-lv.md) | `rgb-lights-lv` 1.0.2 | Apaga as luzes das memórias e da placa de vídeo ao ligar o PC; os modos ficam aqui, sem abrir o OpenRGB |
| [Bolinha suave (lv)](smooth-cursor-lv.md) | `smooth-cursor-lv` 1.2.1 | A bolinha de carregar dos seus ponteiros gira no ritmo do monitor (180 Hz) em vez de 10 quadros por segundo, com o mesmo desenho |
| [Rolagem suave (lv)](smooth-scroll-lv.md) | `smooth-scroll-lv` 1.1.1 | A roda do mouse nas listas antigas (painel de navegação do Explorer, Regedit, Painel de Controle, MMC) rola devagar-rápido-devagar, linha a linha no ritmo do monitor, sem saltos de 3 linhas |
| [Espiar com Espaço (lv)](space-peek-lv.md) | `space-peek-lv` 1.1 | Espaço numa pasta ou na área de trabalho mostra o arquivo selecionado num cartão de vidro, como o Quick Look |
| [Taskbar Instant Reveal (lv)](taskbar-autohide-instant-show-vsync.md) | `taskbar-autohide-instant-show-vsync` 2.2-vsync.6 | Barra de tarefas oculta que aparece na hora, com animação travada no vsync |
| [Barra de downloads (lv)](taskbar-progress-lv.md) | `taskbar-progress-lv` 1.4.1 | Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta |
| [Taskbar Smooth Motion (lv)](taskbar-smooth-motion-lv.md) | `taskbar-smooth-motion-lv` 1.0-lv.10 | Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, e um sinal ao lado do risco mostra quem está fazendo som; tudo pela GPU |
| [Translucent Windows (lv)](translucent-windows-lv.md) | `translucent-windows-lv` 1.8.2-lv.2 | Efeitos translúcidos nativos do Windows 11, com diálogos clássicos limpos e um modo de fundo sólido |
| [Atalhos ao segurar Win (lv)](win-hold-shortcuts-lv.md) | `win-hold-shortcuts-lv` 1.0.5 | Segurar a tecla Windows mostra um cartão de vidro ao vivo com os atalhos do Windows, do Explorador e dos mods; soltando o Win, dá para pesquisar e usar um atalho |
| [Window Motion (lv)](window-motion-lv.md) | `window-motion-lv` 1.0-lv.18 | Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar |
| [Taskbar Styler (lv)](windows-11-taskbar-styler-lv.md) | `windows-11-taskbar-styler-lv` 1.11.2-lv.8 | Temas para a barra de tarefas do Windows 11, com o DockLike ajustado |
| [Conversor e ferramentas](lv-convert.md) | `lv-convert` | conversões, palco, cartões das ferramentas, Espiar, cartão do Win+V |
| [Leitor de .md](lv-leitor.md) | `lv-leitor` | programa à parte: lê .md com temas escuros (ficha toda à mão) |
