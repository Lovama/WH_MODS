# Context Menu (lv) (`context-menu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/context-menu/context-menu-lv.wh.cpp` (4842 linhas) · versão 1.0-lv.20 · roda em `explorer.exe` · x86-64
- **O que faz:** Menu do botão direito em vidro desfocado ao vivo, desenhado pela GPU no Explorer, na área de trabalho e na barra de tarefas: animações suaves, itens organizados
- **Configurações** (9): `iconRow`, `groupPrograms`, `animate`, `glass`, `askAssistants`, `terminalHere`, `quickNew`, `convert`, `tools`
- **Ganchos e escutas** (2):
  - 4803: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenuEx), reinterpret_cast<void*>(TrackPopupMenu`
  - 4805: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenu), reinterpret_cast<void*>(TrackPopupMenu_H`
- **Mapa** (179 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/context-menu/context-menu-lv.wh.cpp`): 104 LvHandlerFailed · 137 LvThreadStart · 153 LvThread · 340 LvThemeValue · 413 LvGlassJoinAccess · 3731 RuntimeKey · 4377 RunLoop · 4575 RunMenu · 4760 TrackPopupMenuEx_Hook · 4767 TrackPopupMenu_Hook · 4788 Wh_ModInit · 4810 Wh_ModUninit · 4838 Wh_ModSettingsChanged
- **Citado em:** `docs/TESTES.md`: 157 (context-menu-lv 1.0-lv.1 (substitui o Ni), 172 (context-menu-lv 1.0-lv.12 + lv-convert 1), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 220 (Conexões (2026-12-12): Tema, Espiar com ), 245 (Ferramentas (2026-12-13): context-menu-l), 306 (Conversor: caber em um tamanho, juntar v), 547 (Context Menu (lv) 1.0-lv.18 e Bolinha su), 597 (Context Menu (lv) lv.19: Lixeira (2026-1) · `docs/HISTORICO.md`: 68 (Grupo B: Conversor (lv-convert.cpp, cont)

<!-- /auto -->

## Notas

- **Por que existe:** substitui o Nilesoft Shell (desregistrado; backup do CLSID em `backups/`). O menu clássico é forçado pela chave HKCU `{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}\InprocServer32` (valor padrão vazio). Sem ela, o Windows 11 mostra o menu XAML e o mod nunca vê o `TrackPopupMenu`.
- **Aparência (decisões do dono):** vidro próprio na GPU (WGC + blur D2D, tom 0x161616 a 0,74, sigma 40, saturação 1,15, sem grão: "liso, moderno, constante"). A abertura é fade + escala 96→100% + 6 px, 140 ms. Itens em cascata (8 ms, até 80 ms); submenus deslizam 8 px. Hover instantâneo; o item clicado pisca roxo 60 ms.
- **Organização:** a fileira de ícones (Recortar, Copiar, Colar, Renomear, Compartilhar, Excluir) fica no topo; a seção Abrir vem primeiro. Itens de programas vão no submenu "Programas" (só "Abrir com Code" e "Abrir no Claude Code" ficam em cima). O grupo Novo é próprio (Pasta, txt, bat, css, xlsx, html, js, pptx, py, docx), com os modelos de `ShellNew`. Copiar caminho também é próprio, com variações. O mod esconde o New+ do PowerToys, Copilot e os itens do VLC em pastas.
- **Abrir no Terminal com opções (lv.18, pedido do dono 16/12):** era a ideia 18, recusada; agora pedida. Primeiro saiu como dois itens ("Abrir CMD/PowerShell aqui"); o dono preferiu **o item do Windows "Abrir no Terminal" virando submenu** (`AddTerminals` troca o item de `OpenRank == 6` por um grupo; sem ele, o grupo vai abaixo de "Abrir com Code"). Opções (`TerminalTargets`, só as instaladas): Prompt de comando, PowerShell 7, Windows PowerShell | cada distro do WSL (registro `Lxss`, sem as do Docker) e Git Bash | Developer PowerShell (VS, a mais nova). Tudo no Windows Terminal na pasta (`wt -d`): perfil fixo por id quando existe no `settings.json`; senão a linha de comando (WSL com `--cd`; Git Bash `--login -i` fica na pasta). **Shift no clique** (lido em `Choose`) → `runas` (UAC). Sem o Windows Terminal: cada um no seu console, com a pasta no comando (o elevado ignora a pasta de trabalho). Lança numa `LvThread` (o UAC não trava o Explorer). Configuração `terminalHere`. Aparece em uma pasta ou disco e no fundo; num arquivo, o item do Windows fica como é.
- **Shift + clique direito:** mostra o menu completo, sem grupos.
- **Claude/Gemini:** põe `CF_HDROP` na área de transferência, abre o app num chat novo, acha a caixa de texto por UIA e manda Ctrl+V. **Nunca Enter.**
- **Converter para e Ferramentas:** ids `kConvertBase + i`, destino em `ss.convertTargets`. `StartConvert` copia `lv-stage.dll` e chama `LvStageRun`. As regras de onde cada ferramenta aparece estão no `CLAUDE.md` (`MakeToolsGroup`, `AddFolderTools`).
- **Armadilha:** no build 26300, `WM_USER+7` (CWM_GETISHELLBROWSER) volta nulo. `ViewFor` cai para `IShellWindows`.
- **Difícil:** itens desenhados pelo dono (WinRAR, 7-Zip), submenus preenchidos tarde (Enviar para, `IContextMenu2/3`) e o menu XAML da barra.
- **Nilesoft:** só desregistrado (`shell.exe -unregister -silent`). Desinstalar de vez só com a confirmação do dono.
- **Log de depuração:** `LoggingEnabled=1` na chave do mod e `python tools/test/dbwin.py`. Desligar depois.
- **lv.19 (19/12):** "Esvaziar Lixeira" aparecia esmaecido. O Explorer monta o menu com `CMF_ASYNCVERBSTATE`:
  alguns verbos entram desativados e são ativados depois (a Lixeira, quando termina de olhar se tem itens).
  O `ReadMenu` copiava o estado uma vez. Agora o `RunLoop` relê o estado (`RefreshStates`, `MIIM_STATE` e
  `MIIM_ID` pela posição; item que mudou de lugar fica como está) a cada 100 ms nos primeiros 3 s e redesenha
  o nível que mudou. Conferido fora do Explorer: sem esse modo, o menu da Lixeira vem com "Esvaziar" ativo.
- **lv.20 (20/12): o vidro é a peça `lv-vidro`**, a mesma dos cartões (Gfx, EnsureGfx, tema, captura WGC,
  `TargetBitmap`, `Present`). A cópia que o menu tinha era quase igual; ficou no mod só o que é dele: `g_capLife`
  (início e parada contra o desenho), a parada 4 s depois do último menu (`ArmStop`/`StopperMain`), os invólucros
  `CmStartCapture` (configuração "vidro" + `CancelStop` + trava), `CmStopCapture` e `CmEnsureGfx` (limpa o cache de
  ícones quando o dispositivo se perde). `g_cap.notify` virou o `g_osdWnd` da peça. O `Ease` do menu (smoothstep,
  com atraso) virou `MenuEase`, para não trocar a curva com o `Ease` cúbico da peça. Log: "Glass: on/off
  (borderless N)" a cada menu. A espera da linha da permissão no `Wh_ModUninit` (o menu já fazia) foi para a peça
  (`LvGlassJoinAccess`), e agora vale para todos. Testado: Shift+F10 num arquivo, duas vezes → "Glass: on
  (borderless 2)", sem quedas.
