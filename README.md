# Windhawk mods (versões próprias)

Os mods oficiais ficam como estão. Só mexemos onde há algo a corrigir ou
melhorar, e juntamos dois mods só quando eles brigam pela mesma coisa.

## Regras
- **Tudo a 180 FPS** no monitor de 179,961 Hz (G-SYNC, RTX 3060 12 GB):
  animações presas ao vsync, sem timers de 60 Hz, movimento uniforme.
- **Qualidade máxima** (sombras, filtros, desfoque), porque a GPU dá conta com
  folga.
- **Antes de mudar um mod,** perguntar o que o usuário quer mudar nele.
- **Uma mudança por vez,** testada e aprovada antes da próxima.

## Pastas
- `_upstream/`: cópia do original de cada mod que modificamos, na versão
  em que nos baseamos. Serve para comparar e para trazer as atualizações
  oficiais para a nossa versão.
- `<mod>/`: a nossa versão, com ID próprio e versão `-lv.N`.
- `tools/check.sh`: confere as configurações (YAML) e compila com o
  compilador do próprio Windhawk.
- `tools/build-converter.sh`: compila e instala o `lv-convert.exe` (o
  conversor do menu "Converter para").
- `TESTES.md`: o checklist de cada mod.

## Mods
| Nosso mod | Base | Estado |
|---|---|---|
| `alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (`alt-tab-flip-3d-vsync`) | alt-tab-flip-3d 1.8.0 | vsync.2 instalado (180 FPS confirmado); vsync.4 aprovado (troca sem piscada); vsync.5 minimizadas saem e voltam pelo botão da barra, aguardando teste |
| `island-media-controls/island-media-controls-lv.wh.cpp` (`island-media-controls-lv`) | island-media-controls 1.0.15 | lv.11 instalado; lv.12 (ilha encaixada na bandeja com DockLike) aguardando teste |
| `explorer-gpu/explorer-gpu-lv.wh.cpp` (`explorer-gpu-lv`) | gpu-accelerated-explorer-view 1.1.1 + confirm-closing-multiple-explorer-tabs 1.1.1 | lv.5 instalado |
| `modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp` (`modern-run-dialog-ui-lv`) | modern-run-dialog-ui 7.0.1.0 | lv.2 instalado; lv.5 (opaco, mouse instantâneo, rolagem suave) aguardando teste |
| `desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp` (`desktop-marquee-fade-lv`) | desktop-marquee-fade 1.0.0 | lv.1 (cor de acento no retângulo e no fade) aguardando teste |
| `magic-pointer/magic-pointer-lv.wh.cpp` (`magic-pointer-lv`) | magic-pointer 1.0.5 | lv.4 instalado, aguardando teste |
| `context-menu/context-menu-lv.wh.cpp` (`context-menu-lv`) | novo (substitui o Nilesoft Shell) | lv.8 aprovado; lv.12 (Converter para + Mais opções… + palco animado desenhado dentro do Explorer, 180 fps) instalado, aguardando teste |
| `converter/lv-convert.cpp` (`lv-convert.exe`) | próprio, chamado pelo context-menu-lv | 1.3 (conversor sem janela + lv-stage.dll: o palco roda no Explorer) instalado em `%LOCALAPPDATA%\Programs\lv-convert`, aguardando teste |
| `taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp` (`taskbar-autohide-instant-show-vsync`) | taskbar-autohide-instant-show 2.2 | vsync.1 instalado |
| `taskbar-smooth-motion/taskbar-smooth-motion-lv.wh.cpp` (`taskbar-smooth-motion-lv`) | próprio | lv.1 instalado |
| `window-motion/window-motion-lv.wh.cpp` (`window-motion-lv`) | próprio | lv.5 instalado (desativado) |
| `windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp` (`windows-11-taskbar-styler-lv`) | windows-11-taskbar-styler 1.11.2 | lv.4 instalado |

## Como instalar ou atualizar um mod nosso
1. `tools/check.sh <arquivo>` precisa terminar em `ok`.
2. No Windhawk, desative o mod original.
3. Na primeira vez, use **Create a New Mod**. Nas próximas, abra o nosso
   mod e clique em **Edit**. Cole o arquivo inteiro, clique em
   **Compilar Mod** e ative o mod.
4. Teste os cenários do `TESTES.md` e mande o log (DbgViewMini) e prints.
5. Para voltar atrás, desative o nosso e reative o original.

## Nomes das páginas (2026-12-12)

Todos os forks têm nome curto com (lv), descrição e página em português e crédito ao autor original. Só mudam os textos; versão e código são os mesmos (exceto Media Island lv.12).
