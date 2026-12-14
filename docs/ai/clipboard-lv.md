# Área de transferência (lv) (`clipboard-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clipboard/clipboard-lv.wh.cpp` (757 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
- **Configurações** (4): `winV`, `maxItems`, `images`, `files`
- **Ganchos e escutas** (2):
  - 655: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);`
  - 691: `if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falho`
- **Mapa** (33 funções): 71 Expand · 82 Item · 89 Utf8 · 97 Wide · 105 ReadAll · 121 WriteAll · 135 IndexLock · 148 Split · 156 LoadIndex · 183 SaveIndex · 192 Ext · 194 DropPayload · 196 NowUnixMs · 204 BootUnixMs · 207 MyHeader · 209 SameBoot · 217 StartupCleanup · 247 HashOf · 256 PreviewOf · 273 DibToPng · 328 PngSize · 342 Capture · 351 ClipBytes · 363 ReadClipboard · 406 Store · 490 CardJob · 495 CardThread · 511 OpenCard · 531 ShowCard · 596 KeyHook · 619 ListenerProc · 649 UpdateKeyHook · 666 ListenerThread · 721 LoadSettings · 728 Wh_ModInit · 743 Wh_ModUninit · 754 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 175 (Área de transferência — o mod guarda, o ) · `docs/TESTES.md`: 409 (Área de transferência (lv) 1.0 + cartão ) · `docs/HISTORICO.md`: 213 (Grupo H: Área de transferência em vidro )

<!-- /auto -->

## Notas

- **Divisão:** o mod guarda (escuta a área de transferência e grava `%LOCALAPPDATA%\lv-clipboard`); o cartão `clip` (`converter/tools/clip.inc`, ficha [lv-convert](lv-convert.md)) mostra e cola. O contrato está em `docs/CONEXOES.md`.
- **Um só ouvinte:** o mutex `Local\lv-clipboard-listener`. Pode haver vários `explorer.exe` (pastas em processo separado, ou um aberto pelo shell elevado, que tem todos os mods). Sem o mutex, um deles apagava o histórico e brigava pelo Win+V.
- **Histórico:** o cabeçalho guarda a hora em que o Windows ligou (±60 s). Os não fixados só somem quando o **Windows** reinicia, não numa queda do Explorer.
- **Win+V:** gancho `WH_KEYBOARD_LL`. Engole o V (descida, repetição e subida) e injeta a tecla vazia 0xE8 para o Iniciar não abrir. Só pega com o Win apertado, sem Alt, Ctrl ou Shift (o Flip 3D também tem gancho de teclado; `conflicts.py` conhece os dois).
- **Ignora:** `ExcludeClipboardContentFromMonitorProcessing`, `Clipboard Viewer Ignore` e `CanIncludeInClipboardHistory`=0 (senhas). Um item com `LvClipboardOwn` (vindo do próprio cartão) só sobe para o topo.
- **Armadilha:** colar num app elevado não funciona (o UIPI bloqueia as teclas do Explorer); o log diz isso.
- **Testar:** abrir o cartão pelo hospedeiro (`tools/test/tooltest.ps1`). No Explorer de verdade, nunca abrir janelas pelo `explorer.exe` do shell elevado: isso cria outro Explorer, com os mods.
