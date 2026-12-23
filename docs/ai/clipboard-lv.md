# Área de transferência (lv) (`clipboard-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clipboard/clipboard-lv.wh.cpp` (2637 linhas) · versão 1.2.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
- **Configurações** (5): `winV`, `maxItems`, `images`, `files`, `shelf`
- **Ganchos e escutas** (3):
  - 1408: `HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);`
  - 1494: `if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falho`
  - 2609: `Wh_SetFunctionHook(doDragDrop, reinterpret_cast<void*>(DoDragDrop_Hook),`
- **Mapa** (101 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/clipboard/clipboard-lv.wh.cpp`): 73 LvFullScreen · 133 LvHandlerFailed · 166 LvThreadStart · 182 LvThread · 244 LvGfxNew · 318 LvThemeValue · 378 LvGlassUse · 433 LvGlassScreen · 446 LvGlassWatchScreen · 476 LvGlassJoinAccess · 492 LvGlassLook · 526 LvGlassProbe · 560 LvGlassDiffers · 743 LvGlassFrame · 1269 RunCard · 1380 KeyHook · 1433 UpdateKeyHook · 1586 DoDragDrop_Hook · 2593 Wh_ModInit · 2614 Wh_ModAfterInit · 2618 Wh_ModUninit · 2632 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 188 (Área de transferência — o mod guarda, o ), 243 (Prateleira — arrasto do Explorador), 266 (Quem é o único — vários `explorer.exe` () · `docs/TESTES.md`: 141 (Área de transferência (lv) 1.1: pratelei) · `docs/TESTES-antigos.md`: 412 (Área de transferência (lv) 1.0 + cartão ) · `docs/HISTORICO.md`: 225 (Grupo H: Área de transferência em vidro )

<!-- /auto -->

## Notas

- **Divisão:** o mod guarda (escuta a área de transferência e grava `%LOCALAPPDATA%\lv-clipboard`); o cartão `clip` (`converter/tools/clip.inc`, ficha [lv-convert](lv-convert.md)) mostra e cola. O contrato está em `docs/CONEXOES.md`.
- **Um só ouvinte:** o mutex `Local\lv-clipboard-listener`. Pode haver vários `explorer.exe` (pastas em processo separado, ou um aberto pelo shell elevado, que tem todos os mods). Sem o mutex, um deles apagava o histórico e brigava pelo Win+V.
- **Histórico:** o cabeçalho guarda a hora em que o Windows ligou (±60 s). Os não fixados só somem quando o **Windows** reinicia, não numa queda do Explorer.
- **Win+V:** gancho `WH_KEYBOARD_LL`. Engole o V (descida, repetição e subida) e injeta a tecla vazia 0xE8 para o Iniciar não abrir. Só pega com o Win apertado, sem Alt, Ctrl ou Shift (o Flip 3D também tem gancho de teclado; `conflicts.py` conhece os dois).
- **Ignora:** `ExcludeClipboardContentFromMonitorProcessing`, `Clipboard Viewer Ignore` e `CanIncludeInClipboardHistory`=0 (senhas). Um item com `LvClipboardOwn` (vindo do próprio cartão) só sobe para o topo.
- **Armadilha:** colar num app elevado não funciona (o UIPI bloqueia as teclas do Explorer); o log diz isso.
- **Testar:** abrir o cartão pelo hospedeiro (`tools/test/tooltest.ps1`). No Explorer de verdade, nunca abrir janelas pelo `explorer.exe` do shell elevado: isso cria outro Explorer, com os mods.
- **Prateleira (1.1, 19/12, ideia 43).** Decisões do dono: **borda direita**, **sempre mover** ao arrastar para
  fora, **some ao reiniciar**. Bloco `// ==== Prateleira` (antes do `LoadSettings`); usa as peças lv-base e
  lv-vidro (a `struct Capture` do histórico virou `ClipCapture` por causa da peça).
  - Gancho em `ole32!DoDragDrop` em todo Explorer: posta `WM_LV_DRAG` (1/0) na janela `LvShelf` (FindWindow,
    vale entre processos do Explorer). Só arrastos que saem do Explorador (pastas, área de trabalho) mostram a
    prateleira; os de outros apps não.
  - Janela única (mutex `Local\lv-shelf`), linha de execução STA (`OleInitialize`, `RegisterDragDrop`), região
    da janela = aba + faixa de 6 px da altura da tela (só arrastando) + painel aberto.
  - Soltar na prateleira: efeito LINK (ou COPY) e rótulo "Guardar na prateleira": a origem não mexe no
    arquivo; guarda só o caminho (até 12). Arrastar para fora: `SHDoDragDrop` só com `DROPEFFECT_MOVE`
    (o Explorador move, Ctrl+Z desfaz); o item sai da lista quando o arquivo some do caminho (tique de 1 s).
  - A aba não tem vidro ao vivo (cor sólida), para não capturar a tela enquanto houver itens; o painel tem
    (a captura roda com ele aberto e mais 5 s).
  - Tela cheia: peça `lv-tela-cheia` (`LvFullScreen`). **Nunca `QUNS_BUSY`** direto: o Windows às vezes conta uma janela
    maximizada como ocupada (visto em 19/12; o motivo provável é o P-031) e a aba sumia.
  - Testado com arrastos de verdade (`scratchpad/shelf/shelftest.ps1`, roda em integridade média por
    `runas /trustlevel:0x20000`; a posição do ícone vem do contrato item-rect do Explorer GPU): arquivo
    guardado sem sair do lugar; aba → painel; arrastado para outra pasta = movido.
  - Armadilha: descarregar o mod no meio de um arrasto do Explorer volta para o gancho já descarregado.
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
- **1.2 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - **O gancho do Win+V tem uma linha só dele** (`KeyThread`). Era a mesma linha que lê e grava a área de transferência, e
    o Windows espera o gancho a cada tecla do PC inteiro: com uma imagem grande, digitar em qualquer app esperava junto.
    A cópia do `lv-stage.dll` também saiu dela (`RunCard`, na linha do cartão).
  - Depois de Win+L, o primeiro "v" digitado abria o cartão: agora pergunta ao Windows se o Win está apertado
    (`GetAsyncKeyState`).
  - O relógio de 1 s da prateleira só anda com itens nela ou com ela à mostra.
  - Tela cheia: a regra que era só daqui (não usar `QUNS_BUSY`) virou a peça `lv-tela-cheia`, usada por todos.
- **1.2.1 (23/12): devolve a placa de vídeo ao ser desligado ou trocado (P-047).** Faltava aqui o `Commit` depois de soltar os visuais: cada versão nova
  deixava uma placa viva no Explorer até ele reiniciar. Se algo ainda a segura, ela fica de propósito (P-048). Medido: 210 linhas do driver antes e
  depois de instalar.
- **1.2.2 (23/12): os fixados não se perdem se o índice estiver preso (P-059).** `LoadIndex` devolvia uma lista vazia quando o `index.txt` existia e não abria
  (um antivírus, o disco ocupado ao ligar), e quem gravava depois gravava o vazio por cima. Agora tenta por 0,5 s e, se não der, não grava nada. O
  índice também vai ao disco (`FlushFileBuffers`) antes de trocar de nome: uma queda de luz deixaria zeros. O cartão do conversor (`clip.inc`) faz igual.
