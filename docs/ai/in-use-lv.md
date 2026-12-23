# Em uso (lv) (`in-use-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/in-use/in-use-lv.wh.cpp` (447 linhas) · versão 1.0.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Quando o Windows não deixa ejetar um pendrive ou apagar um arquivo, mostra quem está usando e deixa fechar
- **Configurações** (2): `eject`, `fileInUse`
- **Ganchos e escutas** (4):
  - 394: `HWINEVENTHOOK hooks[2] = {SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, OnWinEve`
  - 396: `SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, OnWinEvent,`
  - 398: `if (!hooks[0] || !hooks[1]) Wh_Log(L"arquivo em uso: SetWinEventHook falhou (%lu)", GetLastError());`
  - 424: `if (!target || !Wh_SetFunctionHook(target, detour, orig)) Wh_Log(L"gancho falhou: %S", name);`
- **Mapa** (20 funções): 69 Expand · 79 CardJob · 84 CardThread · 102 StartLocks · 158 DeviceNumber · 164 LettersUnder · 217 HandleEject · 241 EjectW_Hook · 244 EjectExW_Hook · 249 RemoveW_Hook · 252 RemoveExW_Hook · 265 IsInUseTitle · 273 SelectionOf · 300 SourceSelection · 353 InUseThread · 370 OnWinEvent · 391 WatchThread · 410 LoadSettings · 415 Wh_ModInit · 436 Wh_ModUninit · 447 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 137 (Em uso — lv-stage.dll e o modo disco do ) · `docs/TESTES-antigos.md`: 344 (Em uso (lv) 1.0 e "Quem está usando o di) · `docs/HISTORICO.md`: 121 (Grupo D: Em uso (mod novo `in-use-lv`, e)

<!-- /auto -->

## Notas

- **Divisão:** o mod só detecta; o cartão é o `locks` do lv-stage (`converter/tools/locks.inc`, ficha [lv-convert](lv-convert.md)).
- **Ejetar:** ganchos em `CM_Request_Device_Eject(_Ex)W` e `CM_Query_And_Remove_SubTree(_Ex)W`. Se o aparelho tem uma letra de disco embaixo (SetupDi + `IOCTL_STORAGE_GET_DEVICE_NUMBER` + `CM_Get_Parent`), o pedido vai com espaço para o motivo, sem o aviso do Windows. Se for recusado, abre `locks` com `E:\` (modo disco: evento 225 do Kernel-PnP, programas que rodam do disco, alças abertas por `lv-convert --handles E` num processo à parte, porque perguntar o nome de um pipe síncrono trava).
- **Arquivo em Uso:** um WinEvent na `OperationStatusWindow` com título "Arquivo em Uso"/"Pasta em Uso"/"File In Use". O cartão abre ao lado (`--beside`) com a seleção da pasta de origem e fecha junto com o diálogo.
- **Falta:** o dono ejetar um pendrive em uso de verdade (não há pendrive aqui).
- **1.0.1 (21/12):** o WinEvent do "Arquivo em Uso" virou dois ganchos (criar/mostrar/esconder e mudança de nome). O
  intervalo antigo incluía foco, seleção e cada mudança de posição, que o Explorer manda aos montes.
