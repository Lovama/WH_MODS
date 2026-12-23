# lv-fundo: medidas do protótipo (15/12/2026)

Protótipo: `fundo/prototipo.cpp` (compilar com o Clang do Windhawk, como o `tools/test/build.sh`,
com `-ld3d11 -ldxgi -ldcomp -ldwmapi -luser32 -lgdi32`). Triângulo girando pelo tempo do quadro e um
quadradinho no centro que muda de cinza a cada quadro (para a gravação da tela ver cada quadro novo).

## Onde a janela fica (Windows 11 26300)

Arranjo novo (24H2+): o `WorkerW` do papel de parede é **filho** do `Progman`, abaixo do
`SHELLDLL_DefView` (os ícones). O `Progman` tem `WS_EX_NOREDIRECTIONBITMAP`. A janela do fundo vira
filha do `Progman` (`WS_CHILD | WS_DISABLED`) e é posta logo abaixo do `DefView`: os ícones por cima e
o papel de parede estático embaixo. Desenho por swap chain de flip ou DirectComposition (GDI não aparece).

## Ritmo sem o primeiro plano (o Claude na frente)

| Caminho | No laço | Na tela (`quadros.exe`) |
|---|---|---|
| Swap chain na NVIDIA (hwnd ou DComp, relógio ou vsync) | 30,0 fps | 30,1 fps, 84 perdidos em 2,8 s |
| Superfície do DirectComposition (`IDCompositionSurface`) na NVIDIA | 29,9 fps | 30,3 fps |
| + `SetGPUThreadPriority(7)`, classe D3DKMT alta/tempo real, processo alto, sem EcoQoS | 30,0 fps | — |
| Swap chain no **WARP** (D3D por software) | 180,0 fps | **180,0 fps, 504 de 504, 0 perdidos** |
| **Híbrido**: desenha na NVIDIA numa textura, copia pela memória, entrega pela swap chain do WARP | **180,1 fps, 0 perdidos** (1920×1080) | não medido: o monitor apagou (300 s ocioso) |

- O relógio do compositor (`DCompositionWaitForCompositorClock`) bate a 180,6 Hz no processo sem
  primeiro plano: **o DWM não limita**. O freio é só no que passa pelo driver da NVIDIA.
- O perfil global da NVIDIA (lido pela NVAPI, sem mudar nada) não tem "Background Application Max
  Frame Rate"; só o limitador global de 180. A causa exata do 30 não foi achada.
- `DwmFlush` volta na hora neste processo (como o `RunLoop` do conversor já tratava).
- Cópia do híbrido: 0,68 ms de CPU por quadro em 1920×1080 (ciclo de 3 texturas de leitura, 2 quadros
  de atraso ≈ 11 ms).
- Isso provavelmente também explica a "armadilha conhecida" do conversor (30 fps fora do primeiro
  plano): não seria o DWM, e sim o mesmo freio. Não medido no Explorer.

## Híbrido em tela cheia (15/12): 180 fps confirmados

`python tools/test/fundo.py` (mostra a área de trabalho, grava o marcador binário do `lv-fundo.exe`,
devolve as janelas), com o PC livre, 3 rodadas:

| Rodada | Na tela | Batidas sem quadro novo | CPU |
|---|---|---|---|
| 3 s | 180,1 fps | 0 | 17,2% de um núcleo |
| 5 s | 180,0 fps | 0 | 16,9% |
| 5 s | 180,0 fps | 0 | 18,4% |

- **Armadilha da medida:** um marcador em tons de cinza não serve. Entre o quadro e a gravação há uma
  curva de cor: o cinza `40 + 6k` subia de ~10 em ~10 e saturava em 255 em 14 dos 32 passos. Esses 14
  quadros pareciam "iguais" e a gravação mostrava "paradas de 78 ms a cada 18 quadros", até numa janela
  em primeiro plano. O marcador certo é binário: o número do quadro (mod 256) em 8 quadrados pretos ou
  brancos (`LVFUNDO_MARCADOR=1`), e a conta compara o salto do número com o tempo.
- O desenho: 1,25 ms de GPU por quadro (`lv-fundo.exe --medir`). Coberto: 0,0 ms de CPU em 3 s.
- Visual 2 (estúdio, 15/12): 1,59 ms de GPU por quadro (o dono não gostou; saiu).
- **A foto (Via Láctea 4K, 15/12):** 0,97 ms de GPU (poeira 0,40 · cena 0,34 · brilho 0,16 · final 0,06).
  Na tela, na cópia do mod (marcador ligado pelo registro): **180,0 fps, 0 batidas sem quadro novo**, a
  gravação perdeu 0, CPU 16,6% de um núcleo. Pior trabalho 18,6 ms numa volta da pausa (1 quadro).
- Sem poeira e sem brilho (o dono pediu, 15/12): 0,13 ms de GPU; na tela 180,0 fps, 0 batidas sem
  quadro novo, CPU 21,6% de um núcleo.
- 16/12 (núcleo clareando, cintilar forte, ondas, deriva): 0,47 ms de GPU; na tela 180,1 fps, 0 batidas
  sem quadro novo, CPU 20,3% de um núcleo.
- 16/12, um passo só (a foto lida direto, sem refazer a reduzida a cada quadro): 0,21 ms de GPU, com ou
  sem deriva; na tela 180,0 fps, 0 batidas sem quadro novo, CPU 21,9% de um núcleo.
- 22/12 (1.1, nuvens fortes, gás, luz correndo): 0,38 ms de GPU; na tela 180,4 fps, 0 batidas sem quadro novo, CPU 19,3% de um
  núcleo. Em 1 s mudam (> 4/255) 2,1% dos pixels; antes, 0,17%.
- Início: compilar os shaders levava ~5 s; com o cache (`cache\*.cso`) a janela aparece em ~10 ms.
- Atrás dos ícones confirmado na foto da tela: ícones por cima, a cena atrás, a barra normal.
- Pesquisa: nenhuma causa documentada para o freio de 30 fps; relatos de jogos em janela presos a 30 no
  24H2, e um projeto (dxmt) que faz o mesmo freio de propósito ("window not in the foreground").
