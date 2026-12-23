# Luzes RGB (lv) (`rgb-lights-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/rgb-lights/rgb-lights-lv.wh.cpp` (778 linhas) · versão 1.0.2 · roda em `windhawk.exe`
- **O que faz:** Apaga as luzes das memórias e da placa de vídeo ao ligar o PC; os modos ficam aqui, sem abrir o OpenRGB
- **Configurações** (22): `mode`, `off`, `static`, `breathing`, `rainbow`, `dim`, `off`, `static`, `breathing`, `rainbow`, `dim`, `color`, `dim`, `speed`, `slow`, `medium`, `fast`, `slow`, `medium`, `fast`, `ram`, `gpu`
- **Ganchos e escutas** (1):
  - 738: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (43 funções): 97 LvToolAlone · 115 LvHandlerFailed · 142 LvThreadJob · 148 LvThreadStart · 164 LvThread · 184 Mode · 186 Settings · 194 Role · 199 GetString · 208 ReadSettings · 232 Scale · 239 Hue · 258 ModeInfo · 266 Controller · 274 Reader · 302 Writer · 317 Sdk · 505 OpenRgbDir · 511 StopServer · 519 StartServer · 547 FindMode · 554 PickSpeed · 559 UseMode · 570 ApplyTo · 597 Animate · 621 ApplyOnce · 672 Work · 686 LvPowerSubscribe · 692 OnPower · 697 KeepAlive · 702 EntryPoint_Hook · 706 IsWindhawkProcess · 716 Wh_ModInit · 743 Wh_ModAfterInit · 767 Wh_ModSettingsChanged · 771 Wh_ModUninit
- **Citado em:** `docs/TESTES-antigos.md`: 518 (Luzes RGB (lv) 1.0 (2026-12-15): `rgb-li)

<!-- /auto -->

## Notas

Para que serve: apagar as luzes das 2 memórias (TeamGroup T-Force Delta, controlador ENE no SMBus) e da
Palit RTX 3060 LHR ao ligar o PC, e trocar o modo pelas configurações do Windhawk, sem abrir o OpenRGB.

**Decisões do dono (15/12):** só as configurações do Windhawk (sem cartão nem ícone na bandeja); modos
Desligado (padrão), Cor fixa, Respirar, Arco-íris, Escurecido; motor = OpenRGB portátil oficial.

**Como funciona**
- Mod de ferramenta (processo `windhawk.exe -tool-mod`, 32 bits, elevado como o Windhawk: o PawnIO precisa
  de administrador). Molde: `lv-fundo`.
- Motor: OpenRGB 1.1 portátil em `%LOCALAPPDATA%\Programs\OpenRGB` (baixado de codeberg.org/OpenRGB,
  `OpenRGB_1.1_Windows_64_8e16de2.zip`, sha256 6329172…8a172a, sem assinatura). O mod abre
  `OpenRGB.exe --server --server-port 6743 --noautoconnect --config <pasta>\config`, sem janela, e fala o
  protocolo SDK versão 3 (o servidor é v6 e aceita). Só toca controladores do tipo DRAM (1) e GPU (2).
- `config\OpenRGB.json`: todos os detectores desligados menos **"ENE SMBus DRAM"** e **"Nvidia NvAPI
  Illumination"** (é este, não o "Palit GeForce RTX 3060 LHR", que acha a placa). Assim a detecção leva ~1 s
  e não abre a porta COM7 da fita Skydimo nem o mouse G305. Sem essa pasta o OpenRGB cria uma com tudo
  ligado (funciona, mais lento, e mexe nos outros aparelhos).
- Modos das memórias (hardware): Off, Static (+cor), Breathing (+cor, velocidade 4 lenta … 0 rápida),
  Spectrum Cycle. A placa só tem Off e Direct: em Respirar e Arco-íris o mod pinta a cor dela pelo relógio
  (QPC), ~30 vezes/s (é I2C, não um quadro de tela), com o servidor aberto. Nos outros modos o servidor
  fecha depois de uma resposta do servidor + 1 s (fechar logo perdia as escritas).
- Reaplica ao mudar as configurações e ao voltar da suspensão (`RegisterSuspendResumeNotification`).

**Armadilhas**
- O modo "ativo" que o servidor mostra para as ENE logo ao abrir é sempre 6 (Rainbow): não é lido do
  hardware. Conferir a luz olhando o PC.
- A tarefa agendada antiga "OpenRGB Server" apontava para `C:\Program Files\OpenRGB\OpenRGB.exe`, que
  não existe mais (falhava a cada logon): removida, cópia em `backups/tarefa-OpenRGB-Server-20261215.xml`.
- O Skydimo tem o próprio OpenRGB (`C:\Program Files\Skydimo\plugins\extension.openrgb_bridge`), na
  porta 6742; o nosso usa 6743 para não brigar.
- O `tools/verify.sh` dava "NÃO carregou" para mods de ferramenta (o `tasklist /m` e o PowerShell 5 não
  enxergam DLLs dentro do `windhawk.exe` de 32 bits): corrigido em 15/12, ele pergunta ao PowerShell 7.

**Testar:** `python tools/test/dbwin.py 45 rgb` e reinstalar; o log mostra ENE DRAM ×2, Palit e
"Aplicado em 3 aparelho(s) de 3".
- **1.0.1 (21/12):** desligar memória e placa no meio de Respirar ou Arco-íris agora fecha o motor (o OpenRGB ficava
  aberto).
- **1.0.2 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
