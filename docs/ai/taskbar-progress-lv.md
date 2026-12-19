# Progresso na ilha (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (481 linhas) · versão 1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Cópias do Explorer e downloads do navegador aparecem na Media Island, com a barra e o tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 448: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 450: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (20 funções): 72 ProgressSlot · 79 ProgressTable · 85 Job · 113 PidAlive · 122 ClaimSlot · 153 ReleaseSlot · 158 Copy · 164 Remaining · 175 Visible · 185 Publish · 240 JobFor · 247 OnState · 273 OnValue · 295 SetProgressValue_Hook · 301 SetProgressState_Hook · 308 ScanDownloads · 344 FormatSpeed · 357 WatchThread · 401 FindMethods · 420 LoadSettings · 424 Wh_ModInit · 460 Wh_ModUninit · 477 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 112 (Progresso na ilha — a mesma tabela do co) · `docs/TESTES.md`: 375 (Progresso na ilha 1.0 e capa ampliada (2) · `docs/HISTORICO.md`: 159 (Grupo F: Media Island — pronto)

<!-- /auto -->

## Notas

- **Como pega o progresso:** cria um TaskbarList pelo `DllGetClassObject` do ExplorerFrame e engancha `SetProgressValue`/`SetProgressState` (posições 9 e 10 da tabela de métodos). Roda no Explorer e nos navegadores (chrome, msedge, firefox, brave, opera, vivaldi), mas não nos processos filhos deles.
- Publica na tabela `Local\lv-convert-progress` (o contrato que a [Media Island](island-media-controls-lv.md) já lê): "Copiando arquivos" (OperationStatusWindow) ou "Baixando · <navegador>".
- **Falta:** o dono ver um download de verdade.

- **1.1 (19/12):** nome e velocidade do download pelo arquivo parcial mais novo na pasta Downloads
  (`.crdownload`, `.opdownload`, `.part`, `.partial`; "Unconfirmed …" ainda sem nome), medido a cada 1 s
  na linha de vigia (média móvel). Download que termina acima de 90% mostra "Pronto" por 4 s; erro
  mostra "Falhou" por 6 s e some (o "Erro · 100%" do Opera ficava preso para sempre). Pausado continua.
  Downloads em outra pasta ficam sem nome e sem velocidade (aparece o nome do app).
  Armadilha: o Windhawk não recarrega o mod num navegador já aberto; vale depois de reabrir o navegador.
