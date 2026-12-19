"""Confere se os mods originais (de onde os forks lv saíram) têm versão nova
no repositório oficial do Windhawk.

Uso: python tools/upstream-check.py [--diff ID | --guardar]

Para cada fork, compara a versão em que ele se baseia (o começo da @version,
antes do "-lv"/"-vsync") com a do arquivo atual em
github.com/ramensoftware/windhawk-mods. Só lê; não grava nada.
--diff ID mostra o que mudou no original desde a cópia em upstream/ (quando há).
--guardar grava em upstream/ os originais que faltam (só se a versão oficial for a base do fork).
"""

import difflib
import re
import sys
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RAW = "https://raw.githubusercontent.com/ramensoftware/windhawk-mods/main/mods/{}.wh.cpp"

# fork -> original(is)
FORKS = {
    "mods/center-new-windows/center-new-windows-lv.wh.cpp": ["center-new-windows"],
    "mods/alt-tab-flip-3d/alt-tab-flip-3d-vsync.wh.cpp": ["alt-tab-flip-3d"],
    "mods/desktop-marquee-fade/desktop-marquee-fade-lv.wh.cpp": ["desktop-marquee-fade"],
    "mods/explorer-gpu/explorer-gpu-lv.wh.cpp": ["gpu-accelerated-explorer-view",
                                                 "confirm-closing-multiple-explorer-tabs"],
    "mods/island-media-controls/island-media-controls-lv.wh.cpp": ["island-media-controls"],
    "mods/magic-pointer/magic-pointer-lv.wh.cpp": ["magic-pointer"],
    "mods/modern-run-dialog-ui/modern-run-dialog-ui-lv.wh.cpp": ["modern-run-dialog-ui"],
    "mods/taskbar-autohide-instant-show/taskbar-autohide-instant-show-vsync.wh.cpp": ["taskbar-autohide-instant-show"],
    "mods/instant-taskbar-thumbnail-previews/instant-taskbar-thumbnail-previews-lv.wh.cpp": ["instant-taskbar-thumbnail-previews"],
    "mods/translucent-windows/translucent-windows-lv.wh.cpp": ["translucent-windows"],
    "mods/windows-11-taskbar-styler/windows-11-taskbar-styler-lv.wh.cpp": ["windows-11-taskbar-styler"],
}


def field(text, name):
    m = re.search(r"^// @" + name + r"\s+(\S+)", text, re.M)
    return m.group(1) if m else ""


def vkey(v):
    return [int(x) if x.isdigit() else 0 for x in re.split(r"[.]", v)]


def fetch(mod_id):
    req = urllib.request.Request(RAW.format(mod_id), headers={"User-Agent": "upstream-check"})
    with urllib.request.urlopen(req, timeout=20) as r:
        return r.read().decode("utf-8", "replace")


def local_upstream(mod_id):
    p = ROOT / "upstream" / f"{mod_id}.wh.cpp"
    return p.read_text(encoding="utf-8", errors="replace") if p.exists() else None


def main():
    if len(sys.argv) == 3 and sys.argv[1] == "--diff":
        mod_id = sys.argv[2]
        old, new = local_upstream(mod_id), fetch(mod_id).replace("\r\n", "\n")
        old = old.replace("\r\n", "\n") if old is not None else None  # CRLF/LF não é mudança
        if old is None:
            print(f"sem cópia em upstream/{mod_id}.wh.cpp para comparar")
            return 1
        sys.stdout.writelines(difflib.unified_diff(old.splitlines(True), new.splitlines(True),
                                                   f"upstream/{mod_id}", f"oficial/{mod_id}"))
        return 0
    if len(sys.argv) == 2 and sys.argv[1] == "--guardar":
        # Guarda em upstream/ o original de cada fork que ainda não tem cópia, só quando a versão oficial
        # é exatamente a base do fork (senão a cópia não seria a base e a mistura sairia errada).
        for fork, originals in FORKS.items():
            base = field((ROOT / fork).read_text(encoding="utf-8", errors="replace"), "version").split("-")[0]
            for mod_id in originals:
                if local_upstream(mod_id) is not None:
                    continue
                text = fetch(mod_id)
                if field(text, "version") == base:
                    (ROOT / "upstream" / f"{mod_id}.wh.cpp").write_text(text, encoding="utf-8", newline="")
                    print(f"guardado: upstream/{mod_id}.wh.cpp ({base})")
                else:
                    print(f"{mod_id}: oficial {field(text, 'version')} ≠ base {base}; não guardado")
        return 0
    news = 0
    for fork, originals in FORKS.items():
        text = (ROOT / fork).read_text(encoding="utf-8", errors="replace")
        base = field(text, "version").split("-")[0]
        for mod_id in originals:
            copy = local_upstream(mod_id)
            ours = field(copy, "version") if copy else base
            try:
                theirs = field(fetch(mod_id), "version")
            except Exception as e:  # noqa: BLE001
                print(f"{mod_id:42} {ours:>8}  ?  ({e})")
                continue
            newer = vkey(theirs) > vkey(ours)
            news += newer
            print(f"{mod_id:42} {ours:>8} -> {theirs:<8} {'NOVA VERSÃO' if newer else 'em dia'}")
    print(f"\n{news} original(is) com versão nova" if news else "\ntodos os originais em dia")
    return 0


if __name__ == "__main__":
    sys.exit(main())
