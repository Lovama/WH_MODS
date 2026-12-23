# Context Menu (lv) (`context-menu-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/context-menu/context-menu-lv.wh.cpp` (5439 linhas) · versão 1.0-lv.27 · roda em `explorer.exe` · x86-64
- **O que faz:** Menu do botão direito em vidro desfocado ao vivo, desenhado pela GPU no Explorer, na área de trabalho e na barra de tarefas: animações suaves, itens organizados
- **Configurações** (11): `iconRow`, `groupPrograms`, `animate`, `glass`, `askAssistants`, `terminalHere`, `quickNew`, `convert`, `tools`, `folderColor`, `powerCard`
- **Ganchos e escutas** (3):
  - 5381: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenuEx), reinterpret_cast<void*>(TrackPopupMenu`
  - 5383: `Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenu), reinterpret_cast<void*>(TrackPopupMenu_H`
  - 5387: `Wh_SetFunctionHook(exitDialog, reinterpret_cast<void*>(ExitWindowsDialog_Hook),`
- **Mapa** (198 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/context-menu/context-menu-lv.wh.cpp`): 112 LvHandlerFailed · 145 LvThreadStart · 161 LvThread · 293 LvGfxNew · 367 LvThemeValue · 427 LvGlassUse · 482 LvGlassScreen · 495 LvGlassWatchScreen · 525 LvGlassJoinAccess · 541 LvGlassLook · 575 LvGlassProbe · 609 LvGlassDiffers · 792 LvGlassFrame · 4157 ExitWindowsDialog_Hook · 4281 RuntimeKey · 4935 RunLoop · 5133 RunMenu · 5336 TrackPopupMenuEx_Hook · 5343 TrackPopupMenu_Hook · 5366 Wh_ModInit · 5394 Wh_ModUninit · 5435 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 248 (Alt+F4 → cartão Desligar (20/12)) · `docs/TESTES.md`: 173 (Context Menu (lv) lv.19: Lixeira (2026-1) · `docs/TESTES-antigos.md`: 160 (context-menu-lv 1.0-lv.1 (substitui o Ni), 175 (context-menu-lv 1.0-lv.12 + lv-convert 1), 206 (context-menu-lv 1.0-lv.13 + explorer-gpu), 223 (Conexões (2026-12-12): Tema, Espiar com ), 248 (Ferramentas (2026-12-13): context-menu-l), 309 (Conversor: caber em um tamanho, juntar v), 550 (Context Menu (lv) 1.0-lv.18 e Bolinha su) · `docs/HISTORICO.md`: 80 (Grupo B: Conversor (lv-convert.cpp, cont)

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
- **lv.21 (20/12): Desligar de vidro (ideia 58).** Gancho no `ExitWindowsDialog` do shell32 (ordinal 60, importado
  pelo explorer.exe): o Alt+F4 na área de trabalho ou na barra abre o cartão `power` do lv-stage (`StartStage`,
  sem conversor aquecido) no lugar da caixa "Desligar o Windows". Mantém a caixa do Windows quando: a chave
  `powerCard` está desligada, falta o `lv-stage.dll`, ou há atualização esperando reiniciar
  (`...\WindowsUpdate\Auto Update\RebootRequired`: a caixa do Windows oferece "Atualizar e desligar"). Alt+F4 de
  novo com o cartão aberto: o foco volta a ele. Testado com `WM_CLOSE` na `Shell_TrayWnd` (abre igual ao Alt+F4):
  180 fps, primeiro plano, Esc fecha. `WM_CLOSE` no `Progman` não abre nada (o Alt+F4 de verdade fica no TESTES).
- **lv.22 (21/12): o cartão também com atualização esperando (pedido do dono, ideia 61).** O gancho não cai mais
  na caixa do Windows quando existe a `RebootRequired`: o próprio cartão mostra a linha "Instalar a atualização
  ao desligar ou reiniciar" (ver a ficha do lv-convert). A caixa do Windows fica só para `powerCard` desligada ou
  sem `lv-stage.dll`. Instalado: verify OK; `WM_CLOSE` na `Shell_TrayWnd` → cartão em primeiro plano, Esc fecha.
- **lv.23 (21/12): o vidro novo** (peça `lv-vidro`, até 180 quadros/s, só quando algo muda atrás do menu). O menu tem a
  própria captura (`g_capLife`): o `LvGlassFrame(0, false)` depois do `RunLoop` avisa que não há menu na tela, e o primeiro
  quadro depois de abrir é sempre desenhado. Falta ver o vidro na tela (TESTES).
- **lv.24 (22/12): Cor da pasta (ideia 71).** Com só pastas selecionadas, o submenu **Cor da pasta** (8 cores e Padrão, cada
  linha com a pasta naquela cor). O ícone é o de pasta do próprio Windows (`imageres.dll,-3`) tingido pela luz de cada ponto
  (`TintedFolder`), num .ico com 10 tamanhos em `%LOCALAPPDATA%\lv-pastas`, feito no primeiro uso. A pasta aponta para ele pelo
  `desktop.ini` (`SHGetSetFolderCustomSettings`, o mesmo que Propriedades → Personalizar): a cor fica mesmo sem o mod.
  O ícone que ela tinha (Downloads tem o dele) fica guardado no mesmo `desktop.ini`, em `[LvCor] Antes`, e Padrão o devolve; as datas
  da pasta não mudam (a ordem "mais novo primeiro" fica). Configuração `folderColor`. **Medido:** 16 a 35 ms por pasta; a lista
  do Explorer GPU aberta troca na hora. Falta ver o submenu na tela.
- **lv.25 (22/12): Cor da pasta dentro de Ferramentas, e a cor aparece na hora (P-038).** O grupo vai no fim de Ferramentas, depois de um
  separador (com as ferramentas desligadas, volta ao primeiro nível). `ForgetFolderPreview` pede a prévia da pasta uma vez à força
  (`IThumbnailCache`, `WTS_FORCEEXTRACTION`): é o que joga fora a prévia amarela guardada, em todos os tamanhos. Visto na tela: pasta com
  arquivos, ícones grandes, verde em menos de 2 s.
- Para fotografar o menu: a janela de vidro não sai em captura; pôr `glass` = 0 na configuração por alguns segundos e devolver.
- **lv.26 (23/12): devolve a placa de vídeo ao ser desligado ou trocado (P-047).** Faltava aqui o `Commit` depois de soltar os visuais: cada versão nova
  deixava uma placa viva no Explorer até ele reiniciar. Se algo ainda a segura, ela fica de propósito (P-048). Medido: 210 linhas do driver antes e
  depois de instalar.
- **lv.27 (23/12):**
  - Trocar o mod com um menu aberto ou sumindo, um "Novo" voando ou um terminal abrindo: o descarregamento fecha o menu e espera (`InUse`, P-062).
  - As listas de menus e voos que estão acabando têm trava: cada janela do Explorer tem a própria linha de execução.
  - "Novo" numa pasta que recusa (só administrador): antes não acontecia nada; agora a janela do Windows avisa ou pede (`CreateWithRequest`).
  - **Medido (`menu.ps1`):** do nosso lado, 12 a 18 ms por abertura (a primeira depois de o Explorer nascer, ~125 ms, quase tudo os ícones do Iniciar). Do clique ao
    menu: fundo 47 ms, pasta 62 ms, arquivo .txt ~200 ms; a diferença é o próprio Windows montando o menu.
