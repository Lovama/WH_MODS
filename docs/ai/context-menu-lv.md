# Context Menu (lv) (`context-menu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/context-menu/context-menu-lv.wh.cpp` (4417 linhas) · versão 1.0-lv.17 · roda em `explorer.exe` · x86-64
- **O que faz:** Menu do botão direito em vidro desfocado ao vivo, desenhado pela GPU no Explorer, na área de trabalho e na barra de tarefas: animações suaves, itens organizados
- **Configurações** (8): `iconRow`, `groupPrograms`, `animate`, `glass`, `askAssistants`, `quickNew`, `convert`, `tools`
- **Ganchos e escutas** (2):
  - 4377: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenuEx), reinterpret_cast<void*>(TrackPopupMenu`
  - 4379: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenu), reinterpret_cast<void*>(TrackPopupMenu_H`
- **Mapa** (159 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/context-menu/context-menu-lv.wh.cpp`): 277 LvThemeValue · 3422 RuntimeKey · 4021 RunLoop · 4158 RunMenu · 4335 TrackPopupMenuEx_Hook · 4342 TrackPopupMenu_Hook · 4362 Wh_ModInit · 4384 Wh_ModUninit · 4413 Wh_ModSettingsChanged
- **Citado em:** `docs/TESTES.md`: 157 (context-menu-lv 1.0-lv.1 (substitui o Ni), 172 (context-menu-lv 1.0-lv.12 + lv-convert 1), 203 (context-menu-lv 1.0-lv.13 + explorer-gpu), 220 (Conexões (2026-12-12): Tema, Espiar com ), 245 (Ferramentas (2026-12-13): context-menu-l), 306 (Conversor: caber em um tamanho, juntar v) · `docs/HISTORICO.md`: 68 (Grupo B: Conversor (lv-convert.cpp, cont)

<!-- /auto -->

## Notas

- **Por que existe:** substitui o Nilesoft Shell (desregistrado; backup do CLSID em `backups/`). O menu clássico é forçado pela chave HKCU `{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}\InprocServer32` (valor padrão vazio). Sem ela, o Windows 11 mostra o menu XAML e o mod nunca vê o `TrackPopupMenu`.
- **Aparência (decisões do dono):** vidro próprio na GPU (WGC + blur D2D, tom 0x161616 a 0,74, sigma 40, saturação 1,15, sem grão: "liso, moderno, constante"). A abertura é fade + escala 96→100% + 6 px, 140 ms. Itens em cascata (8 ms, até 80 ms); submenus deslizam 8 px. Hover instantâneo; o item clicado pisca roxo 60 ms.
- **Organização:** a fileira de ícones (Recortar, Copiar, Colar, Renomear, Compartilhar, Excluir) fica no topo; a seção Abrir vem primeiro. Itens de programas vão no submenu "Programas" (só "Abrir com Code" e "Abrir no Claude Code" ficam em cima). O grupo Novo é próprio (Pasta, txt, bat, css, xlsx, html, js, pptx, py, docx), com os modelos de `ShellNew`. Copiar caminho também é próprio, com variações. O mod esconde o New+ do PowerToys, Copilot e os itens do VLC em pastas.
- **Shift + clique direito:** mostra o menu completo, sem grupos.
- **Claude/Gemini:** põe `CF_HDROP` na área de transferência, abre o app num chat novo, acha a caixa de texto por UIA e manda Ctrl+V. **Nunca Enter.**
- **Converter para e Ferramentas:** ids `kConvertBase + i`, destino em `ss.convertTargets`. `StartConvert` copia `lv-stage.dll` e chama `LvStageRun`. As regras de onde cada ferramenta aparece estão no `CLAUDE.md` (`MakeToolsGroup`, `AddFolderTools`).
- **Armadilha:** no build 26300, `WM_USER+7` (CWM_GETISHELLBROWSER) volta nulo. `ViewFor` cai para `IShellWindows`.
- **Difícil:** itens desenhados pelo dono (WinRAR, 7-Zip), submenus preenchidos tarde (Enviar para, `IContextMenu2/3`) e o menu XAML da barra.
- **Nilesoft:** só desregistrado (`shell.exe -unregister -silent`). Desinstalar de vez só com a confirmação do dono.
- **Log de depuração:** `LoggingEnabled=1` na chave do mod e `python tools/test/dbwin.py`. Desligar depois.
