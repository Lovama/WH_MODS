# Progresso na ilha (lv) (`taskbar-progress-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/taskbar-progress/taskbar-progress-lv.wh.cpp` (352 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** Cópias do Explorer e downloads do navegador aparecem na Media Island, com a barra e o tempo que falta
- **Configurações** (2): `copies`, `downloads`
- **Ganchos e escutas** (2):
  - 319: `if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),`
  - 321: `!Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),`
- **Mapa** (17 funções): 68 ProgressSlot · 75 ProgressTable · 81 Job · 103 PidAlive · 112 ClaimSlot · 143 ReleaseSlot · 148 Copy · 154 Remaining · 166 Publish · 204 JobFor · 211 OnState · 225 OnValue · 246 SetProgressValue_Hook · 252 SetProgressState_Hook · 259 WatchThread · 272 FindMethods · 291 LoadSettings · 295 Wh_ModInit · 331 Wh_ModUninit · 348 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 112 (Progresso na ilha — a mesma tabela do co) · `docs/TESTES.md`: 375 (Progresso na ilha 1.0 e capa ampliada (2) · `docs/HISTORICO.md`: 132 (Grupo F: Media Island — pronto)

<!-- /auto -->

## Notas

- **Como pega o progresso:** cria um TaskbarList pelo `DllGetClassObject` do ExplorerFrame e engancha `SetProgressValue`/`SetProgressState` (posições 9 e 10 da tabela de métodos). Roda no Explorer e nos navegadores (chrome, msedge, firefox, brave, opera, vivaldi), mas não nos processos filhos deles.
- Publica na tabela `Local\lv-convert-progress` (o contrato que a [Media Island](island-media-controls-lv.md) já lê): "Copiando arquivos" (OperationStatusWindow) ou "Baixando · <navegador>".
- **Falta:** o dono ver um download de verdade.
