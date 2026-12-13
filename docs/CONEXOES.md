# Conexões entre os mods

Os mods conversam por contratos pequenos e públicos: uma chave do registro,
uma mensagem registrada, uma memória compartilhada com nome ou uma
propriedade de janela. Cada lado funciona sozinho; o contrato só acrescenta.
Se um lado não estiver instalado, o outro faz o que sempre fez.

`python tools/conflicts.py` avisa quando dois mods interceptam a mesma função
no mesmo processo sem um acordo já conferido (e sai com erro).

## Tema único — `Tema (lv)`

Quem grava: o mod **Tema (lv)** (`lv-theme`), num processo próprio do
Windhawk, enquanto está ligado. Desligado, a chave some e cada mod volta ao
padrão dele.

`HKCU\Software\Lovama\Tema`, valores DWORD:

| Valor | Conteúdo | Sem ele |
|---|---|---|
| `Accent` | cor de destaque `0xRRGGBB` | a cor de destaque do Windows |
| `GlassTint` | tinta do vidro `0xRRGGBB` | `0x161616` |
| `GlassVeil` | opacidade do véu, 0–100 | 74 |
| `GlassBlur` | desfoque (sigma em DIPs), 0–120 | 40 |

Depois de cada mudança, um broadcast da mensagem registrada
`LvThemeChanged` (`RegisterWindowMessage`, wParam/lParam 0).

Quem lê:
- **Context Menu**: destaque e vidro, a cada menu aberto.
- **lv-convert** (palco, Mais opções…, Espiar): destaque e vidro, ao abrir.
- **Explorer GPU**: destaque; refaz as cores ao receber `LvThemeChanged`.
- **Flip 3D Alt+Tab** e **Desktop Marquee**: destaque.

## Posição exata de um item — Explorer GPU

O Explorer GPU desenha a lista por cima da nativa, então a posição nativa
de um ícone não é a da tela. Quem quer pousar algo num ícone pergunta ao
overlay (`local@explorer-gpu-lv-overlay`, filho da janela do Explorer):

1. Cria a memória `Local\lv-explorer-gpu-item-rect-<cookie>` com
   `{DWORD size; RECT icon; RECT cell; wchar_t path[1024];}` e preenche
   `size` e `path` (caminho completo).
2. `SendMessageTimeout(overlay, RegisterWindowMessage("lv-explorer-gpu-item-rect"), 0, cookie)`.
3. Resultado diferente de 0: `icon` e `cell` em pixels de tela. 0: o
   overlay ainda não tem o item (tente de novo logo depois).

Usam: **lv-convert** (os arquivos voam do ícone e pousam no ícone novo) e o
**Context Menu** ("Novo" pousa no ícone exato do item criado).

## Progresso do conversor — Media Island

`Local\lv-convert-progress`: `{DWORD size; DWORD version; Slot slots[8];}`,
com `Slot = {LONG pid; LONG seq; double progress; wchar_t title[128]; wchar_t detail[192];}`.

- O **lv-convert** pega uma linha livre (`pid` 0, ou de um processo que já
  saiu) com `InterlockedCompareExchange`, escreve a cada ~50 ms e devolve
  (`pid` = 0) ao terminar. `seq` fica ímpar durante a escrita (seqlock).
- A **Media Island** cria a tabela e a mantém aberta (ler é só ler memória),
  confere a cada 400 ms (100 ms com uma conversão rodando) e, **sem mídia
  tocando**, mostra a conversão como uma faixa: título, arquivo e a barra
  de progresso. Os botões não fazem nada nesse estado.

## Uma animação só — Flip 3D e Window Motion

Ao trazer de volta uma janela minimizada, o Flip 3D põe nela a propriedade
de janela `LvMotionSkip` (`SetProp`) e a tira quando a sessão acaba. O
**Window Motion** vê a propriedade e não anima essa restauração: a janela
já aparece no lugar onde o cartão do Flip 3D pousou.

## Vidro próprio — Translucent Windows

O Translucent Windows deixa em paz as janelas que já desenham o próprio
vidro: as que têm a propriedade `LvOwnGlass` e as classes que começam com
`ContextMenuLv`, `LvConvert`, `ExplorerGpuLv`, `local@explorer-gpu-lv`,
`WindhawkIslandMedia`, `MagicPointer`, `ModernRunLv`,
`WindhawkModernRunFluentMenu`, `WindowMotionLv`, `WindhawkFlip3D` e `LvPeek`.

## Espiar com Espaço — lv-stage.dll

O mod **Espiar com Espaço** (`space-peek-lv`) não desenha nada: ao apertar
Espaço numa pasta, ele carrega uma cópia nova do `lv-stage.dll` (como o
palco do conversor) e chama `LvStageRun(L"--peek \"<arquivo>\"")` numa linha
de execução própria dentro do Explorer. Sem o DLL, abre
`lv-convert.exe --peek "<arquivo>"`. A janela é da classe `LvPeek`.

## Volume pela ilha

Girar a roda do mouse sobre a Media Island envia `VK_VOLUME_UP`/`DOWN`: o
mesmo passo e o mesmo indicador das teclas de volume do teclado.
