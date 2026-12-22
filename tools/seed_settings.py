"""Lista os valores padrão das configurações de um mod (o bloco
WindhawkModSettings), como o Windhawk os grava ao instalar pelo editor.

Uso: python tools/seed_settings.py mod.wh.cpp
Saída: uma linha por configuração, "nome<TAB>REG_DWORD|REG_SZ<TAB>valor".
Nomes aninhados ficam "pai.filho", como no Windhawk. Das listas, só a de um texto ("- jogos: [a.exe]" vira
"jogos[0]"); as vazias e as maiores são puladas (o dono pode ter tirado um item: ele voltaria).
"""

import re
import sys


def main(path):
    text = open(path, encoding="utf-8", errors="replace").read()
    m = re.search(r"// ==WindhawkModSettings==\s*/\*(.*?)\*/", text, re.S)
    if not m:
        return
    parents = {}
    options = None  # Indentação de um "$options:" aberto: os itens dele não são configurações.
    array = None  # Indentação de uma lista de objetos ("- - x:"): pulada inteira.
    for line in m.group(1).splitlines():
        opt = re.match(r"^( *)\$options:", line)
        if opt:
            options = len(opt.group(1))
            continue
        nested = re.match(r"^( *)- - ", line)
        if nested:
            array = len(nested.group(1))
            continue
        item = re.match(r"^( *)- ([A-Za-z_][\w]*):\s*(.*?)\s*$", line)
        if not item:
            continue
        indent, name, value = len(item.group(1)), item.group(2), item.group(3)
        if options is not None:
            if indent >= options:
                continue
            options = None
        if array is not None:
            if indent >= array:
                continue
            array = None
        parents = {k: v for k, v in parents.items() if k < indent}
        full = ".".join([parents[k] for k in sorted(parents)] + [name])
        if value == "":
            parents[indent] = name  # Um grupo: os filhos vêm indentados.
            continue
        if value.startswith("["):
            only = value.strip("[]").strip().strip("\"'")
            if only and "," not in only:
                print(f"{full}[0]\tREG_SZ\t{only}")
            continue
        if value in ("true", "false"):
            print(f"{full}\tREG_DWORD\t{1 if value == 'true' else 0}")
        elif re.fullmatch(r"-?\d+", value):
            print(f"{full}\tREG_DWORD\t{int(value) & 0xFFFFFFFF}")
        else:
            if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
                value = value[1:-1]
            print(f"{full}\tREG_SZ\t{value}")


if __name__ == "__main__":
    main(sys.argv[1])
