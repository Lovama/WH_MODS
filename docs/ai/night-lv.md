# Noite (lv) (`night-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/night/night-lv.wh.cpp` (2421 linhas) · versão 1.0.4 · roda em `windhawk.exe`
- **O que faz:** Win+Alt+N: apaga a tela com o PC ligado e trabalhando, e um volume máximo que nenhum filme passa, com um botão para ouvi-lo
- **Configurações** (9): `hotkey`, `winAltN`, `ctrlAltN`, `none`, `winAltN`, `ctrlAltN`, `none`, `dim`, `again`
- **Ganchos e escutas** (2):
  - 2224: `if (g_hotkey && !RegisterHotKey(hwnd, kHotkeyId, (g_hotkey == 1 ? MOD_WIN : MOD_CONTROL) | MOD_ALT |`
  - 2383: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (100 funções): 72 LvToolAlone · 89 LvHandlerFailed · 116 LvThreadJob · 122 LvThreadStart · 138 LvThread · 189 capture · 190 directx · 191 direct3d11 · 216 IGraphicsCaptureItemInterop · 220 IDirect3DDxgiInterfaceAccess · 226 Gfx · 244 LvGfxNew · 249 FamilyExists · 260 EnsureGfx · 313 Rgba · 318 LvThemeValue · 326 ThemeGlass · 331 RefreshTheme · 345 LvGlassArea · 350 Capture · 378 LvGlassUse · 403 RequestBorderless · 433 LvGlassScreen · 446 LvGlassWatchScreen · 476 LvGlassJoinAccess · 490 LvLook · 492 LvGlassLook · 526 LvGlassProbe · 560 LvGlassDiffers · 583 OnFrame · 630 StopCapture · 657 StartCapture · 743 LvGlassFrame · 762 NowMs · 773 SinceMs · 784 EaseInOut · 791 Ease · 802 TargetBitmap · 811 Present · 834 LvCard · 1318 LvFrameClock · 1357 Role · 1364 LoadSettings · 1394 AmpOf · 1399 Limiter · 1426 Callback · 1442 OnDevice · 1455 OnSession · 1462 OnVolume · 1470 SoundOut · 1586 SoundWork · 1663 TestSound · 1690 TestWork · 1749 StopTest · 1756 StartTest · 1770 Screen · 1774 AddScreen · 1778 Screens · 1786 EachMonitor · 1797 SendVcp · 1804 KeptName · 1809 MonitorDark · 1820 MonitorBack · 1832 Monitor · 1852 Dark · 1875 CloseDarks · 1885 OpenDarks · 1947 Watch · 1959 WatchIfNeeded · 1961 EndNight · 1969 ClosePanel · 1975 GoDark · 1996 Light · 2013 Part · 2014 Place · 2022 Places · 2032 DrawPanel · 2085 SetLimit · 2096 LimitWasOn · 2104 Slide · 2111 PanelMouse · 2154 OpenPanel · 2177 OnTouch · 2197 OnRaw · 2222 SetHotkey · 2229 WindowProc · 2274 Work · 2344 KeepAlive · 2349 EntryPoint_Hook · 2353 IsWindhawkProcess · 2363 Wh_ModInit · 2388 Wh_ModAfterInit · 2412 Wh_ModSettingsChanged · 2416 Wh_ModUninit
- **Citado em:** `docs/HISTORICO.md`: 572 (22/12: o lote das ideias)

<!-- /auto -->

## Notas

- **1.0 (22/12), por que existe:** dois pedidos do dono: "gosto de deixar o Claude trabalhando enquanto eu durmo, gostaria de um mod
  que desligasse a tela, se não atrapalhar você, ou somente o brilho do monitor" e "assistir filmes de noite sem fazer muito
  barulho, um volume máximo para nunca passar daquilo e um botão que teste o volume máximo". Um mod só, com um painel
  (peça `lv-cartao`), porque os dois são da mesma hora do dia.
- **Apagar a tela não desliga o vídeo do Windows, de propósito.** Com a tela desligada pelo Windows o compositor para e toda medida
  visual sai falsa (P-019). Aqui: uma janela preta por monitor (`LvNightDark`: fora das capturas, transparente ao mouse, com
  `NonRudeHWND`), brilho 0 pelo DDC/CI (VCP 10) e `SetThreadExecutionState` segurando a tela e o PC enquanto a noite durar. O
  "desligar em 5 min" do Windows fica como está: só não vale durante a noite. Na tomada, o PC dele nunca suspende.
- **Desligar o monitor pelo cabo: não fazer (P-036).** A 1.0 tinha a opção (VCP D6 = 4), desligada por padrão. Testada em 22/12: o monitor
  some do cabo e só volta no botão dele. Tirada na 1.0.1.
- **1.0.1 (22/12), testado na tela:** preto em toda a tela, o compositor segue a 180 Hz, as capturas veem o que está embaixo, o
  mouse de um programa não acende, acende em 4 ms, o ponteiro volta ao lugar. Se um monitor reaparece (`WM_DISPLAYCHANGE`), o
  brilho é acertado de novo.
- **Quem acende:** só mouse e teclado de verdade (Raw Input com `hDevice`; o que um programa manda com `SendInput` vem sem aparelho).
  Assim os testes do Claude, e o `tela.acordar()`, não acendem. Menos de 40 passos do mouse em 0,4 s: mesa balançando.
- **Esbarrão:** acendeu e ninguém usou por 20 s ou mais: apaga de novo em `again` (60 s). Usou: a noite acabou (`EndNight`).
- **O brilho é do monitor, não do Windows:** se o PC cair no escuro, ele ligaria escuro. O valor de antes é gravado antes de
  baixar (`brightness<n>`) e devolvido ao abrir, ao descarregar e no `WM_ENDSESSION`.
- **O volume máximo** (`SoundWork`, `Limiter`): escuta a saída (loopback por evento: sem som, a linha dorme) e baixa o volume **por
  canal** da sessão de cada programa (`IChannelAudioVolume`), que não aparece no mixer nem mexe no volume do Windows. Medido:
  - o loopback fica depois dos volumes das sessões e **antes** do volume do Windows (por isso `g_master` entra na conta);
  - um volume de canal novo é ouvido em 10 a 20 ms: é o que passa no começo de um estrondo. Só um driver faria melhor;
  - o Windows **guarda** o volume de canal de um programa que fechou, e a sessão morta não se conserta: toda sessão que aparece
    com os canais iguais e abaixo de 100% volta ao normal (`Programs`).
  - segura na hora, espera 0,7 s, devolve 7 dB por segundo. `g_burst` (20 dB) limita o primeiro instante; com 12 dB as falas
    ficavam baixas o tempo todo quando o máximo era baixo.
  - A escala do máximo é a do volume do Windows (`AmpOf`: 92% = −1,2 dB, conferido no aparelho dele).
  - Ligado fica até o PC reiniciar (`limitBoot`), para o dia seguinte não começar baixo.
- **Escapa:** modo exclusivo, som mandado cru para um receiver, e programas numa saída que não é a padrão.
- **Mensagens:** janela `LvNightHost`, `WM_APP+0x701` com `wParam` 0 abre/fecha o painel, 1 apaga, 2 acende.
- **Testes:** `python tools/test/noite.py` (o limite, inaudível) e `noite.py escuro` (monitor falso e um preto de 200×150);
  `cartao_mod.py night [-noite]` fotografa o painel. Falta ver de verdade: apagar a tela inteira e assistir a um filme.
- **1.0.2 (22/12): insiste ao devolver o brilho.** Um monitor que acabou de religar ignora os comandos do cabo por ~20 s (medido); a 1.0.1
  desistia em 0,2 s e só tentava na próxima vez. Agora tenta de segundo em segundo, até 20 vezes, numa linha própria.
- **O DDC falha e mente:** `SetVCPFeature` diz que deu certo antes de o monitor obedecer, e a leitura falha logo depois. Conferir com calma.
- **1.0.3 (22/12): devolve a placa de vídeo ao fechar o painel.** A peça `lv-cartao` soltava tudo sem um `Commit`, e cada abertura deixava ~42 linhas
  do driver vivas (258 no processo). Som da partida, com a mesma peça: 10 depois de três aberturas. (P-043)
- **1.0.4 (23/12): cada tela apagada deixava uma placa de vídeo viva (P-056).** `CloseDarks` soltava os visuais sem `Commit` (41 linhas do driver por
  noite; o processo tinha 257). Agora cada janela preta guarda o aparelho que a fez, solta, faz o `Commit` e só então o larga; e a placa feita só para
  o preto não fica guardada. Mudança de tela com os monitores no mesmo lugar: o preto fica como está (antes as janelas eram fechadas e refeitas, com
  ~22 ms de luz); com outro tamanho, as novas entram antes de as velhas saírem. Testes: `python tools/test/noite.py escuro` (conta as linhas do driver).
- **O teste `noite.py escuro` roda sem o vidro ao vivo:** o programa de teste não tem a exceção do limite de 30 quadros/s da NVIDIA que o `windhawk.exe`
  tem; cada quadro levava 33 ms e atrasava os timers em 6 a 17 s ("o brilho volta" falhava por isso, não pelo mod).
