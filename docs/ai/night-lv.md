# Noite (lv) (`night-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/night/night-lv.wh.cpp` (2377 linhas) · versão 1.0 · roda em `windhawk.exe`
- **O que faz:** Win+Alt+N: apaga a tela com o PC ligado e trabalhando, e um volume máximo que nenhum filme passa, com um botão para ouvi-lo
- **Configurações** (10): `hotkey`, `winAltN`, `ctrlAltN`, `none`, `winAltN`, `ctrlAltN`, `none`, `dim`, `monitorOff`, `again`
- **Ganchos e escutas** (2):
  - 2177: `if (g_hotkey && !RegisterHotKey(hwnd, kHotkeyId, (g_hotkey == 1 ? MOD_WIN : MOD_CONTROL) | MOD_ALT |`
  - 2339: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (98 funções): 77 LvHandlerFailed · 104 LvThreadJob · 110 LvThreadStart · 126 LvThread · 177 capture · 178 directx · 179 direct3d11 · 204 IGraphicsCaptureItemInterop · 208 IDirect3DDxgiInterfaceAccess · 214 Gfx · 232 LvGfxNew · 237 FamilyExists · 248 EnsureGfx · 301 Rgba · 306 LvThemeValue · 314 ThemeGlass · 319 RefreshTheme · 333 LvGlassArea · 338 Capture · 366 LvGlassUse · 391 RequestBorderless · 421 LvGlassScreen · 434 LvGlassWatchScreen · 464 LvGlassJoinAccess · 478 LvLook · 480 LvGlassLook · 514 LvGlassProbe · 548 LvGlassDiffers · 571 OnFrame · 618 StopCapture · 645 StartCapture · 731 LvGlassFrame · 750 NowMs · 761 SinceMs · 772 EaseInOut · 779 Ease · 790 TargetBitmap · 799 Present · 822 LvCard · 1300 LvFrameClock · 1339 Role · 1346 LoadSettings · 1377 AmpOf · 1382 Limiter · 1409 Callback · 1425 OnDevice · 1438 OnSession · 1445 OnVolume · 1453 SoundOut · 1569 SoundWork · 1646 TestSound · 1673 TestWork · 1732 StopTest · 1739 StartTest · 1753 Screen · 1757 AddScreen · 1761 Screens · 1769 EachMonitor · 1780 SendVcp · 1787 KeptName · 1790 MonitorDark · 1805 MonitorBack · 1816 Monitor · 1828 Dark · 1847 CloseDarks · 1855 OpenDarks · 1900 Watch · 1912 WatchIfNeeded · 1914 EndNight · 1922 ClosePanel · 1928 GoDark · 1949 Light · 1966 Part · 1967 Place · 1975 Places · 1985 DrawPanel · 2038 SetLimit · 2049 LimitWasOn · 2057 Slide · 2064 PanelMouse · 2107 OpenPanel · 2130 OnTouch · 2150 OnRaw · 2175 SetHotkey · 2182 WindowProc · 2225 Work · 2295 KeepAlive · 2300 EntryPoint_Hook · 2304 IsWindhawkProcess · 2314 Wh_ModInit · 2344 Wh_ModAfterInit · 2368 Wh_ModSettingsChanged · 2372 Wh_ModUninit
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
- **`monitorOff` (desligado por padrão):** VCP D6 = 4 ao apagar e 1 ao acender. O monitor dele diz que aceita (D6 de 1 a 4), mas
  **não foi testado**: em DisplayPort, um monitor desligado pode sumir do Windows e embaralhar as janelas.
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
