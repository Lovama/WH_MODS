# Fundo animado (lv) (`lv-fundo`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-fundo/lv-fundo.wh.cpp` (323 linhas) · versão 1.0 · roda em `windhawk.exe`
- **O que faz:** A sua foto atrás dos ícones, quase parada: as estrelas cintilam e o centro respira, sem nunca clarear a foto
- **Configurações** (4): `image`, `twinkle`, `breath`, `speed`
- **Ganchos e escutas** (1):
  - 285: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (15 funções): 60 LvHandlerFailed · 87 LvThreadJob · 93 LvThreadStart · 109 LvThread · 124 Role · 128 WriteSettings · 160 ExePath · 167 Stopping · 171 CloseProgram · 181 Watch · 238 KeepAlive · 243 EntryPoint_Hook · 247 IsWindhawkProcess · 257 Wh_ModInit · 290 Wh_ModAfterInit · 314 Wh_ModSettingsChanged · 318 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 218 (Fundo animado — o mod grava, o `lv-fundo) · `docs/TESTES.md`: 496 (Fundo animado (lv) 1.0 (2026-12-15): `lv)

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
  - Cintilar: só o que a estrela passa da vizinhança perde até 35% e volta, × ruído lento (~4–5 s).
  - Núcleo: até 4% mais escuro e de volta onde a galáxia é clara, ciclo de 32 s.
  - Tempo da animação × velocidade; volta a 0 a cada 20 000 s (precisão do float): os efeitos somem e
    voltam em 1,5 s cada, devagar-rápido-devagar (também a entrada ao ligar).
  - **0,13 ms de GPU por quadro** (cena 0,08 · final 0,05). Na tela: 180,0 fps, 0 batidas sem quadro
    novo; CPU ~20% de um núcleo (a cópia pelo WARP). Conferido: 0 pixels mais claros que a foto.
- **Cache dos shaders:** compilar levava ~5 s a cada início (e o teste achava que o programa não ligou).
  Agora `cache\<entrada>-<hash do código>.cso` ao lado do exe; o `build-fundo.sh` roda `--preparar`.
- **Pausa:** coberta (menos de 6% visível somando as janelas opacas por cima; ignora transparentes,
  camadas, cloaked, minimizadas e a barra), sessão bloqueada, tela desligada. Pausado, espera em
  `MsgWaitForMultipleObjectsEx` (0 ms de CPU). Ganchos de `WinEvent` marcam quando reavaliar.
- **Configurações:** imagem, estrelas, núcleo, velocidade (%). O mod grava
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
