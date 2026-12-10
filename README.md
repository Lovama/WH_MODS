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
- `TESTES.md`: o checklist de cada mod.

## Mods
| Nosso mod | Base | Estado |
|---|---|---|
| `alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp` (`alt-tab-flip-3d-vsync`) | alt-tab-flip-3d 1.8.0 | instalado, 180 FPS confirmado |
| `island-media-controls/island-media-controls-lv.wh.cpp` (`island-media-controls-lv`) | island-media-controls 1.0.0 | em desenvolvimento |

## Como instalar ou atualizar um mod nosso
1. `tools/check.sh <arquivo>` precisa terminar em `ok`.
2. No Windhawk, desative o mod original.
3. Na primeira vez, use **Create a New Mod**. Nas próximas, abra o nosso
   mod e clique em **Edit**. Cole o arquivo inteiro, clique em
   **Compilar Mod** e ative o mod.
4. Teste os cenários do `TESTES.md` e mande o log (DbgViewMini) e prints.
5. Para voltar atrás, desative o nosso e reative o original.
