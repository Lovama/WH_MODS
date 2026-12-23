# Fundo animado (lv) (`lv-fundo`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-fundo/lv-fundo.wh.cpp` (348 linhas) · versão 1.1.1 · roda em `windhawk.exe`
- **O que faz:** A sua foto atrás dos ícones, viva e devagar: estrelas cintilando, núcleo respirando, nuvens de sombra e gás ondulando, e uma deriva suave
- **Configurações** (7): `image`, `twinkle`, `breath`, `breathSeconds`, `drift`, `waves`, `speed`
- **Ganchos e escutas** (1):
  - 310: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (16 funções): 72 LvToolAlone · 88 LvHandlerFailed · 115 LvThreadJob · 121 LvThreadStart · 137 LvThread · 152 Role · 156 WriteSettings · 191 ExePath · 198 Stopping · 202 CloseProgram · 212 Watch · 269 KeepAlive · 274 EntryPoint_Hook · 278 IsWindhawkProcess · 288 Wh_ModInit · 315 Wh_ModAfterInit · 339 Wh_ModSettingsChanged · 343 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 231 (Fundo animado — o mod grava, o `lv-fundo) · `docs/TESTES-antigos.md`: 499 (Fundo animado (lv) 1.0 (2026-12-15): `lv)

<!-- /auto -->

## Notas

- **Duas peças.** O mod (`mods/lv-fundo/lv-fundo.wh.cpp`, tool mod em `windhawk.exe`, 32 bits, sem
  `@architecture`) só grava as configurações e vigia o programa. O desenho é o `lv-fundo.exe`
  (`fundo/lv-fundo.cpp`, compilado por `tools/build-fundo.sh` para `%LOCALAPPDATA%\Programs\lv-fundo`),
  **fora do Explorer**: um erro no desenho não derruba a área de trabalho nem a barra.
- **Vigia** (`Watch`, numa `LvThread`): adota uma cópia que já roda (janela `LvFundoMsg`), senão liga o
  exe; se ele sai, liga de novo 1 s depois; 5 saídas em 2 min → `LvHandlerFailed` e para de tentar; sem o
  exe, tenta a cada 10 s. Ao desligar o mod: `WM_CLOSE`, 3 s, depois `TerminateProcess`.
- **Atrás dos ícones (24H2+):** o `WorkerW` virou filho do `Progman`, abaixo do `SHELLDLL_DefView`. A
  nossa janela é filha do `Progman` (`WS_CHILD|WS_DISABLED`), posta logo abaixo do `DefView`. No layout
  antigo, filha do `WorkerW` do papel de parede. O `TaskbarCreated` (Explorer reiniciou) e o
  `WM_DESTROY` da janela filha fazem encaixar de novo.
- **O freio de 30 fps e o híbrido** (detalhes e números em `fundo/MEDIDAS.md`): tudo que a NVIDIA
  apresenta de um processo sem o primeiro plano sai a 30 fps (swap chain, DComp, superfícies). O WARP
  (D3D por software) não tem o freio. Por isso: desenha na NVIDIA → cópia para um ciclo de 3 texturas de
  leitura → `Map` do quadro de 2 atrás → `UpdateSubresource` no back buffer de uma swap chain do WARP →
  `Present(1,0)` com o objeto de espera (latência 1). Custa ~0,8 ms de CPU por quadro e 2 quadros de atraso
  (11 ms). Na tela: 180,0 fps, 0 batidas sem quadro novo (3 rodadas).
- **Cena (15/12, a 3ª):** a foto do dono (a Via Láctea, `Pictures\bg_nvd_galaxy.jpg`, 3840×2160)
  quase parada. Ele não gostou do prisma (nem do 1º, "de criança", nem do 2º, estúdio); o código do
  prisma está guardado em `fundo/prisma/lv-fundo-prisma.cpp`. **Regra dele (15/12): nada brilhoso.**
  Usa modo escuro em tudo; recusou a poeira cósmica ("farinha e aveia na tela", granulado, perdeu o
  preto do OLED) e qualquer brilho em volta ("flashbang"). Ficou: estrelas cintilando e núcleo
  respirando, **só tirando luz**: nenhum pixel fica mais claro que a foto, o preto fica 0. Sem bloom,
  sem pontilhado (o pontilhado levantava o preto para 1/255), sem tonemap.
  - A imagem: WIC → textura sRGB com todos os mipmaps (GPU). Cobre o monitor principal, centrada. Sem
    caminho ou se não abrir: o papel de parede do Windows (`SPI_GETDESKWALLPAPER`); falhando, preto.
    4K numa tela 1080p: `psPrep` reduz uma vez (mip 0 com 4 amostras) para a textura `base` no tamanho
    da tela, com `.a` = quanto do pixel é estrela (mais claro que a vizinhança, mip +3). Refeita só
    quando a imagem ou o tamanho mudam.
  - **16/12, "parece imóvel":** só ~4 mil de 2 milhões de pixels mudavam. O dono pediu mais vida e o
    **núcleo clareando** (a única exceção ao "só escurece"), com os segundos ajustáveis. Agora:
  - Núcleo: até +15% (×`breath`) onde a galáxia é clara, ciclo de `breathSeconds` (padrão 12 s, em
    segundos de verdade: a Velocidade não mexe). Fase contada na CPU em double.
  - Cintilar: máscara de estrela mais larga (pega as maiores); perde até 70% e volta, ruído ~4–5 s.
  - Ondas de sombra: 2 oitavas de ruído grande ao longo da faixa, até 10% mais escuro, só na galáxia.
  - Deriva: zoom de 1,5% de folga por lado (×`drift`) e a foto passeia em senos de 310 s e 237 s
    (< 1 px/s). Tempo em double, sem salto
    (volta a 0 em 310×237 s, onde os dois senos fecham).
  - Tempo do cintilar e das ondas × velocidade (até 1000%); volta a 0 a cada 20 000 s com fade de 1,5 s.
  - **Um passo só por quadro** (16/12, a pedido: "deixar mais barata"): o `psScene` lê a foto direto (4
    amostras no mip abaixo; vizinhança no mip +3; a galáxia no +6), com os mipmaps feitos uma vez ao
    abrir, e grava sRGB direto na textura de saída. Antes: `psPrep` + `GenerateMips` a cada quadro com a
    deriva + cena HDR + final = 0,47 ms. Agora **0,21 ms**, com ou sem deriva (quadro igual ao anterior:
    0,34/255 de diferença; sem deriva, alinhado à foto). Na tela 180,0 fps, 0 batidas sem quadro novo.
    No Gerenciador de Tarefas o "3D" parece maior (a placa fica em clock baixo): 0,47 ms davam ~9 pontos.
  - (antes do passo único) Na tela 180,1 fps, 0 batidas sem quadro novo, CPU ~20% de um núcleo.
    Metade dos pixels muda em 3 s (a deriva); o céu escuro sobe ~0,5/255 (zoom + borda do núcleo).
- **Cache dos shaders:** compilar levava ~5 s a cada início (e o teste achava que o programa não ligou).
  Agora `cache\<entrada>-<hash do código>.cso` ao lado do exe; o `build-fundo.sh` roda `--preparar`.
- **Pausa:** coberta (menos de 6% visível somando as janelas opacas por cima; ignora transparentes,
  camadas, cloaked, minimizadas e a barra), sessão bloqueada, tela desligada. Pausado, espera em
  `MsgWaitForMultipleObjectsEx` (0 ms de CPU). Ganchos de `WinEvent` marcam quando reavaliar.
- **Configurações:** imagem, estrelas, núcleo + segundos da respiração, deriva, ondas, velocidade (até 1000%). O mod grava
  `HKCU\Software\Lovama\Fundo` e manda `LvFundoChanged`; o exe muda em 600 ms (`EaseInOut` cúbico); a
  imagem troca na hora. O mod apaga os valores do prisma e da poeira. Texto de `$description` com ": " o Windhawk recusa (o `install.sh` avisa). Contrato em `docs/CONEXOES.md`.
- **Modos do exe:** `--sair`; `--foto a.png [--tempo s] [--tamanho LxA]` (desenho sem janela; tempo negativo = sem efeitos);
  `--preparar` (só o cache dos shaders);
  `--medir` (tempo de GPU); `--visivel` (lista o que cobre; código 3 = coberta). Log em
  `%LOCALAPPDATA%\lv-fundo.log`; linha "fundo" no `lv-quadros.log` ao pausar, sair e a cada 5 min.
- **Como testar:** `python tools/test/fundo.py` (mostra a área de trabalho por ~8 s, grava o marcador e
  devolve as janelas; PC livre). O marcador é o número do quadro em 8 quadrados pretos/brancos. Com o mod
  ligado o teste liga o marcador **na cópia do mod** (valor `Marcador` + `LvFundoChanged`): fechar a cópia
  e abrir outra brigava com o vigia (que religa em 1 s, e a 5ª saída em 2 min o fazia desistir). Sem o
  mod, uma cópia própria com `LVFUNDO_MARCADOR=1`. **Não** usar marcador em tons de cinza: a curva de cor entre o quadro e a gravação
  satura e inventa "paradas de 78 ms".
- **Armadilhas:** o `printf` do mingw lê `%s` largo como texto estreito: compilar com
  `-D__USE_MINGW_ANSI_STDIO=0` (como o `install.sh`). O `tools/verify.sh` diz "NÃO carregou" para tool
  mods (o mesmo com o lv-theme), mas a DLL está no processo `-tool-mod` (conferido pela lista de módulos).
- **Vidro por cima:** o Aviso de vidro sobre o fundo animado: trabalho 0,60 ms por quadro (0,59 sobre o
  fundo parado). O vidro ao vivo segue o fundo.
- **1.1 (22/12): mais vivo sem balançar.** O dono: "parece estático... não quero que seja muito rápido para não me dar tontura". As ondas já andavam
  ~30 px/s; o que faltava era contraste (10%). A foto e as estrelas não saem do lugar (a deriva dele segue em 0). Mudou:
  - Nuvens de sombra: até 60% (eram 10%), tortas por outro ruído, e mudam de forma mais depressa. Ainda só escurecem.
  - Gás: a claridade da vizinhança lida até ~40 px ao lado num campo que muda; as faixas de poeira avançam e recuam. Só escurece; usa a opção Ondas.
  - Respiração: a luz sai do centro e corre até as pontas (meia volta de atraso na borda); o máximo de claridade é o mesmo.
  - Cintilar: até 75% (era 70%), um pouco mais depressa.
  - **Medido** com as configurações dele, dois quadros com 1 s entre eles: pixels que mudam mais de 4/255 0,17% → 2,1%; média 0,11 → 0,45. Nenhum
    pixel preto levantado. GPU 0,21 → 0,38 ms; na tela 180,4 fps, 0 batidas sem quadro novo, CPU 19% de um núcleo.
  - `--tempo` agora conta segundos de verdade (a Velocidade vale). Mais ou menos vida: Nuvens de sombra e gás (%) e Velocidade.
- **1.1.1 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
- **23/12 (programa; P-068):** troca do driver não derruba mais o fundo (tenta de novo até a placa voltar); desligamento cancelado não o fecha; sem foto
  escolhida, acompanha a troca do papel de parede do Windows. Depois: 180,0 fps, 0 perdidos, CPU 19,8% de um núcleo.
