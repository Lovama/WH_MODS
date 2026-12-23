# Barra de captura (lv) (`capture-bar-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/capture-bar/capture-bar-lv.wh.cpp` (5609 linhas) · versão 2.1.3 · roda em `explorer.exe` · x86-64
- **O que faz:** Win+Shift+S abre uma barra de vidro: recorte, janela, tela inteira e um editor na própria tela (setas, formas, caneta, texto, números, desfoque, cores, fixar), atraso de 3 s, conta-gotas, régua, captura com rolagem, gravar vídeo (H.264 pela GPU, com o som do PC) e GIF; salva em Capturas e copia
- **Configurações** (9): `hotkey`, `winShiftS`, `ctrlShiftS`, `editor`, `audio`, `videoFps`, `gifFps`, `gifMaxSeconds`, `gifMaxWidth`
- **Ganchos e escutas** (1):
  - 5564: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyProc, GetModuleHandleW(nullptr), 0);`
- **Mapa** (179 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/capture-bar/capture-bar-lv.wh.cpp`): 169 LvHandlerFailed · 202 LvThreadStart · 218 LvThread · 434 LvGfxNew · 508 LvThemeValue · 568 LvGlassUse · 623 LvGlassScreen · 636 LvGlassWatchScreen · 666 LvGlassJoinAccess · 682 LvGlassLook · 716 LvGlassProbe · 750 LvGlassDiffers · 933 LvGlassFrame · 1028 LvHdrMonitor · 1199 LvHdrShot · 5574 Wh_ModInit · 5585 Wh_ModUninit · 5607 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Por que existe:** ideia 34 (com 19, conta-gotas, e 20, régua), 14/12. Decisão do dono:
  Win+Shift+S no lugar do atalho do Windows se não der conflito (não deu: o gancho de teclado
  engole o S e toca a tecla vk `E8` para o Win solto não abrir o Iniciar); opção Ctrl+Shift+S
  nas configurações. Salva em Imagens\Capturas e Vídeos\Capturas e sempre copia.
- **Tela:** uma janela do tamanho do monitor (excluída das capturas) com o véu escuro, a mira,
  a seleção e a barra de vidro (desenhados juntos numa superfície; o vidro sai da captura WGC
  ao vivo, como nos outros cartões). O aviso ("pílula") é outra janela, embaixo no meio:
  contagem do atraso, relógio da gravação com ■, e "copiada e salva" (clique abre o arquivo,
  o botão da pasta mostra na pasta). A barra abre sempre em Foto + Recorte; atraso e som
  ficam lembrados enquanto o Explorer roda.
- **Foto:** os pixels saem da captura WGC (a janela da barra não aparece nela), viram PNG
  pelo WIC numa linha à parte ("Captura: salvar"); a área de transferência recebe `CF_DIB` e
  `PNG`. Armadilha: o codificador PNG escolhe 24 bits; com `WritePixels` em 32 as cores saem
  listradas: usar `WriteSource` com um bitmap do WIC (converte).
- **Vídeo:** um dispositivo D3D11 e uma sessão WGC só da gravação (com o ponteiro), para o
  codificador nunca dividir o dispositivo com o vidro. Media Foundation com
  `MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS` + gerenciador DXGI: H.264 pelo NVENC (conferido:
  `nvidia-smi` mostra 1 sessão a ~55 fps), até 60 quadros/s (tela parada não manda quadro; o
  último dura até o próximo). Som: loopback da saída padrão (WASAPI), 16 bits para o AAC,
  com silêncio inserido quando nada toca (senão o som adianta). Só 44,1/48 kHz.
- **GIF:** quadros lidos de volta da GPU (15/s), fila para a linha "Captura: GIF", WIC com
  paleta de 256 cores por quadro e difusão de erro, laço infinito (NETSCAPE2.0), até 20 s e
  960 px de largura.
- **Teste sem teclado:** `PostMessage(FindWindow("CaptureBarLv"), WM_APP+0x801)` abre/fecha
  (e para a gravação); cliques e arrastes por `WM_LBUTTONDOWN/WM_MOUSEMOVE/WM_LBUTTONUP` na mesma
  janela; a barra fica no alto, centralizada. Para ver a barra numa foto, um build de teste sem
  `WDA_EXCLUDEFROMCAPTURE`.
- **Armadilha (1.1, travamento de 14/12 22:09):** o `OnFrame` pega `g_cap.mutex` e depois o
  `ID2D1Multithread`; o conta-gotas e a foto pegavam na ordem inversa. Um quadro chegando
  durante uma leitura travava as duas linhas, com a barra congelada cobrindo a tela (o
  Windows fecha o Explorer como "não respondendo"). Agora a cópia pega as duas na mesma
  ordem e o `Map` vem depois, só com o lock do D2D. Teste: 4000 movimentos no conta-gotas
  com quadros chegando, a janela respondendo sempre (`SendMessageTimeout`).
- **1.2 (14/12, à noite):**
  - **Primeiro plano.** Aberta por atalho sobre outro app, a barra ficava presa a 30 quadros/s:
    o DWM aceita só isso de um processo sem a janela em primeiro plano, e cada movimento do
    ponteiro levava 30 ms no `Commit`. Agora ela pega o primeiro plano ao abrir (como a
    Ferramenta de Captura) e o devolve ao app de antes ao fechar. O `Commit` caiu para 0,14 ms.
    Teste: Bloco de notas na frente → barra → Bloco de notas de volta.
  - Se o Windows recusar o primeiro plano (a trava: só o processo que recebeu a última entrada
    pode tomá-lo), a barra toca a tecla vazia E8 e tenta de novo. Sem isso, falhava às vezes.
  - **Conta-gotas.** Lê a cor sem esperar a GPU: 3 texturas 1×1 em rodízio, e a cor vem da
    cópia de 2 leituras atrás. O clique lê o próprio pixel, esperando. O `GetPixel` da GDI na
    tela custa ~500 ms aqui: não usar.
  - **Descarregar.** O laço da linha da interface sai entre uma mensagem e outra quando o mod
    é descarregado. Antes, uma fila longa (1500 movimentos postados por teste) passava dos 10 s
    de espera do `Wh_ModUninit`, a DLL saía com as janelas vivas e o Explorer caía em
    `PillWndProc` (14/12 23:18, dump completo).
  - **Resolvido de vez em 22/12 (P-047: faltava um `Commit` antes de soltar a GPU):** cada recarga do mod (instalar) deixava o dispositivo D3D vivo, com ~20 linhas do
    driver da NVIDIA e memória junto. Ao soltar tudo, a contagem de referências do dispositivo
    fica em 255. O uso normal não vaza (abrir e fechar mantém a contagem); só instalar muitas
    vezes sem reiniciar o Explorer. O Aviso de vidro, com o mesmo código de vidro, não tem isso.
- **Vidro compartilhado (15/12):** o núcleo de vidro (D3D11/D2D/DComp, captura WGC, `OnFrame`,
  `Ease`, `Present`) vem da peça `shared/lv-vidro.h`, igual nos 4 mods de vidro novos. Corrigir lá
  (`tools/shared.py` copia); o mod só define antes os nomes e `kLvCaptureWithFrame`.
- **2.1 (22/12), monitor em HDR (P-045).** Conteúdo comum já saía exato nos 8 bits da captura; o que passa do branco comum (jogo com
  Auto HDR, vídeo HDR) era cortado por canal e virava branco. Agora, com HDR ligado: foto em ponto flutuante (`LvHdrShot`, 46 ms, num
  dispositivo próprio, pico do recorte) e gravação com `LvHdrMap` por quadro (o pico muda devagar). **Vídeo:** o conversor do Sink
  Writer passava RGB para NV12 em BT.601 e o arquivo não dizia nada; os leitores supõem 709 e as cores fortes mudavam (diferença de
  até 40). `VideoColors` converte na GPU em 709, 16–235, e o arquivo diz isso. Medido (`gravacao.py`): vídeo com diferença de 2 no
  máximo, GIF e foto 0; tela inteira a 59,8 quadros/s (`ritmo_video.py`).
- **2.1, rolagem (ideia 82).** Botão das setas (`Kind::Scroll`), abre em "janela"; recorte também serve. `ScrollLoop` numa linha e num
  dispositivo D3D próprios (`AreaReader`): roda com `SendInput` no meio da área, espera a página parar (3 olhadas iguais), emenda com
  `LvStitch` (`shared/lv-costura.h`), passo de meia altura. Para: fim da página, Esc, ■, o atalho de novo, o mouse do dono mexido, 32000
  px. Sai direto salva e copiada, sem editor. A barra de rolagem da janela aparece repetida na borda: recortar sem ela. Teste:
  `rolagem.py` (Edge de verdade: 120 faixas, nenhuma repetida nem faltando; ~8,4 s para 7200 px).
- **Armadilha (rolagem):** a barra de título muda de cor no primeiro passo; comparar linha igual não basta para saber o que está preso.
  A divisa do cabeçalho é a que melhor explica as linhas (parada acima, andando abaixo).
- **Botão novo na barra:** o `captura.py`, o `rolagem.py`, o `gravacao.py` e o `ritmo_video.py` calculam o clique pela posição do botão.
- **Quadros (15/12):** peça `shared/lv-quadros.h`; cada aparição grava uma linha em
  `%LOCALAPPDATA%\lv-quadros.log` (o `verify.sh` mostra a última).
- **Vazamento, 19/12:** medido de novo com `tools/test/alcas.py --linhas`: 3 reinstalações da Barra de captura
  (e 2 de cada um: Explorer GPU, Área de transferência, Barra de downloads) sem mudar nada: 214 linhas do
  `nvwgf2umx.dll` e ~707 MB privados antes e depois. Provavelmente acabou com a peça `lv-vidro` (15/12).
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
- **1.3 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - **O mouse:** cada mensagem redesenhava a tela inteira (até 551 fps no `lv-quadros.log`). Agora a mensagem só marca
    `RedrawOverlay()` e o laço desenha uma vez por quadro do monitor (`DrawPending`, peça `lv-relogio`). A sombra da barra
    e da pílula (dois desfoques por quadro num bitmap da tela toda) é desenhada uma vez por tamanho (`ShapeShadow`).
  - **Gravação acima de 60 fps** (`videoFps`): a sessão da gravação também parava em 60; agora segue a opção.
  - **Corrida ao parar a gravação:** `g_recCalls` conta a chamada antes de olhar o gravador (o `inFlight` ficava dentro
    dele e podia ser lido depois de apagado).
  - **PrintScreen e Win+Shift+S** passam para o Windows quando não há janela da barra (antes a tecla sumia).
- **2.0 (22/12): o editor na própria tela (ideia 72).** Pedido do dono: "deixar a captura top, com desenhos, círculos, quadrados
  (Formas), mudar cores, tintas, bloco de texto, recrie ela, deixe cheia de funcionalidades".
  - **Fluxo:** a foto (recorte, janela, tela inteira ou a nova **Última área**, `kLast`) abre o editor no mesmo lugar
    (`Act` → `OpenEditor`), em vez de salvar na hora. `editor` desligado, ou Ctrl segurado ao soltar o mouse: como na 1.3.
  - **Ferramentas** (`Tool`): selecionar, seta, linha, retângulo, elipse, caneta, marca-texto, texto, número, desfocar, pixelar,
    destacar área. 10 cores (`kInks`), cor própria (painel com matiz, conta-gotas na foto), 4 espessuras ou a roda, contorno /
    translúcido / cheio. A ferramenta, a cor e a espessura ficam lembradas (`Wh_SetIntValue`, `EdRemember`).
  - **Tudo continua editável até o fim:** cada marca é um `Mark` com os pontos em pixels do monitor; nada toca nos pixels até
    `EdExport`. Desfazer guarda as marcas e a área (`EdState`); roda e setas em seguida contam como um só (`EdPushOnce`).
    A foto guardada é a do monitor inteiro: por isso a borda ainda estica depois.
  - **Saídas** (`Finish`): Enter copia e salva; Ctrl+C só copia; Ctrl+S Salvar como (PNG ou JPG a 95%); Ctrl+F fixa na tela
    (`PinPhoto`, janela `CaptureBarLv.Pin`: arrastar, roda muda o tamanho, botão direito fecha). Esc volta um passo; com algo
    desenhado, só o segundo Esc descarta.
  - **Ordem do desenho:** desfoque e pixelado, depois o escuro do Destacar, depois as marcas.
  - **Descarregar:** a janela "Salvar como" vive numa linha do mod (`g_askThread`): o `Wh_ModUninit` a fecha e espera.
  - **Alt+F4** com a barra aberta destruía a janela dela; agora fecha a barra (`WM_CLOSE`).
  - **Teste:** `python tools/test/editor.py` (37 contas, em segundo plano, com fotos). Medido: 0,9 ms por quadro em 1920×1080.
    Falta ver na tela o caminho inteiro (abrir pelo atalho, vidro ao vivo atrás da barra de ferramentas).
- **2.0.1 (22/12): Esc que chega como tecla comum também fecha.** O Esc é do gancho de teclado (`WM_CB_ESC`); quando o gancho não o vê,
  a tecla chegava à janela e era ignorada, com a barra aberta por cima de tudo. Achado no primeiro teste com teclas de verdade.
  `python tools/test/captura.py` passa inteiro na tela: recorte, retângulo e texto no lugar certo, Enter (arquivo e área de transferência
  iguais), fixar, arrastar, roda, Ctrl ao soltar, Esc.
- **2.1.1 (23/12): a captura com rolagem não perde mais pedaços (P-055).** Se a página demorava a andar, o laço a achava parada e girava a roda outra
  vez: o salto dobrava e linhas parecidas casavam no lugar errado (6 de 11 capturas compridas saíam sem 240 a 480 px). Agora ele espera a página sair do
  lugar (até 0,45 s) antes de dizer que ela parou, cada giro anda 42% da janela (dois juntos ainda têm um pedaço em comum), e a peça `lv-costura`
  recusa um casamento longe do esperado com nota abaixo de 0,82. Custo: 7200 px em ~8,4 s (eram 7,4).
- **2.1.2 (23/12):** a captura tentava pôr a imagem na Área de transferência uma vez só; com outro programa lendo nela naquele instante, a cópia se perdia.
  Agora insiste por até 0,3 s.
- **2.1.3 (23/12):**
  - Trocar o mod com uma foto ou um vídeo sendo salvo derrubaria o Explorer: `KeepSaving` guarda as linhas "Captura: salvar" e o descarregamento as espera (P-062).
  - GIF: a fila de quadros na memória tem teto de 1 GB; cheia, pula o quadro e o anterior dura mais. **Medido por quadro:** 1920×1080 → 960: 55 ms (há 66,7 ms a
    15 quadros/s); 1920 sem reduzir: 362 ms. Com largura maior que ~1000 a gravação corre mais que a escrita e "salvando" demora.
  - A gravação que não consegue começar não deixa mais um arquivo vazio na pasta.
