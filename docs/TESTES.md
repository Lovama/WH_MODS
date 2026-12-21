# Testes

Log: DbgViewMini (ou **Mostrar Log de saída** no editor do Windhawk).

## island-media-controls-lv (1.0.15-lv.10, Entregas 1 e 2)

Antes: no Windhawk, desative o **Island Media Controls** original. Crie um mod
novo, cole `island-media-controls/island-media-controls-lv.wh.cpp`, compile e
ative. As configurações começam iguais às suas.

| # | Cenário | Esperado |
|---|---|---|
| 1 | Tocar música e pausar/fechar o player até não haver mídia | O espaço ao lado da bandeja fecha suave (~0,3 s); a bandeja desliza para a direita, sem pulo |
| 2 | Voltar a tocar | O espaço abre suave e a ilha aparece quando ele termina de abrir |
| 3 | Clicar na ilha para expandir e fechar o card | O espaço da ilha encolhe junto com a abertura e volta ao fechar; o **relógio fica parado** e só a borda esquerda da pílula desliza |
| 4 | Abrir e fechar o card várias vezes | Movimento liso; assenta sem quicar (elasticidade 20%, ajustável) |
| 5 | Trocar de música | Título e artista trocam com um fade no lugar, **sem deslizar** |
| 6 | Fechar o card devagar sobre um fundo que muda (vídeo tocando atrás) | O vidro mostra o que está atrás ao vivo até sumir, sem recorte de papel de parede nem imagem parada |
| 7 | Reiniciar o explorer com música tocando e sem música | A ilha volta certa nos dois casos |
| 8 | Com música tocando, abrir uma janela nova maximizada (navegador, Explorer) e mostrar a barra | A ilha já está lá, com capa e texto, sem atraso |
| 9 | Abrir e fechar o card várias vezes, com e sem música trocando | Abre na hora, sem engasgo no primeiro quadro; vidro desenhado pela GPU |
| 10 | Passar o mouse na ilha pequena | Ela **não cresce**; um brilho de vidro aparece suave e segue o mouse; some suave ao sair |
| 11 | Tocar algo no YouTube (Opera) e no Spotify ao mesmo tempo e abrir o card | Pílula no canto da capa com os dois ícones; o app controlado tem um anel |
| 12 | Clicar no ícone do outro app | Título, capa e controles passam para esse app; a ilha também |
| 13 | Clicar no ícone do app atual | O app vem para frente (restaurado se minimizado) e o card fecha |
| 14 | Depois de escolher um app, dar play num terceiro | A ilha volta a seguir quem começou a tocar |
| 15 | Card aberto: clicar na capa, depois (reabrindo) no título ou artista | O app que está tocando vem para frente e o card fecha |
| 16 | Abrir o card várias vezes | Abre na hora; no log, `Card open` com `show` bem menor que 50 ms e `overlay WGC reusing` em vez de `CreateForMonitor` |

Mande do log as linhas `Animation:` (FPS e maior intervalo entre quadros),
`popup animation timing`, `Card open:` (tempo do clique) e `Card backdrop:`
(deve dizer "GPU image kept"; se aparecer "frames, average", o vidro caiu no
modo CPU de reserva). A última linha `Animation:` só é escrita quando a
próxima animação começa, então passe o mouse na ilha no final do teste.

Esperado no log: cerca de 180 FPS e maior intervalo de ~5,6 ms.

## explorer-gpu-lv 1.1.1-lv.1 (curvas sem mola)

Instalar como mod novo, desativar **GPU-accelerated explorer.exe list and
grid views** antes de ativar. O fork começa com as configurações padrão do
mod (Windhawk não copia as do original).

| # | Ação | Esperado |
|---|---|---|
| 1 | Passar o mouse pelos arquivos | O destaque acende e apaga devagar no começo e no fim, sem tranco |
| 2 | Setas ↓/↑ uma vez | A seleção sai devagar, acelera e chega devagar |
| 3 | Segurar ↓ | A seleção corre contínua, sem parar a cada linha |
| 4 | Arrastar uma coluna (Detalhes) para outra posição | As colunas deslizam e **param no lugar**, sem passar e voltar |
| 5 | Rolar com a roda, vários cliques seguidos | Igual a antes: contínuo, sem travar entre cliques |
| 6 | Ctrl+roda | Zoom igual a antes |
| 7 | Agrupar/ordenar | Grupos abrem e fecham suaves, sem quique |

## explorer-gpu-lv 1.1.1-lv.4 (tudo de uma vez + tamanhos do Windows + carvão)

Antes: no Windhawk, **desative "Confirm Closing Multiple Tabs in File
Explorer"** (o fork já faz isso). Abra o nosso mod, **Edit**, cole, compile.

| # | Ação | Esperado |
|---|---|---|
| 1 | Passar o mouse pelos arquivos, rápido e devagar | O destaque fica **só em volta do nome**, em roxo, e acompanha o mouse **no mesmo instante**, sem rastro ao sair |
| 2 | Passar o mouse na barra de rolagem | Ela engrossa na hora, sem atraso |
| 3 | Abrir uma pasta (duplo clique) | A página entra vindo 8 px da esquerda com fade (128 ms); os arquivos sobem 6 px em cascata, de cima para baixo; tudo termina em ~¼ s |
| 4 | Voltar (Alt+←) e avançar | Mesma entrada, sem piscar a pasta antiga antes |
| 5 | F5 na mesma pasta | **Nenhuma** animação (só pasta nova anima) |
| 6 | Trocar de aba (Ctrl+Tab e clique) | A aba nova aparece com fade de 128 ms. **Observe se pisca** um quadro cheio antes do fade e me conte |
| 7 | Janela com 2+ abas: clicar no X | O conteúdo desfoca e escurece, o cartão "Fechar N abas?" cresce de 96% com fade |
| 8 | No cartão: mouse nos botões | Realce instantâneo; "Fechar abas" na sua cor de destaque |
| 9 | Esc, ou Enter com o padrão | Cancela; o cartão some suave e a janela continua |
| 10 | Tab/setas e Enter em "Fechar abas" | Anel de foco aparece; Enter fecha a janela |
| 11 | Alt+F4 com o cartão aberto | Nada (não abre um segundo) |
| 12 | Janela com 1 aba: fechar | Fecha direto, sem cartão |
| 13 | Linhas, texto e margens | Texto do mesmo tamanho do painel da esquerda (fonte de 12 px), linhas de 32 px, margem de 10 px, sem listras |
| 14 | Este Computador | Embaixo da barra de cada disco: "X GB livres de Y GB  ·  N% usado" |
| 15 | Fundo carvão em camadas | Abas #080808, endereço e barra de comandos #0B0B0B com linha fina embaixo, painel esquerdo e detalhes #101010, lista #151515. Sem translucidez, sem tom azul |
| 16 | Fade de pasta e de aba | Durante o fade aparece o #151515 da lista, nunca um cinza mais claro |

## modern-run-dialog-ui-lv 7.0.1.0-lv.5 (opaco de verdade, mouse sem atraso, rolagem suave)

| # | Ação | Esperado |
|---|---|---|
| 1 | Win+R sobre uma janela clara | Fundo #151515 100% opaco; nada do que está atrás aparece |
| 2 | Passar o mouse bem rápido por 5 linhas | Cada linha acende no instante em que o ponteiro passa, sem tempo mínimo e sem fade |
| 3 | Rolar o histórico com a roda (devagar e depois rápido) | Os itens deslizam suave, começando a andar no mesmo instante do giro; sem mola, sem passar do ponto; giros seguidos continuam de onde a lista está |
| 4 | Clicar numa linha | A seleção vai direto para ela |
| 5 | Setas ↑/↓ | A seleção ainda desliza suave (só no teclado) |
| 6 | Mouse nos botões | Realce instantâneo |
| 7 | Mover o mouse sobre a caixa | Nenhum brilho seguindo o ponteiro |

## alt-tab-flip-3d-vsync 1.8.0-vsync.5 (janelas minimizadas saem e voltam pela barra de tarefas)

A vsync.4 já foi aprovada (troca para minimizada sem piscada). Novos itens:

| # | Ação | Esperado |
|---|---|---|
| 1 | Win+D, depois segurar Alt+Tab | Cada cartão sai do botão do próprio app na barra (mesmo escondida, sai da borda de baixo, na altura do botão) e cresce até a pilha; nada surge do nada |
| 2 | Win+D, Alt+Tab, escolher app1 | O app1 pousa no lugar; os outros cartões voltam encolhendo para o botão de cada um |
| 3 | Win+D, abrir o Flip 3D e apertar Esc | Todos os cartões voltam para os botões da barra; a área de trabalho fica limpa, sem nada piscando |
| 4 | App1 na frente, app2 minimizado, Alt+Tab para app2 | Continua como na vsync.4: app2 pousa, app1 nunca aparece por cima |
| 5 | Janela "sempre visível" minimizada (ex.: Calculadora com o pino), Alt+Tab para ela | Pousa no lugar e aparece sem piscar nem animação do Windows |
| 6 | Abrir um app novo e minimizá-lo, depois Alt+Tab | O cartão dele também sai do botão certo (no máximo o primeiro sai do meio da barra) |
| 7 | Depois dos testes, minimizar e restaurar pela barra | A animação normal do Windows continua funcionando |

## desktop-marquee-fade-lv 1.0.0-lv.1 (cor de acento)

| # | Ação | Esperado |
|---|---|---|
| 1 | Arrastar uma seleção na área de trabalho | O retângulo é roxo (#680081, o mesmo do Explorer) enquanto arrasta |
| 2 | Soltar o mouse | O fade continua no mesmo roxo; sem troca de cor no instante de soltar |
| 3 | Trocar a cor de acento nas Configurações e arrastar de novo | Já usa a nova cor |
| 4 | Renomear um ícone da área de trabalho (F2) e selecionar o texto | Seleção do texto pode ficar roxa (efeito esperado, mesma cor) |
| 5 | Desativar o mod | O retângulo volta à cor normal do Windows |

## magic-pointer-lv 1.0.5-lv.2 (cartão limpo, sem API, fecha fácil)

| # | Ação | Esperado |
|---|---|---|
| 1 | Selecionar algo | Em cima só as fotos, o + e o X; sem texto de chave de API e sem caixa de pergunta; embaixo a lista (Claude, Gemini, Lens, copiar) |
| 2 | Perguntar ao Gemini, depois clicar com o botão direito no Gemini | A foto entra uma vez só; o clique direito não cola de novo |
| 3 | Perguntar ao Claude | Abre conversa nova no app com a foto, uma vez; o cartão some sozinho |
| 4 | Cartão aberto, apertar Esc | Fecha |
| 5 | Cartão aberto, clicar em qualquer lugar fora dele | Fecha, e o clique ainda vale onde foi feito |
| 6 | Pointer ativo, começar a digitar | Nada acontece no mod (o texto vai para o app) |

## magic-pointer-lv 1.0.5-lv.3 (voo da seleção, opção pisca e fecha)

| # | Ação | Esperado |
|---|---|---|
| 1 | Selecionar uma área grande | A imagem da área encolhe e viaja suave até o quadradinho do cartão, arredondando os cantos ao chegar; sem piscar, sem imagem dupla |
| 2 | Selecionar uma área pequena | Ela cresce até o quadradinho |
| 3 | Clicar no + e selecionar outra área | A nova voa para o segundo quadradinho |
| 4 | Clicar em Copiar imagem / Copiar texto / Lens | O texto da opção pisca em negrito com brilho roxo e o cartão fecha sozinho; nenhuma mensagem escrita |
| 5 | Clicar em Perguntar ao Claude / Gemini | Pisca e abre o app; o cartão some |
| 6 | Ícone do Gemini na lista | Do mesmo tamanho visual do ícone do Claude |

## magic-pointer-lv 1.0.5-lv.4 (só pt-BR/inglês, negrito, cascata, teclado)

| # | Ação | Esperado |
|---|---|---|
| 1 | Abrir o cartão | As opções entram uma após a outra, deslizando um pouco e aparecendo suave |
| 2 | Clicar em Claude, Gemini ou Lens | O texto fica em negrito (sem brilho) e o cartão fecha sozinho |
| 3 | Clicar em Copiar imagem ou Copiar texto | Negrito rápido, o ícone vira um ✓ roxo por ~1,5 s; o cartão continua aberto, sem mensagem |
| 4 | Esc ou clicar fora | O cartão some com um fade curto, descendo levemente |
| 5 | Setas ↑↓ (ou Tab) e Enter | Move o destaque entre as opções e escolhe; 1 a 5 escolhem direto |
| 6 | Configurações do mod | Textos em português; idioma só oferece Auto, English, Português |

## Correções de 2026-12-12

| # | Ação | Esperado |
|---|---|---|
| 1 | Fechar todas as janelas do Explorer e abrir de novo | Painel da esquerda sólido, com os nomes visíveis; nada da área de trabalho aparecendo por trás; barra de status sólida |
| 2 | Explorer ativo e inativo (clicar em outra janela) | Continua sólido nos dois casos, nunca preto vazio |
| 3 | Colar Media Island lv.12 e tocar uma mídia | A ilha fica no espaço vazio à esquerda dos ícones da bandeja, não dentro do dock dos apps |
| 4 | Pausar até a ilha sumir e tocar de novo | Ela volta no mesmo lugar da bandeja |
| 5 | Página de cada mod no Windhawk | Nome curto com (lv), descrição e texto em português |

## context-menu-lv 1.0-lv.1 (substitui o Nilesoft)

| # | Ação | Esperado |
|---|---|---|
| 1 | Clique direito num arquivo no Explorer | Menu grafite com cantos arredondados, abre com fade descendo 6 px; ícones Recortar/Copiar/Renomear/Compartilhar/Excluir numa faixa no topo |
| 2 | Passar o mouse pelos itens | Destaque roxo instantâneo, sem atraso nem rastro |
| 3 | Programas › e Mais opções › | Abrem na hora do hover; WinRAR, 7-Zip, VLC, Git etc. dentro de Programas; Enviar para, Criar atalho etc. em Mais opções; Code e Claude Code no menu principal |
| 4 | Ir na diagonal até um submenu aberto passando por outros itens | O submenu não fecha no caminho |
| 5 | Escolher itens (Abrir, Copiar, Propriedades, um de submenu como Enviar para › Área de trabalho, Novo › Pasta) | A ação acontece normalmente |
| 6 | Shift + clique direito | Menu completo, sem faixa de ícones e sem agrupar |
| 7 | Clique direito no fundo da pasta e na área de trabalho | Menu grafite com Exibir, Classificar, Novo etc.; submenus com marca de seleção |
| 8 | Clique direito na barra de tarefas vazia | Menu grafite abrindo para cima |
| 9 | Esc, clique fora, setas ↑↓→← e Enter | Fecha com fade curto; teclado navega e escolhe |
| 10 | Monitor com outra escala ou perto da borda da tela | Menu no tamanho nativo e sempre dentro da tela |

## context-menu-lv 1.0-lv.12 + lv-convert 1.3 (Converter para + Mais opções… + palco no Explorer)

| # | Ação | Esperado |
|---|---|---|
| 1 | Clique direito numa foto › Converter para | PNG/JPG/BMP/TIFF/ICO/PDF, sem o formato da própria foto, cada um com dica à direita |
| 2 | Escolher PNG | Cartão de vidro no canto inferior direito (fade + 6 px subindo, 140 ms), barra roxa, "Convertido para PNG"; o arquivo novo aparece selecionado na pasta aberta |
| 3 | Clicar no cartão depois de pronto | Abre/seleciona o resultado no Explorer e o cartão some com fade |
| 4 | Selecionar 3 imagens › Converter para | Aparece "Juntar em um PDF · 3 páginas"; gera um PDF com uma página por imagem |
| 5 | PDF › PNG | Uma imagem por página (300 DPI); várias páginas vão para uma pasta com o nome do PDF |
| 6 | PDF › Word (DOCX) | Sem janela do Word; nenhum aviso "o Word vai converter seu PDF" |
| 7 | .docx / .xlsx / .pptx / .html › PDF | PDF gerado pelo Office/Edge, sem janelas aparecendo |
| 8 | Vídeo (.mov/.mkv/.mp4 do ShadowPlay) › MP4 / MP3 | Rápido (vídeo na NVENC, ~8x o tempo real em 1080p); a barra anda de forma contínua |
| 9 | Durante um vídeo longo, clicar no X do cartão | "Cancelando…", depois "Cancelado"; o arquivo pela metade é apagado |
| 10 | Duas conversões ao mesmo tempo | Os cartões empilham, um acima do outro |
| 11 | Mouse em cima do cartão pronto | Ele não some enquanto o mouse estiver em cima; o X tem destaque instantâneo |
| 12 | Converter para › Mais opções… | Janela de vidro no meio da tela (fade + leve crescimento), com Formato, opções do formato e Salvar em; arrastável pelo cabeçalho |
| 13 | Trocar o Formato (ex.: PNG → PDF numa foto) | As linhas mudam (Página aparece) e o cartão muda de altura suavemente |
| 14 | Abrir uma lista | Desliza 4 px com fade; item sob o mouse em roxo na hora; ✓ no escolhido; ↑↓ e Enter funcionam; Esc fecha só a lista |
| 15 | Salvar em › Escolher pasta… | Abre o seletor de pastas; a pasta escolhida vira a opção marcada e o arquivo vai para lá |
| 16 | Foto › PDF, Tamanho até 1280, Página A4 › Converter | PDF A4 deitado com a foto centrada, menor que o original |
| 17 | Vídeo › MP4, Qualidade "Arquivo menor", 720p | Arquivo bem menor, em 1280×720 |
| 18 | Esc ou Cancelar na janela | Fecha sem converter nada |
| 19 | Converter uma foto numa pasta (rápido) | O arquivo decola do ponto do clique e vai ao meio da tela crescendo; a tela esmaece e desfoca de leve; anel roxo gira; ✓ aparece; vira o arquivo novo; volta para onde foi o clique e some; tudo em ~1,5 s, sem cartão |
| 20 | Vários arquivos de uma vez | Todos voam juntos e formam uma pilha com a contagem; voltam juntos |
| 21 | Vídeo longo (>2 s) | Aos 2 s a pilha com o anel desliza para o cartão no canto e a tela volta ao normal; o anel mostra o progresso; no fim o arquivo voa do cartão para a pasta |
| 22 | Mais opções… › Salvar em outra pasta (fechada) | A pilha vai para o lado, a pasta de destino aparece, os arquivos entram nela, a pasta desliza para o cartão "Em <pasta> · clique para mostrar" |
| 23 | Arquivo na área de trabalho | Decola e pousa no ícone exato (a área de trabalho informa a posição) |
| 24 | Fluidez | Movimento sem travadas a 180 Hz, inclusive com um vídeo codificando (`%TEMP%\lv-convert.log`, linha "quadros:") |
| 25 | Duas conversões ao mesmo tempo | Cada uma tem a sua animação; nenhuma trava a outra |
| 26 | Desligar o mod no meio de uma conversão | A animação termina normalmente, o Explorer não fecha |

## context-menu-lv 1.0-lv.13 + explorer-gpu-lv 1.1.1-lv.6 + lv-convert 1.4 (formatos novos, extrair e compactar, pouso exato)

| # | Ação | Esperado |
|---|---|---|
| 1 | Foto › Converter para | Também aparecem HEIC ("metade do tamanho") e, depois de uma linha, Reduzir para 1920 px / 1280 px |
| 2 | Foto › Reduzir para 1280 px | "foto (1280 px).jpg" ao lado, mesmo formato (PNG continua PNG, com transparência) |
| 3 | Foto › HEIC | .heic abre no app Fotos; bem menor que o JPG |
| 4 | PDF escaneado ou com fotos › Compactar PDF | "doc (compacto).pdf" bem menor; se o PDF já for pequeno: "O PDF já está compacto" e nada é gravado |
| 5 | Vídeo › GIF | GIF animado dos primeiros 10 s, 12 quadros/s, até 640 px de largura, repetindo |
| 6 | Clique direito num .zip (ou .7z, .rar) › Extrair aqui | Pasta com o nome do arquivo; se dentro houver uma pasta só, ela fica no lugar, sem pasta dentro de pasta; nomes com acento corretos |
| 7 | Selecionar arquivos e pastas › Compactar em .zip | Um item: "nome.zip"; vários: "<pasta>.zip" ao lado deles; pastas entram inteiras |
| 8 | Num .zip | Só "Extrair aqui" (não oferece compactar o próprio .zip) |
| 9 | Converter/compactar com o Explorer GPU (lv) ligado | Os arquivos decolam dos ícones desenhados pela GPU e o resultado pousa exatamente no ícone novo (antes ia para "Salvo em <pasta>") |
| 10 | Fluidez | 180 fps no log (`%TEMP%\lv-convert.log`, linha "quadros:") também ao extrair e compactar |

## Conexões (2026-12-12): Tema, Espiar com Espaço, ilha, "Novo" exato, Flip 3D sem animação dupla

Mods: lv-theme 1.0.3, space-peek-lv 1.0, context-menu-lv 1.0-lv.14,
explorer-gpu-lv 1.1.1-lv.7, island-media-controls-lv 1.0.15-lv.13,
alt-tab-flip-3d-vsync 1.8.0-vsync.6, window-motion-lv 1.0-lv.6,
desktop-marquee-fade-lv 1.0.0-lv.3, translucent-windows-lv 1.8.2-lv.2,
lv-convert 1.5. Contratos em [CONEXOES.md](CONEXOES.md).

| # | Ação | Esperado |
|---|---|---|
| 1 | Pasta › selecionar uma foto › **Espaço** | Cartão de vidro no meio da tela, foto no tamanho real (até caber), nome e "JPG · L × A · tamanho"; abre na hora, 180 fps no log ("quadros:") |
| 2 | Com o cartão aberto: Espaço / Esc / clicar fora / Enter | Fecha (Espaço, Esc, clique fora) ou abre a foto no app padrão (Enter); o foco volta à pasta |
| 3 | Espaço num PDF, num .txt/.py, num vídeo, numa pasta | Primeira página / começo do texto em fonte mono / miniatura com duração e resolução / ícone com "Pasta · N itens" |
| 4 | Digitar "minha f" para achar "minha foto" | O espaço entra na busca por nome (não espia) |
| 5 | Espaço sem nada selecionado; Ctrl+Espaço | Comportamento normal do Explorer |
| 6 | Área de trabalho › ícone › Espaço | Espia (desligável em Configurações › Na área de trabalho também) |
| 7 | Foto de celular tirada em pé | Aparece em pé (orientação da câmera) |
| 8 | Clique direito › Novo › Pasta (com o Explorer GPU) | O ícone voa e pousa exatamente na pasta nova, que já entra em renomear |
| 9 | Minimizar uma janela, Alt+Tab até ela, soltar | Só a animação do Flip 3D (sem o "inchar" do Window Motion por cima) |
| 10 | Nada tocando › converter um vídeo para GIF | A ilha mostra "Convertendo para GIF", o arquivo e a barra de progresso; ao terminar some (ou volta à música pausada) |
| 11 | Música tocando › converter algo | A ilha continua na música |
| 12 | Roda do mouse sobre a ilha | Volume sobe/desce com o indicador de volume do Windows |
| 13 | Tema (lv) › cor de destaque `#9B5DE5` › Salvar | Menu, Alt+Tab, retângulo de seleção, Explorer GPU e conversor usam o roxo; limpar o campo volta à cor do Windows |
| 14 | Tema › véu 60, desfoque 60 | Menu e cartões do conversor mais transparentes e mais desfocados |
| 15 | Desligar o Tema | Tudo volta ao padrão (a chave `HKCU\Software\Lovama\Tema` some) |
| 16 | `python tools/conflicts.py` | "0 sobreposição(ões) nova(s)" |

## Ferramentas (2026-12-13): context-menu-lv 1.0-lv.15 + lv-convert 1.6 + window-motion-lv 1.0-lv.7

Já conferido por mim (log e quadros salvos, pelo mesmo caminho do Explorer):
cartões a 169–176 fps; duplicados acha os grupos certos e manda para a
Lixeira (restaurável); organizar move por tipo; renomear numera; "quem está
usando" acha o processo que prende o arquivo; limpar dados tira GPS,
câmera, XMP e comentário e mantém a imagem idêntica e a orientação; cortar
sem recodificar (H.264, HEVC + AAC, vídeo girado) e recodificando (MKV,
WebM) dá arquivos que o ffmpeg decodifica sem aviso. Falta o que só se vê
na tela:

| # | Ação | Esperado |
|---|---|---|
| 1 | Clique direito num arquivo | Submenu **Ferramentas** depois de Converter para / Compactar, com "Quem está usando?" |
| 2 | Abrir um .docx no Word › clique direito nele › Ferramentas › Quem está usando? | Cartão no meio da tela com o Word (ícone, nome, PID) e **Fechar**; fechar o Word faz a linha sumir sozinha e aparece "Nenhum programa está usando" |
| 3 | Mesmo cartão: um programa que não fecha em 4 s | O botão vira **Forçar**; um programa de administrador mostra "Precisa de admin" |
| 4 | Selecionar 5 fotos › Ferramentas › Renomear em lote… | Abas Numerar / Substituir / Data; digitar o nome mostra "→ Nome 01.jpg" na hora; Renomear; **Ctrl+Z** na pasta desfaz |
| 5 | Renomear › Data em fotos de celular | "2024-05-12 14.03.22.jpg" pela data da foto; duas no mesmo segundo ganham " (2)" |
| 6 | Renomear para um nome que já existe | A linha fica vermelha com o motivo e o botão não deixa aplicar |
| 7 | Foto de celular com GPS › Ferramentas › Limpar dados da foto | Os arquivos voam (palco a 180 fps) e pousa "foto (sem dados).jpg" ao lado; Propriedades › Detalhes sem GPS nem câmera; a foto continua em pé |
| 8 | Um vídeo › Ferramentas › Cortar vídeo… | Cartão com o quadro grande e a tira de 12 miniaturas (em menos de 1 s); arrastar as alças mostra o quadro daquele instante; arrastar o meio move o trecho |
| 9 | No cartão de corte: ←/→ (Shift = 1 s), Tab, Home/End, **Espaço** | Movem a alça ativa / trocam de alça / tocam o trecho com o botão de pausa no canto |
| 10 | Cortar | Palco + "vídeo (corte).mp4" ao lado; MP4 de celular corta em menos de 1 s (sem recodificar, começa no quadro-chave anterior); MKV/WebM recodifica pela placa |
| 11 | Vídeo de celular gravado em pé | Prévia e tira em pé; o corte continua em pé |
| 12 | Clique direito numa pasta › Ferramentas › Organizar pasta | Categorias com caixas (Imagens, Vídeos, Músicas, Documentos, Compactados, Instaladores), contagem e tamanho; mover cria as pastas e seleciona-as; **Ctrl+Z** desfaz |
| 13 | Fundo de uma pasta (sem item) › Ferramentas | "Organizar esta pasta" e "Achar duplicados aqui" logo depois de Novo |
| 14 | Achar duplicados numa pasta grande (Downloads) | Barra e fase ("Comparando…"); a Media Island mostra "Procurando duplicados" se nada estiver tocando; grupos por espaço desperdiçado, a cópia mais antiga desmarcada |
| 15 | Tentar marcar todas as cópias de um grupo | Não deixa: fica pelo menos uma ("Fica pelo menos uma cópia de cada") |
| 16 | Mover para a Lixeira | As marcadas vão para a Lixeira (dá para restaurar) |
| 17 | Abrir qualquer cartão de ferramenta com o Window Motion ligado | Só a animação do cartão (sem o "inchar" do Window Motion por cima); ao fechar, sem animação de janela |
| 18 | Alt+Tab com um cartão de ferramenta aberto | O cartão aparece como janela; dá para voltar à pasta e depois ao cartão |
| 19 | Configurações do Context Menu › Ferramentas desligado | O submenu some |
| 20 | `python tools/conflicts.py` | "0 sobreposição(ões) nova(s)" |

## Cortar vídeo 2 + GIF do trecho (2026-12-13): lv-convert 1.7

Já conferido por mim (hospedeiro da DLL, log, quadros salvos e ffprobe):
cartão a 174–178 fps; som tocando pelo WASAPI; quadro a quadro; miniatura
do mouse; dividir trecho; girar; recorte com 1:1 e alça; Enter leva ao palco
e ao conversor; trechos juntos/separados, sem som, girado, recorte na GPU e
na CPU, GIF com trecho/recorte/giro, quadro em PNG 1920×1080. Também
corrigido: MP4 e GIF de vídeo de celular em pé saíam deitados. Falta o que
só se vê/ouve:

| # | Ação | Esperado |
|---|---|---|
| 1 | Cortar vídeo… num vídeo com som › **Espaço** | Toca com som, sem atraso entre imagem e som; a agulha branca anda junto; Espaço ou clique no vídeo pausa |
| 2 | Passar o mouse sobre a tira | Uma miniatura com o tempo aparece na hora em cima do ponteiro e some na hora ao sair |
| 3 | Clicar/arrastar na tira (fora das alças) | Só a agulha anda (o trecho não muda) e o quadro grande acompanha |
| 4 | Arrastar a barrinha roxa acima do trecho | O trecho inteiro anda |
| 5 | **,** e **.** | Um quadro para trás / para frente (o tempo no canto do vídeo muda 0,03 s) |
| 6 | **I** e **O** | Início e fim vão para a agulha |
| 7 | **A** com a agulha no meio do trecho, depois arrastar as alças | O trecho se divide; "Trecho 2 de 2"; aparece "Juntar em um arquivo · Um arquivo por trecho" |
| 8 | Cortar com 2 trechos, "Juntar" | Um "(corte).mp4" com os dois trechos em seguida; "Um arquivo por trecho" dá "(corte 1)", "(corte 2)" |
| 9 | Girar (R) | O cartão muda de altura devagar-rápido-devagar; prévia e tira giradas; o arquivo sai girado sem recodificar |
| 10 | Sem som (M) | Prévia muda; o arquivo sai sem a faixa de áudio |
| 11 | Recortar (C): arrastar cantos, lados e o meio; proporções | Escurece fora, linhas dos terços, alças brancas (roxas sob o mouse); 16:9/9:16/1:1/4:3 travam a proporção; o arquivo sai recortado (recodifica) |
| 12 | Salvar quadro (S) | "Salvando o quadro…" e depois "Quadro salvo: nome (quadro 0m12,3s).png" sumindo devagar; o PNG aparece selecionado na pasta aberta |
| 13 | Converter para › GIF com **um** vídeo | Cartão "Criar GIF" (até 30 s, girar/recortar); com vários vídeos, os 10 s de sempre sem cartão |
| 14 | Vídeo de celular em pé › Converter para › MP4 | Sai em pé, sem faixas pretas |

## Conversor: caber em um tamanho, juntar vídeos, marca d'água (2026-12-13): context-menu-lv 1.0-lv.16 + lv-convert 1.7

Já conferido por mim (log, ffprobe, quadros): 25 MB → 23,7 MB e 10 MB →
9,4 MB num vídeo de 99 s; juntar sem recodificar (HEVC) e recodificando
5 vídeos diferentes na GPU (em pé com faixas, silêncio no lugar certo);
marca em JPG e PNG transparente; cartão da marca a 174–177 fps e o fluxo
completo até o arquivo. Falta o que só se vê:

| # | Ação | Esperado |
|---|---|---|
| 1 | Clique direito num .mkv › Converter para | MP4, depois (separados) **Caber em 25 MB** "para e-mail" e **Caber em 10 MB** "para o Discord", depois GIF "escolher o trecho", MP3, M4A |
| 2 | Caber em 10 MB num vídeo de vários minutos | Palco a 180 fps; "nome (10 MB).mp4" com menos de 10 MB, imagem aceitável (resolução menor se preciso) |
| 3 | Selecionar 3 vídeos do celular › Converter para › **Juntar vídeos** | "<primeiro> (juntos).mp4" na ordem dos nomes; vídeos do mesmo celular juntam em segundos (sem recodificar) |
| 4 | Juntar um vídeo em pé com um deitado | Sai no tamanho do primeiro; o outro entra inteiro com faixas pretas, sem esticar |
| 5 | Fotos › Ferramentas › **Marca d'água…** | Cartão com a primeira foto; digitar mostra o texto na prévia na hora; clicar nos 9 quadradinhos muda o lugar |
| 6 | Mudar tamanho, opacidade, branco/preto, borda e cor da borda | A prévia muda no mesmo quadro; "Destaque" usa a cor do Tema |
| 7 | Aplicar com 5 fotos | Palco; "foto (marca).jpg" ao lado de cada uma; a marca igual à prévia; reabrir o cartão lembra o último texto e os ajustes |
| 8 | Só a borda (texto vazio) | "foto (borda).jpg"; sem texto, botão Aplicar só ativo com texto ou borda |

## Renomear › Ajustar e Fotos parecidas (2026-12-13): lv-convert 1.7

Já conferido por mim (hospedeiro da DLL): Ajustar com abc + a-b, Renomear,
"2 renomeados", Desfazer devolve os nomes; Parecidas acha a mesma foto em
outro tamanho e em PNG, deixa de fora telas lisas; 99 fotos em 41 ms;
cartões a 177 fps. Falta o que só se vê:

| # | Ação | Esperado |
|---|---|---|
| 1 | Renomear em lote › **Ajustar** | Letras (Manter, abc, ABC, Abc) e Separador (Manter, a-b, a_b, a b); a lista "antes → depois" muda na hora |
| 2 | Renomear | O cartão fica aberto com "N renomeados · Desfazer volta os nomes", botões **Desfazer** e **Fechar** |
| 3 | Desfazer | Os arquivos voltam aos nomes de antes; "Nomes de volta" no rodapé |
| 4 | Achar duplicados numa pasta de fotos › **Parecidas** (no alto, à direita) | "Olhando N fotos…" com barra; grupos "N fotos parecidas · fica a maior", com resolução e tamanho à direita |
| 5 | Voltar para Idênticos e de novo Parecidas | Cada lista volta como estava, sem procurar de novo |
| 6 | Uma rajada de fotos do celular | As da mesma cena juntas; fotos diferentes não entram no grupo |

## Em uso (lv) 1.0 e "Quem está usando o disco" (2026-12-13): lv-convert 1.7, Context Menu 1.0-lv.17

Já conferido por mim: o cartão do disco acha um processo com arquivo aberto
no E: (alças por um processo ajudante), Fechar → Forçar, 179 fps; o diálogo
"Arquivo em Uso" de verdade no Explorer abre o cartão ao lado e ele fecha
junto (180 fps). Falta o que só dá com um pendrive:

| # | Ação | Esperado |
|---|---|---|
| 1 | Pendrive com um arquivo aberto (ex.: um .txt no Bloco de Notas) › Ejetar (menu do disco) | No lugar do aviso do Windows, "Quem está usando o disco · Pendrive (F:)" com o Bloco de Notas em cima ("Recusou a ejeção · arquivo.txt aberto") |
| 2 | Fechar no Bloco de Notas | Ele pergunta se quer salvar; ao fechar, a linha some; "Já dá para ejetar." |
| 3 | Uma pasta do pendrive aberta | Linha "Explorador de Arquivos" com **Fechar janelas**: fecha só as pastas do pendrive |
| 4 | Ejetar de novo | Sai o "Pode remover o hardware com segurança" normal |
| 5 | O mesmo pelo ícone "Remover hardware com segurança" da bandeja | O mesmo cartão |
| 6 | Clique direito num disco › Ferramentas › **Quem está usando o disco?** | O mesmo cartão, sem ejetar |
| 7 | Apagar um arquivo aberto no Word/Bloco de Notas | Ao lado do "Arquivo em Uso" aparece "Quem está usando" com o programa; Fechar nele e "Tentar Novamente" no diálogo: o cartão some junto |

## Espiar 2: vídeo e som tocando, setas, pacotes (2026-12-13): space-peek-lv 1.1, lv-convert 1.7

Já conferido por mim: no Explorer, Espaço abre em 100 ms, → → ← trocam de
arquivo e a seleção da pasta acompanha (177 fps); vídeo toca, pausa no
clique, a agulha arrastada continua tocando; mp3 com capa, onda e clique
na onda; .zip e .tar.gz com acentos. Falta o que só se vê e se ouve:

| # | Ação | Esperado |
|---|---|---|
| 1 | Espaço num vídeo com som | O cartão já abre do tamanho do vídeo e toca com som; barra embaixo com ⏸, tempo, linha roxa e duração |
| 2 | Clicar no vídeo; clicar de novo | Pausa (botão ▶ redondo no meio); volta a tocar de onde parou |
| 3 | Arrastar a bolinha da barra | O quadro acompanha; ao soltar continua tocando (se tocava) |
| 4 | Espaço numa música | Capa à esquerda, a forma de onda cresce suavemente; a parte tocada fica roxa; clique na onda pula para lá |
| 5 | → e ← | Troca para o arquivo vizinho (ordem da pasta), o cartão muda de tamanho devagar-rápido-devagar, o som do anterior para na hora; "3 de 27" no alto; a seleção na pasta acompanha |
| 6 | Espaço num .zip, .7z ou .rar | Árvore com pastas amarelas e tamanhos à direita; rolagem com a roda; "ZIP · N arquivos, M pastas · 1,5 MB → 4 MB" |
| 7 | Espaço na área de trabalho e setas | Passa pelos ícones da área de trabalho (sem "Este Computador" e Lixeira) |

## Progresso na ilha 1.0 e capa ampliada (2026-12-13): taskbar-progress-lv 1.0, Media Island 1.0.15-lv.14

Já conferido por mim: cópia de 6 GB no Explorer aparece na tabela
("Copiando arquivos", porcentagem, tempo) e some no fim; um navegador de
teste mostra "Baixando · Chrome · 22% · faltam 10 s" na ilha; a capa
ampliada, fora do Explorer, anda a 180 fps. Falta o que só se vê:

| # | Ação | Esperado |
|---|---|---|
| 1 | Sem música tocando, copiar uma pasta grande no Explorer | A ilha mostra "Copiando arquivos" com a barra e "45% · faltam 1 min"; no fim volta ao normal |
| 2 | Baixar um arquivo grande no Opera (ou Chrome/Edge/Firefox) | "Baixando · Opera" com a barra; pausar o download mostra "Pausado · N%" |
| 3 | Com música tocando | A ilha continua na música (cópias e downloads só aparecem sem mídia tocando) |
| 4 | Abrir o cartão da ilha e clicar na capa | A capa sai do lugar e cresce até o meio da tela (devagar-rápido-devagar), com sombra; o cartão fica aberto embaixo |
| 5 | Clicar em qualquer lugar (ou Esc) | A capa volta para o lugar dela no cartão e some |
| 6 | Com a capa grande aberta, clicar na barra de tarefas | Fecham as duas (a capa some na hora) |
| 7 | Clicar no título/artista no cartão | Abre o app que está tocando (o que a capa fazia antes) |

## Miniaturas da barra (lv) 1.2.1-lv.1 (2026-12-13)

Já conferido por mim (fotos a cada ~16 ms): a entrada sobe com fade, o
deslize entre dois botões é suave com o título trocando em fade, a saída
some em ~100 ms, o fundo está em vidro escuro e o Explorer não caiu. O
original (Instant Taskbar Thumbnail Previews) ficou desligado.

| # | Ação | Esperado |
|---|---|---|
| 1 | Parar o ponteiro num botão com janela aberta | Miniatura quase na hora (32 ms), subindo uns 8 px com fade, sem pulo nem mola |
| 2 | Ir de um botão para o vizinho com as miniaturas abertas | O cartão desliza até o outro botão, devagar-rápido-devagar, sem passar do ponto |
| 3 | Passar o ponteiro por cima de uma miniatura | O destaque dela aparece e some na hora, sem fade |
| 4 | Olhar o fundo do cartão | Vidro escuro com o que está atrás desfocado, no tom do Tema (o mesmo do menu de contexto) |
| 5 | App com várias janelas (ex.: 3 do Explorador) | As miniaturas lado a lado, o cartão cresce sem pulo |
| 6 | Desligar "Movimento sem mola" nas configurações | Volta a animação do Windows; "Vidro do Tema" desligado volta o acrílico claro |
| 7 | Mudar o tom no Tema (lv) | A próxima vez que as miniaturas abrem, o fundo já está no tom novo |

## Área de transferência (lv) 1.0 + cartão `clip` (2026-12-13): lv-convert 1.7

Já conferido por mim, no Explorer de verdade: copiar texto, imagem e arquivos
entra no histórico (o repetido só sobe); Win+V abre o cartão 8 px abaixo do
cursor de texto, com o primeiro plano, e o Iniciar não abre; ↓ + Enter colou
o texto numa caixa de texto; a imagem volta como PNG e DIB com as cores
certas; Ctrl+P fixa, Del apaga, Ctrl+Z desfaz; Esc e Win+V de novo fecham e
o foco volta para a janela de antes; com dois `explorer.exe`, só um escuta e
o outro assume quando ele sai, sem apagar nada. 177–178 fps.

| # | Ação | Esperado |
|---|---|---|
| 1 | Copiar um texto num app e apertar Win+V | O cartão de vidro abre logo abaixo do cursor de texto, com o texto no topo e a busca com o cursor piscando; o painel do Windows não aparece |
| 2 | Escolher outro item com ↓ e Enter (ou clicar nele) | O cartão fecha e o item é colado onde você estava |
| 3 | Digitar com o cartão aberto | A lista filtra na hora; Esc limpa a busca, outro Esc fecha |
| 4 | Win+PrtScn ou Win+Shift+S e depois Win+V | A captura aparece como miniatura com o tamanho; colar num app de imagem funciona |
| 5 | Copiar arquivos no Explorador, Win+V numa pasta, escolher o item | Os arquivos são colados (copiados) na pasta |
| 6 | Copiar uma senha do gerenciador de senhas | Não entra no histórico |
| 7 | Alfinete ou Ctrl+P num item; reiniciar o Explorer | O fixado continua no topo; os outros também continuam (só somem quando o Windows reinicia) |
| 8 | Del num item, Ctrl+Z | O item some e volta no mesmo lugar |
| 9 | Clicar fora do cartão | Fecha, sem colar |
| 10 | Win+V num app aberto como administrador | O item vai para a área de transferência, mas o Windows não deixa colar sozinho: Ctrl+V cola |
| 11 | Desligar "Win+V abre o histórico" | O Win+V volta a ser o do Windows; o histórico continua sendo guardado |

## Correções de 2026-12-14 (fiscal das regras e quedas): Media Island 1.0.15-lv.15, Taskbar Smooth Motion 1.0-lv.3, Taskbar Styler 1.11.2-lv.5, Taskbar Instant Reveal 2.2-vsync.2, Magic Pointer 1.0.5-lv.5, Desktop Marquee 1.0.0-lv.4

Antes: religar o Windhawk (estava parado desde 13/12 22:48).

| # | Teste | Esperado |
|---|---|---|
| 1 | Ligar o PC e usar a barra (passar o mouse, clicar na ilha, nos ícones) | Nenhuma tela preta nem laço de quedas; `python tools/saude.py` sem quedas novas |
| 2 | Passar o mouse sobre os ícones da barra e clicar | O ícone cresce e encolhe **no mesmo quadro**, sem mola |
| 3 | Abrir e fechar um app (ícones deslizam) | Deslize devagar-rápido-devagar, sem arrancada |
| 4 | Barra oculta: encostar o mouse embaixo e sair | Sobe e desce devagar-rápido-devagar com fade |
| 5 | Media Island: abrir e fechar o cartão; clicar na barra de progresso | Sem rebote (efeito elástico desligado) |
| 6 | Selecionar ícones na área de trabalho arrastando e soltar | O retângulo some suave, no ritmo do monitor |
| 7 | Magic Pointer: o brilho/estrela ao abrir | Cresce sem passar do tamanho final |
| 8 | Se algo falhar: abrir `%LOCALAPPDATA%\lv-erros.log` | Uma linha por tratador que falhou (o Explorer não cai mais por isso) |

## Magic Pointer (lv) 1.0.6-lv.6 (2026-12-14): mistura com o original 1.0.6

| # | Teste | Esperado |
|---|---|---|
| 1 | Perguntar algo cuja resposta tenha emoji (ex.: "responda com 3 emojis") | Emoji colorido na resposta, texto do tamanho de sempre |
| 2 | Selecionar uma área, digitar algo no cartão e escolher Google Lens | O Lens abre com a imagem e o texto digitado na busca |
| 3 | Clicar com o botão do meio numa página (rolagem automática) e chacoalhar o mouse | A página para de rolar quando o ponteiro aparece |
| 4 | Clicar fora do cartão com ele aberto | O cartão fecha (o que já fazia) |
| 5 | Copiar algo pelo cartão | O ícone de "feito" aparece certo |

## Medidor na barra (2026-12-14): Taskbar Clock Customization 1.8.1 + Styler + clock-meter-click-lv 1.0

| # | Cenário | Esperado |
|---|---|---|
| 1 | Olhar o relógio | À esquerda `CPU x% GPU y%` / `RAM z% t°C`, alinhados à esquerda; à direita a hora e a data, alinhadas à direita; atualiza a cada segundo |
| 2 | Jogo com a GPU a 100% | A bandeja não anda quando os números mudam de largura |
| 3 | Clicar nos números | Gerenciador de Tarefas abre na aba Desempenho |
| 4 | Fechar o Gerenciador e apertar Ctrl+Shift+Esc | Abre em Processos, como antes |
| 5 | Clicar na hora ou na data | Calendário e notificações, como sempre |
| 6 | Clicar nos números com o Gerenciador aberto | Ele só vem para a frente |
| 7 | Comparar GPU e temperatura com o Gerenciador | Valores parecidos |
| 8 | Primeiro clique na barra depois de fechar o Gerenciador | Funciona (nos testes simulados às vezes se perdia, também sem o mod) |

## Vidro compartilhado e Barra de captura 1.2 (2026-12-15): Aviso de vidro, Atalhos ao segurar Win, Cartão de cópia, Barra de captura

Automático (já passou): `python tools/test/mods-novos.py` 19/19 e `--copia` 6/6. O que só se vê na tela:

| # | Cenário | Esperado |
|---|---|---|
| 1 | Win+Shift+S com o Chrome (ou outro app) na frente; mexer o ponteiro | A barra abre, a mira e a lupa acompanham sem tranco (180 Hz, não 30) |
| 2 | Esc na barra | Fecha, e o app que estava na frente volta a ter o foco (dá para digitar nele direto) |
| 3 | Conta-gotas: passar a lupa rápido por cima de cores diferentes | A cor do quadradinho acompanha; o clique copia o hex do pixel |
| 4 | Segurar Win até o cartão de atalhos aparecer e soltar | O Iniciar **não** abre; o cartão fica com o foco |
| 5 | Volume pelo teclado e Shift + roda na barra | O aviso de vidro aparece e some como antes (vidro ao vivo atrás) |
| 6 | Copiar uma pasta grande para o HDD | O cartão de cópia aparece com o vidro, como antes |
| 7 | Depois de usar cada um | `%LOCALAPPDATA%\lv-quadros.log` ganhou uma linha com "trabalho" abaixo de 5,6 ms |

## Desktop Marquee Fade (lv) 1.0.0-lv.5 (2026-12-15): o gancho do mouse numa linha só dele

Automático (já passou): o cursor segue o movimento em 0,1–0,3 ms; um arraste na área de trabalho mostra o fade 2 ms depois de soltar.

| # | Cenário | Esperado |
|---|---|---|
| 1 | Arrastar uma seleção na área de trabalho | O retângulo roxo e o fade ao soltar, como antes |
| 2 | Começar o arraste em cima de um ícone | Move o ícone, sem fade |
| 3 | Logo depois de ligar o PC, mexer o mouse | Sem trancos (se ainda houver, com as Miniaturas desligadas, o culpado é outro: avisar) |
| 4 | Trocar a cor de destaque e arrastar | O retângulo já sai na cor nova |

## Fundo animado (lv) 1.0 (2026-12-15): `lv-fundo` + `lv-fundo.exe`

Automático (já passou): `python tools/test/fundo.py`: 180,0 fps na tela (a foto), 0 batidas sem quadro
novo, ~17% de CPU de um núcleo; coberto, 0 ms de CPU; matar o exe → o mod liga de novo em ~2 s; Aviso de
vidro por cima: 0,60 ms de trabalho por quadro.

| # | Cenário | Esperado |
|---|---|---|
| 1 | Win+D (ou minimizar tudo) e olhar ~1 min | A Via Láctea atrás dos ícones, quase parada: de relance parece a foto; a foto passeia bem devagar, as estrelas perdem brilho e voltam, faixas de sombra passam pela galáxia e o centro clareia e volta (12 s). O céu continua preto, nada pisca; ícones e seleção por cima, normais |
| 2 | Olhar um giro inteiro (60 s) | Sem tranco; o movimento contínuo (180 Hz), sem pular |
| 3 | Abrir uma janela maximizada e voltar | Ao cobrir, para (Gerenciador de Tarefas: 0% de CPU no `lv-fundo.exe`); ao mostrar, continua de onde estava |
| 4 | Jogo em tela cheia | Nenhum custo do fundo enquanto o jogo roda |
| 5 | Windhawk › Fundo animado (lv) › mudar Estrelas, Núcleo, Segundos de uma respiração, Deriva, Ondas ou Velocidade (até 1000%) | Muda em ~0,6 s, devagar-rápido-devagar, sem piscar; 0 desliga aquele efeito |
| 5b | Trocar a Imagem (outro caminho; depois vazio) | Troca na hora; vazio usa o papel de parede do Windows |
| 6 | Reiniciar o Explorer (Gerenciador de Tarefas) | O fundo volta sozinho atrás dos ícones |
| 7 | Bloquear (Win+L) e voltar | Para no bloqueio, volta sem tela preta |
| 8 | Desligar o mod | O fundo some e volta o papel de parede normal |
| 9 | Aviso de volume e Barra de captura com o fundo aparecendo | O vidro mostra a galáxia ao vivo atrás |

## Luzes RGB (lv) 1.0 (2026-12-15): `rgb-lights-lv`

| # | O que fazer | O que deve acontecer |
|---|---|---|
| 1 | Olhar o PC agora (mod já instalado, modo Desligado) | Memórias e RTX apagadas ✔ (dono, 15/12) |
| 2 | Reiniciar o PC | Depois do logon, em poucos segundos, as luzes apagam sozinhas |
| 3 | Windhawk › Luzes RGB (lv) › Modo: Cor fixa, Cor `#FF0000` | Memórias e RTX vermelhas em ~3 s |
| 4 | Modo: Respirar (Devagar, Médio, Rápido) | Acende e apaga devagar; a RTX segue o mesmo ritmo, sem pular |
| 5 | Modo: Arco-íris | As cores passam devagar nas memórias e na RTX |
| 6 | Modo: Escurecido (10%) | A cor bem fraca |
| 7 | Suspender e acordar o PC | O modo escolhido volta |
| 8 | Desligar só "Placa de vídeo" e trocar o modo | Só as memórias mudam |

## Clique no medidor (lv) 1.1 (2026-12-15): o cantinho

| # | O que fazer | O que deve acontecer |
|---|---|---|
| 1 | Clique esquerdo no canto inferior direito da tela (mouse encostado no canto) | Gerenciador na aba Processos |
| 2 | Fechar; clique direito no canto | Aba Desempenho, sem menu |
| 3 | Fechar; clique do meio no canto | Aba Detalhes |
| 4 | Ctrl+Shift+Esc depois de fechar | Abre em Processos, como sempre |
| 5 | Clicar no sino de notificações e nos números do medidor | Continuam como antes |
| 6 | (1.2, 16/12) Reiniciar o Explorer (ou o PC) e repetir 1 e o clique nos números | Os dois funcionam logo depois de a barra voltar (antes o mod ficava de fora) |

## Taskbar Smooth Motion (lv) 1.0-lv.5 (2026-12-15): a queda ao ligar

| # | O que fazer | O que deve acontecer |
|---|---|---|
| 1 | Reiniciar o PC e clicar num ícone da barra logo que ela aparece | O app abre; a barra não pisca nem some ✔ |
| 2 | Passar o mouse sobre os ícones da barra | O ícone cresce um pouco na hora, sem mola |
| 3 | Apertar e segurar um ícone | Ele encolhe enquanto está apertado |

## Context Menu (lv) 1.0-lv.18 e Bolinha suave (lv) 1.0 (2026-12-16)

| # | Cenário | Esperado |
|---|---|---|
| 1 | Clique direito no fundo de uma pasta | "Abrir no Terminal" com a setinha; **sem** "Abrir CMD aqui" e "Abrir PowerShell aqui" |
| 2 | Passar o mouse em "Abrir no Terminal" | Submenu: Prompt de comando, PowerShell 7, Windows PowerShell, linha, Ubuntu (WSL), Git Bash, linha, Developer PowerShell (VS) |
| 3 | Clicar em cada um | Windows Terminal abre na pasta, no perfil certo (Ubuntu em `/mnt/c/...` da pasta; Git Bash na pasta) |
| 4 | Segurar Shift e clicar num deles | Aviso do UAC; aceitando, o terminal abre como administrador **já na pasta** |
| 5 | Clique direito numa pasta, num disco (`C:\`) e no fundo da área de trabalho | O submenu aparece e abre no lugar certo; num arquivo, nada muda |
| 6 | Abrir um programa (a bolinha de "segundo plano" ao lado da seta) | A bolinha gira lisa, com o mesmo desenho e cores de antes |
| 7 | Algo que mostre o ponteiro de "ocupado" (só a bolinha) | Gira liso, igual ao seu |
| 8 | Desligar o mod "Bolinha suave" no Windhawk | Os ponteiros voltam aos originais na hora (a bolinha a 10 quadros/s) |


## Clique no medidor (lv) 1.3 (2026-12-19)

- [ ] Clique direito no cantinho da barra abre Configurações > Tela > Luz noturna.
- [ ] Clique esquerdo (Processos) e do meio (Detalhes) continuam abrindo o Gerenciador.

## Centralizar Novas Janelas (lv) 1.0.1.1-lv.1 (2026-12-19)

- [x] Bloco de Notas, Explorer (Win+E) e Paint abrem maximizados (barra de tarefas à vista, não F11). — automático (tools/test/rede.ps1, 20/12): Explorer e Paint OK (o Paint estava errado e foi corrigido no lv.2); o Bloco de Notas abre como aba numa janela já aberta.
- [ ] Ao restaurar (botão do meio da barra de título), a janela fica centralizada.
- [x] Uma janela que não maximiza (ex.: Executar, Win+R; Propriedades de um arquivo) abre centralizada/como antes. — automático (rede.ps1, 20/12): Executar não maximiza.
- [ ] Calculadora/Configurações (UWP) abrem sem pular; diálogos Salvar como ficam como antes.
- [ ] O jogo (World of Tanks) abre normal.

## Barra de downloads flutuante (taskbar-progress-lv 1.2 + Island lv.19, 2026-12-19)

Reabrir o Opera antes (o mod novo só entra num navegador aberto depois da instalação).
Ensaio sem baixar nada: `python tools/test/ilha-contador.py 3`.

- [ ] Baixar um arquivo grande: uma pílula de vidro aparece acima da barra de tarefas, no canto direito: ícone do Opera, porcentagem, velocidade e "faltam X".
- [ ] Entra e sai com fade e um deslize curto, sem pulo; a porcentagem muda sem piscar.
- [ ] Passar o mouse: clareia na hora; tirar: volta na hora.
- [ ] Clique esquerdo durante o download: abre Downloads com o arquivo selecionado.
- [ ] Ao terminar: ✓ + "Pronto" + nome por ~4 s; clicar nesse tempo abre o arquivo.
- [ ] Clique do meio: a pílula some e só volta no próximo download.
- [ ] Cancelar no meio: some (sem "Pronto").
- [ ] Copiar uma pasta grande no Explorer: ícone do Explorer, porcentagem e tempo.
- [ ] Uma conversão pelo menu (lv-convert) também aparece na pílula.
- [ ] Jogo em tela cheia: a pílula não aparece por cima.
- [ ] A ilha mostra só música (nenhum download nela).

## Explorer GPU (lv) lv.8: pastas do mais novo (2026-12-19)

- [x] Abrir Downloads, Documentos e uma pasta qualquer: o arquivo mais novo em cima (Data de modificação). — automático (rede.ps1, 20/12).
- [x] Ordenar por nome, sair e voltar: volta para o mais novo. — automático (rede.ps1, 20/12).
- [ ] Os ícones da área de trabalho não mudam de lugar; a janela Abrir/Salvar dos programas fica como antes.

## Context Menu (lv) lv.19: Lixeira (2026-12-19)

- [ ] Com itens na Lixeira, botão direito no ícone dela na área de trabalho: "Esvaziar Lixeira" aparece normal (não esmaecido) e funciona.
- [ ] Com a Lixeira vazia: o item continua esmaecido.

## Retângulo de seleção lv.6: atraso (2026-12-19)

- [ ] Arrastar na área de trabalho e soltar: o retângulo fica parado ~0,3 s e depois some com o fade.
- [ ] Soltar e logo clicar numa janela: o retângulo some rápido, sem esperar.

## Window Motion (lv) lv.8: fechar programa travado (2026-12-19)

- [ ] As animações voltaram: abrir, minimizar, maximizar e fechar janelas (estavam paradas desde antes da lv.8).
- [ ] Depois de reiniciar o PC, as animações funcionam logo de cara.

- [ ] Um programa que trava ("Não está respondendo" no título): clicar no X dele fecha o programa em ~0,3 s, sem a pergunta "Aguardar".
- [ ] Minimizar a janela travada: o programa continua aberto.
- [ ] Um programa que volta a responder sozinho: continua aberto.

## Explorer GPU (lv) lv.9: reabrir aba fechada (2026-12-19)

- [x] Fechar uma aba (Ctrl+W ou o X) e apertar Ctrl+Shift+T: a pasta volta numa aba nova, já na frente. — automático (rede.ps1, 20/12): janela fechada → a pasta volta numa aba da janela da frente.
- [ ] Fechar uma janela inteira e, em outra janela do Explorador, Ctrl+Shift+T: as abas dela voltam, uma por vez.
- [ ] Com nada fechado, Ctrl+Shift+T não faz nada.

## Área de transferência (lv) 1.1: prateleira de arquivos (2026-12-19)

- [ ] Arrastar um arquivo de uma pasta até a borda direita da tela: a prateleira abre; soltar guarda o arquivo (ele continua na pasta).
- [ ] Com itens, a abinha com o número fica na borda; o mouse sobre ela abre a prateleira; sair de cima fecha.
- [ ] Arrastar um item da prateleira para outra pasta: o arquivo é movido; Ctrl+Z na pasta desfaz.
- [ ] Clique num item mostra o arquivo na pasta; botão do meio tira da prateleira; o X tira todos.
- [ ] Num jogo em tela cheia a aba não aparece; com uma janela maximizada, aparece.
- [ ] Vidro do painel ao vivo, abrir/fechar deslizando sem pulos.

## Desktop Marquee Fade (lv) lv.8 (2026-12-19)

- [ ] Selecionar ícones na área de trabalho e soltar: o retângulo fica parado e inteiro 300 ms, depois esmaece suave em 150 ms, sem sumir de uma vez.

## Explorer GPU (lv) lv.10: vídeo na miniatura (2026-12-19)

- [x] Pasta com vídeos em ícones médios, grandes ou extra grandes: mouse parado ~0,5 s sobre um vídeo toca uma prévia sem som na miniatura (pulando entre trechos), entrando com um fade curto. — automático (19/12, 20/12 no build novo).
- [ ] Tirar o mouse, clicar, rolar ou digitar: o vídeo some na hora e volta a miniatura.
- [ ] Em Detalhes, Lista, Ícones pequenos, Lado a lado e Conteúdo: nada toca.
- [ ] O vídeo cobre a miniatura certinho (mesmo tamanho e cantos), sem tremer, em 180 Hz.

## Sem molas: Flip 3D vsync.7 e Media Island lv.20 (2026-12-19)

- [ ] Alt+Tab (Flip 3D): passar entre janelas com Tab, roda e setas desliza devagar-rápido-devagar, sem passar do ponto; Tabs seguidos rápidos não travam.
- [ ] Media Island: abrir e fechar o painel, os controles aparecendo, apertar os botões (e play sem mídia), tocar na barra de progresso, o disco ao dar play/pular: tudo sem quicar nem esticar.

## Explorer GPU (lv) 1.2.3-lv.11: original novo + sem molas (2026-12-19)

- [ ] Tudo de antes continua: hover instantâneo, entrada da pasta, fade entre abas, cores, Ctrl+Shift+T, vídeo na miniatura, confirmar ao fechar abas, espaço dos discos, mais novo primeiro.
- [ ] Novidades: em Detalhes, a setinha antes das pastas abre o conteúdo na própria lista; em Lista, as pastas abrem em colunas lado a lado; arrastar com o botão direito pergunta copiar/mover/atalho; Shift+roda rola de lado.
- [ ] Texto da grade do tamanho do Windows (agora pela opção nova "Grid text size", 100 %).
- [ ] Seleção com as setas e o deslize de voltar/avançar (touchpad) andam devagar-rápido-devagar, sem passar do ponto.
## Lote de 20/12: volume por app, Shift + X, aviso de desfazer, quadros, vidro do menu

- [ ] Avisos 1.1: Ctrl + roda sobre o ícone de um app tocando som (Spotify, navegador) muda só o volume dele, com o ícone do app no cartão; num app sem som, o cartão mostra "—".
- [ ] Miniaturas lv.2: app com várias janelas (duas do Paint), passar o mouse no ícone, segurar Shift e clicar no X de uma miniatura: fecham todas desse app. Sem Shift, só aquela. (O mouse simulado não abre as miniaturas: não deu para testar sozinho.)
- [ ] Cartão de cópia 1.2: apagar um arquivo (Delete) mostra "Movido para a Lixeira" com o botão Desfazer por 4 s; o botão traz de volta. Mover (arrastar para outra pasta) e renomear (F2) também mostram o aviso. Shift+Delete não mostra.
- [ ] Explorer GPU lv.16: transições (entrar em pasta, voltar, trocar o modo de exibição) continuam lisas; passar o mouse e clicar durante uma transição responde na hora.
- [ ] Context Menu lv.20: o vidro do menu igual a antes (desfoque ao vivo, tema), abrir, submenu e fechar.
- [ ] Magic Pointer lv.8 (Win+Shift+G): mais liso que antes (~150 quadros/s; 180 travado pede reescrever o desenho).
- [ ] Smooth Scroll 1.1, Smooth Cursor 1.2, Marquee lv.10: iguais a antes (relógio novo, compartilhado).
## Lote 2 de 20/12: 180 fps em tudo, Ripple na GPU, ações por app

- [ ] Explorer GPU lv.17: abrir janela (Win+E) e aba nova (Ctrl+T) aparece sem travadinha; passar o mouse durante uma transição continua respondendo na hora (agora no máximo 1 quadro por ciclo do monitor).
- [ ] Window Motion lv.10: abrir, minimizar, maximizar e fechar janelas iguais a antes (relógio novo).
- [ ] Magic Pointer lv.9 (Win+Shift+G): a onda (Ripple) igual a antes, só mais lisa e nítida (agora na GPU, 180 fps, sem blocos quando o PC está ocupado).
- [ ] Magic Pointer lv.10, ações por app: selecionar algo num terminal → "Explicar este erro" / "Explicar este comando"; no VS Code → "Explicar este código" / "Achar o erro"; no navegador → "Resumir isto" / "Isso é verdade?"; no Excel → "Explicar esta fórmula" / "Escrever uma fórmula"; no WhatsApp/Discord/Outlook → "Sugerir resposta" / "Melhorar este texto"; no Word/Bloco de Notas → "Melhorar este texto" / "Corrigir o português". Clicar escreve o pedido no Claude (ou Gemini, o último usado), sem Enter. Desligar: opção "Ações conforme o app".
- [ ] Flip 3D vsync.9: com duas janelas do Explorador (ou do Chrome) e outros apps abertos, Ctrl+Alt+Tab mostra só as janelas do app da frente; Tab passa entre elas e soltar o Alt troca. Alt+Tab igual a antes. Desligar: opção "Ctrl+Alt+Tab alterna entre as janelas do mesmo app".
- [x] (recusado pelo dono, 20/12: o roxo fica; a opção está desligada) Tema 1.1: a cor de destaque dos mods (lv) (menu, cartões, Explorer GPU) agora é o âmbar da galáxia (#B97946). Trocar a foto do Fundo animado ou o papel de parede muda a cor em ~1 s. Gostou? Senão, desligar "Cor tirada do fundo" no Tema (volta à cor do Windows).
- [ ] Taskbar Smooth Motion lv.6: abrir e fechar um app que não está fixado (Paint) e encostar o mouse na barra: os ícones não tremem mais; o fundo da barra só cresce e encolhe.
- [ ] Context Menu lv.21: Alt+F4 na área de trabalho abre o cartão de vidro Desligar/Reiniciar/Suspender/Bloquear; setas e Enter, mouse, Esc fecha. Conferir o Bloquear (seguro) e, quando quiser, o Desligar.
- [ ] Window Motion lv.11: Win+D com várias janelas abertas: elas deslizam juntas para a borda mais próxima, encolhendo e sumindo; Win+D de novo: voltam pelo mesmo caminho. Bonito? Rápido/lento demais (300 ms)?
- [ ] Glass OSD 1.2: conectar os Galaxy Buds: em até 30 s aparece o aviso de vidro com a bateria (ícone de pilha + barra + número). Abaixo de 15%, vermelho.
- [ ] Taskbar Styler lv.6: passar o mouse nos ícones da bandeja, no relógio, no Iniciar: a dica é de vidro escuro com cantos redondos (bom em cima do papel de parede claro também?). O atraso para aparecer é o do Windows.
## 21/12: atualizar e desligar, disco cheio, GPU quente

- [ ] Context Menu lv.22: quando o Windows Update pedir reinício, Alt+F4 na área de trabalho mostra "Há uma atualização esperando o reinício." e a linha marcada "Instalar a atualização ao desligar ou reiniciar". Desligar com ela marcada instala (como o "Atualizar e desligar"); desmarcada (clique ou A), desliga sem instalar.
- [ ] Glass OSD 1.3, disco: quando um disco ficar abaixo de 10% livre aparece o aviso vermelho "C: N GB livres" (o C: está com 6% hoje: ao ligar só avisa abaixo de 5%). O texto cabe no cartão?
- [ ] Glass OSD 1.3, GPU: num jogo pesado a GPU passando de 80 °C não aparece nada durante o jogo; ao sair, se passou, "GPU chegou a N °C". Fora de jogo, "GPU a N °C" na hora. Padrões nas opções do Avisos (0 desliga).
- [ ] Segurar Win 1.0.2: as seis linhas novas em "Mods (lv)" (Ctrl+Alt+Tab, Alt+F4, Ctrl+Shift+T, Ctrl+Roda num app, Shift+Clique no X, 2 cliques no X) aparecem, nenhuma cortada; as teclas e o texto não se encostam.
- [ ] Desligar (Alt+F4): o cartão não tem X e não sai do lugar arrastando o título; Esc fecha.
- [ ] Desligar (Alt+F4), visual novo: vidro mais transparente, Desligar roxo, outros brancos. Efeitos no monitor inteiro: Bloquear (4) é seguro de testar; Desligar e depois Esc antes de 1 s mostra a tela pulsando e voltando; Suspender fecha e abre como olhos; Desligar de verdade: a tela se contrai para dentro do botão até uma gota roxa e apaga. Fica preto até o Windows assumir, sem a área de trabalho reaparecer?

## 21/12: revisão geral (o que só dá para ver na tela)

- [ ] Media Island lv.23: abrir e fechar o painel com música, com a barra à mostra: liso, e o brilho da barra de progresso igual a antes.
- [ ] Com uma janela maximizada (barra escondida), começar e parar uma música e chamar a barra: aparece na hora, sem travar.
- [ ] Vidros (menu do botão direito, volume, Win segurado, cartão de cópia) com um vídeo tocando atrás: o fundo do vidro anda tão liso quanto o vídeo.
- [ ] Cartões do conversor: arrastar pelo título com um vídeo atrás: o vidro acompanha, sem congelar.
- [ ] Barra de captura 1.3: PrintScreen, passar o mouse e o conta-gotas: liso; gravar em 120 ou 180 fps, se usar.
- [ ] Cartão de cópia 1.3: apagar dois arquivos, um logo depois do outro: o aviso Desfazer some 4 s depois do último.
- [ ] Depois de Win+L e entrar de novo: segurar o Win abre o cartão de atalhos; digitar "v" não abre nada.
- [ ] Rolagem suave 1.1.1: girar a roda bem devagar (ou touchpad) no painel de pastas rola.
