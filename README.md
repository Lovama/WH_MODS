# WH_MODS

Mods do [Windhawk](https://windhawk.net) para o Windows 11, por
[Lovama](https://github.com/Lovama). Alguns são versões próprias de mods da
comunidade (cada página credita o original); outros são novos.

**Princípios.** Tudo desenhado pela GPU e preso ao vsync (180 Hz numa RTX
3060), na qualidade máxima. Movimentos suaves, sem molas, e hover
instantâneo. Tamanhos de texto e linhas iguais aos do Windows.

**Quer instalar no seu PC?** Veja o [INSTALAR.md](INSTALAR.md) ou baixe o
[INSTALAR.html](INSTALAR.html), com botões que copiam cada mod.

## Mods

| Mod | O que faz | Base |
|---|---|---|
| [Context Menu](mods/context-menu/context-menu-lv.wh.cpp) | Menu do botão direito em vidro ao vivo, organizado, com Converter para, Extrair, Compactar, Ferramentas e Abrir CMD/PowerShell aqui | próprio |
| [Bolinha suave](mods/smooth-cursor/smooth-cursor-lv.wh.cpp) | A bolinha de carregar do seu esquema de ponteiros gira a 180 Hz, com o mesmo desenho | próprio |
| [Explorer GPU](mods/explorer-gpu/explorer-gpu-lv.wh.cpp) | Explorador desenhado pela GPU: listas fluidas, transições de pasta e aba | GPU Accelerated Explorer View (DarkionAvey) + Confirm Closing Multiple Explorer Tabs (Kitsune) |
| [Flip 3D Alt+Tab](mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp) | Alt+Tab 3D com janelas ao vivo, no vsync | Alt+Tab Flip 3D (caliberda) |
| [Media Island](mods/island-media-controls/island-media-controls-lv.wh.cpp) | Ilha de mídia na barra de tarefas com cartão de vidro; clicar na capa amplia | Island Media Controls (usho) |
| [Run Dialog](mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp) | Executar (Win+R) moderno, pela GPU | Modern Run Dialog UI (caotu2005) |
| [Magic Pointer](mods/magic-pointer/magic-pointer-lv.wh.cpp) | Selecione algo na tela e mande para o Claude ou o Gemini | Magic Pointer (Rono) |
| [Desktop Marquee](mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp) | Retângulo de seleção na cor de destaque, com fade | Desktop Marquee Fade (angel_lov) |
| [Translucent Windows](mods/translucent-windows/translucent-windows-lv.wh.cpp) | Efeitos translúcidos nativos, diálogos clássicos limpos | Translucent Windows (Undisputed00x) |
| [Taskbar Styler](mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp) | Temas da barra de tarefas, DockLike ajustado | Windows 11 Taskbar Styler (m417z) |
| [Taskbar Instant Reveal](mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp) | Barra oculta que aparece na hora | Taskbar Auto-Hide Instant Show (Bo0ii) |
| [Miniaturas da barra](mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp) | Miniaturas sem atraso, entrada e deslize sem mola, destaque instantâneo, fundo em vidro do Tema | Instant Taskbar Thumbnail Previews (Alchemy) |
| [Taskbar Smooth Motion](mods/taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp) | Ícones da barra deslizam ao abrir e fechar apps | próprio |
| [Window Motion](mods/window-motion/window-motion-lv.wh.cpp) | Animações de janela pela GPU | próprio |
| [Espiar com Espaço](mods/space-peek/space-peek-lv.wh.cpp) | Espaço numa pasta mostra o arquivo num cartão de vidro, como o Quick Look: vídeo e música tocando, o que tem dentro de um .zip, setas para o vizinho | próprio |
| [Em uso](mods/in-use/in-use-lv.wh.cpp) | Pendrive que não ejeta ou "Arquivo em Uso": mostra quem está usando e deixa fechar | próprio |
| [Área de transferência](mods/clipboard/clipboard-lv.wh.cpp) | Win+V abre o histórico num cartão de vidro perto do cursor de texto: busca, imagens, arquivos, itens fixados; prateleira de arquivos na borda direita | próprio |
| [Barra de downloads](mods/taskbar-progress/taskbar-progress-lv.wh.cpp) | Downloads, cópias do Explorer e conversões numa pílula de vidro acima da barra de tarefas, com porcentagem, velocidade e tempo que falta | próprio |
| [Tema](mods/lv-theme/lv-theme.wh.cpp) | Uma cor de destaque e um vidro para todos os mods | próprio |
| [Fundo animado](mods/lv-fundo/lv-fundo.wh.cpp) | A sua foto atrás dos ícones, viva e devagar (estrelas cintilando, núcleo respirando, ondas de sombra, deriva suave); a 180 Hz, num programa à parte ([fundo/](fundo)), e parado quando a área de trabalho está coberta | próprio |
| [Luzes RGB](mods/rgb-lights/rgb-lights-lv.wh.cpp) | Apaga as luzes das memórias e da placa de vídeo ao ligar o PC; Cor fixa, Respirar, Arco-íris e Escurecido nas configurações, pelo motor do OpenRGB escondido | próprio |
| [Centralizar Novas Janelas (lv)](mods/center-new-windows/center-new-windows-lv.wh.cpp) | Janelas novas que podem ser maximizadas abrem maximizadas (não F11); as outras abrem centralizadas | fork de center-new-windows (DanIsOnGit) |
| [Clique no medidor](mods/clock-meter-click/clock-meter-click-lv.wh.cpp) | Os números de CPU, GPU e RAM ao lado do relógio (do Taskbar Clock Customization) abrem o Gerenciador de Tarefas na aba Desempenho; o cantinho da barra também (esquerdo Processos, meio Detalhes; direito abre a Luz noturna) | próprio |
| [Barra de captura](mods/capture-bar/capture-bar-lv.wh.cpp) | Win+Shift+S abre uma barra de vidro: recorte, janela, tela inteira e um editor na própria tela (setas, formas, caneta, texto, números, desfoque, cores, fixar na tela), atraso, conta-gotas, régua, gravar vídeo pela GPU e GIF | próprio |
| [Cartão de cópia](mods/copy-card/copy-card-lv.wh.cpp) | As cópias do Explorador num cartão de vidro (velocidade, tempo, pausar, cancelar) e um aviso de Desfazer depois de apagar, mover ou renomear | próprio |
| [Avisos de vidro](mods/glass-osd/glass-osd-lv.wh.cpp) | Volume, volume por app e brilho num cartão de vidro; bateria dos fones, disco quase cheio e GPU quente | próprio |
| [Atalhos ao segurar Win](mods/win-hold-shortcuts/win-hold-shortcuts-lv.wh.cpp) | Segurar a tecla Windows mostra um cartão com os atalhos do Windows, do Explorador e dos mods, com busca | próprio |
| [Rolagem suave](mods/smooth-scroll/smooth-scroll-lv.wh.cpp) | A roda do mouse desliza nas listas antigas (painel de navegação, Regedit, MMC), sem saltos | próprio |
| [Noite](mods/night/night-lv.wh.cpp) | Win+Alt+N: apaga a tela com o PC ligado e trabalhando (preto e brilho zero; mexer no mouse acende), e um volume máximo para filmes, com um botão que toca nesse volume | próprio |
| [Som da partida](mods/battle-sound/battle-sound-lv.wh.cpp) | Um som curto quando a partida do World of Tanks vai começar e você está fora do jogo: 8 sons ou o seu arquivo; um cartão com a contagem que leva de volta ao jogo; e um som quando uma conversão, cópia ou download longo termina | próprio |

O [lv-convert](converter/lv-convert.cpp) é o conversor por trás do Context
Menu. Imagens, PDF e áudio são convertidos no processador; vídeo é
decodificado na NVDEC e codificado na NVENC. Extrair e compactar usam o
`tar.exe` do Windows. A animação roda dentro do Explorer (`lv-stage.dll`) e
pousa no ícone exato. Ele também desenha o cartão do Espiar com Espaço e as
**Ferramentas** do menu ([converter/tools](converter/tools)): Quem está
usando?, Renomear em lote, Limpar dados da foto, Cortar vídeo (sem
recodificar quando dá), Organizar pasta e Achar duplicados. Nada é apagado
sem volta: Ctrl+Z na pasta, Lixeira ou uma cópia nova ao lado.

Os mods se conectam por contratos pequenos (tema, posição dos ícones,
progresso na Barra de downloads, uma animação só, jogos em tela cheia),
descritos em [docs/CONEXOES.md](docs/CONEXOES.md).

## Estrutura

```
mods/        um mod por pasta (<mod>/<id>.wh.cpp)
converter/   lv-convert.cpp (gera lv-convert.exe e lv-stage.dll) e tools/ (as ferramentas do menu)
upstream/    os originais em que as versões próprias se basearam, para comparar
shared/      peças de código iguais em vários mods (vidro ao vivo, relógio de quadros...)
tools/       check.sh, install.sh, build-converter.sh, conflicts.py, upstream-check.py; test/ (as ferramentas de teste)
docs/        CONEXOES.md (os contratos entre mods), ai/ (uma ficha por mod), PROBLEMAS.md, HISTORICO.md
INSTALAR.md  como instalar em outro PC (INSTALAR.html: o mesmo, com botões; mod novo entra na lista dele)
```

## Compilar e instalar

Precisa do Windhawk instalado (usa o compilador dele) e de um shell com
privilégios de administrador (Git Bash).

```bash
tools/check.sh mods/context-menu/context-menu-lv.wh.cpp    # YAML + compilação
tools/install.sh mods/context-menu/context-menu-lv.wh.cpp  # compila e instala no Windhawk
tools/build-converter.sh                                   # lv-convert.exe + lv-stage.dll
```

O `install.sh` faz o mesmo que o editor do Windhawk (inclusive gravar os
valores padrão das configurações de um mod novo) e o mod recarrega sozinho.

```bash
python tools/conflicts.py        # dois mods interceptando a mesma função?
python tools/upstream-check.py   # os originais têm versão nova?
```
Antes de instalar, exporte a chave do mod para `backups/` (pasta local, fora
do Git): `reg export "HKLM\SOFTWARE\Windhawk\Engine\Mods\local@<id>" backups/<id>-<data>.reg`.
Para voltar atrás, desative o mod no Windhawk (e reative o original, se houver).

## Convenções

- ID próprio (`<nome>-lv`), versão `<original>-lv.N`.
- Página e descrição em português; configurações em pt-BR e inglês.
- `@author Lovama`. O crédito ao original fica numa linha no fim da página.
