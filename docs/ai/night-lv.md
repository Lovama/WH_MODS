# Noite (lv) (`night-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/night/night-lv.wh.cpp` (2379 linhas) · versão 1.0.2 · roda em `windhawk.exe`
- **O que faz:** Win+Alt+N: apaga a tela com o PC ligado e trabalhando, e um volume máximo que nenhum filme passa, com um botão para ouvi-lo
- **Configurações** (9): `hotkey`, `winAltN`, `ctrlAltN`, `none`, `winAltN`, `ctrlAltN`, `none`, `dim`, `again`
- **Ganchos e escutas** (2):
  - 2177: `if (g_hotkey && !RegisterHotKey(hwnd, kHotkeyId, (g_hotkey == 1 ? MOD_WIN : MOD_CONTROL) | MOD_ALT |`
  - 2341: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (98 funções): 71 LvHandlerFailed · 98 LvThreadJob · 104 LvThreadStart · 120 LvThread · 171 capture · 172 directx · 173 direct3d11 · 198 IGraphicsCaptureItemInterop · 202 IDirect3DDxgiInterfaceAccess · 208 Gfx · 226 LvGfxNew · 231 FamilyExists · 242 EnsureGfx · 295 Rgba · 300 LvThemeValue · 308 ThemeGlass · 313 RefreshTheme · 327 LvGlassArea · 332 Capture · 360 LvGlassUse · 385 RequestBorderless · 415 LvGlassScreen · 428 LvGlassWatchScreen · 458 LvGlassJoinAccess · 472 LvLook · 474 LvGlassLook · 508 LvGlassProbe · 542 LvGlassDiffers · 565 OnFrame · 612 StopCapture · 639 StartCapture · 725 LvGlassFrame · 744 NowMs · 755 SinceMs · 766 EaseInOut · 773 Ease · 784 TargetBitmap · 793 Present · 816 LvCard · 1294 LvFrameClock · 1333 Role · 1340 LoadSettings · 1370 AmpOf · 1375 Limiter · 1402 Callback · 1418 OnDevice · 1431 OnSession · 1438 OnVolume · 1446 SoundOut · 1562 SoundWork · 1639 TestSound · 1666 TestWork · 1725 StopTest · 1732 StartTest · 1746 Screen · 1750 AddScreen · 1754 Screens · 1762 EachMonitor · 1773 SendVcp · 1780 KeptName · 1785 MonitorDark · 1796 MonitorBack · 1808 Monitor · 1828 Dark · 1847 CloseDarks · 1855 OpenDarks · 1900 Watch · 1912 WatchIfNeeded · 1914 EndNight · 1922 ClosePanel · 1928 GoDark · 1949 Light · 1966 Part · 1967 Place · 1975 Places · 1985 DrawPanel · 2038 SetLimit · 2049 LimitWasOn · 2057 Slide · 2064 PanelMouse · 2107 OpenPanel · 2130 OnTouch · 2150 OnRaw · 2175 SetHotkey · 2182 WindowProc · 2227 Work · 2297 KeepAlive · 2302 EntryPoint_Hook · 2306 IsWindhawkProcess · 2316 Wh_ModInit · 2346 Wh_ModAfterInit · 2370 Wh_ModSettingsChanged · 2374 Wh_ModUninit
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
