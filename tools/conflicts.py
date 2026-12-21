"""Lists where two or more mods act on the same thing inside the same process.

Usage: python tools/conflicts.py [--all]

For each mod it reads the processes (@include/@exclude) and what it intercepts:
API hooks (SetFunctionHook), symbol hooks (HookSymbols), Windows hooks
(SetWindowsHookEx), WinEvents and the window attributes it sets with
DwmSetWindowAttribute. It prints every item shared by mods that can run in the
same process, with the known arrangement that keeps them apart (KNOWN below).
An overlap without an arrangement is a NEW one: check it before installing.
The other mods enabled in Windhawk (the official ones, from ModsSource) are
read too, so an overlap between one of them and ours shows up as well.
Exit code 1 when there is a NEW overlap. Two enabled mods that do the same job
(REPLACES) are an AVISO: it's the owner's setting, not the code's, so it doesn't
stop the build.
"""
import pathlib
import re
import sys
import winreg

ROOT = pathlib.Path(__file__).resolve().parent.parent

# Overlaps already checked, and why they don't fight. Key: (kind, item).
KNOWN = {
    ("api", "GetSysColor"): "Desktop Marquee só muda a cor para o comctl32 e reconhece o Translucent Windows por cima dele",
    ("api", "GetSysColorBrush"): "idem GetSysColor",
    ("api", "ShowWindow"): "Explorer GPU só trata as janelas nativas da lista que ele substitui; o Run Dialog só a caixa Executar",
    ("api", "ShowWindowAsync"): "idem ShowWindow: o Explorer GPU só trata as janelas nativas da lista que ele substitui",
    ("api", "CreateWindowExW"): "Explorer GPU olha as janelas do Explorador; o Taskbar Styler, as da barra de tarefas",
    ("api", "LoadLibraryExW"): "os dois só observam o carregamento de DLLs da barra e repassam a chamada",
    ("api", "SetWindowPos"): "Explorer GPU só reposiciona as janelas nativas da lista",
    ("symbol", "taskbar.dll"): "Media Island e Taskbar Smooth Motion só se conectam em TrayUI::StartTaskbar, chamando o original antes; os outros símbolos são endereços lidos",
    ("symbol", "module"): "Taskbar Instant Reveal só intercepta TrayUI::SlideWindow; as Miniaturas (lv), CTaskBand/TaskbarHost e o Taskbar.View: nenhum símbolo em comum",
    ("hook", "WH_MOUSE_LL"): "cada um só observa o mouse e repassa (CallNextHookEx)",
    ("hook", "WH_KEYBOARD_LL"): "o Flip 3D só engole teclas com o alternador aberto (Alt+Tab); a Área de transferência só o V com o Win apertado, sem Alt, Ctrl nem Shift",
    ("hook", "WH_GETMESSAGE"): "cada um só observa as mensagens das suas janelas",
    ("hook", "WH_CALLWNDPROC"): "cada um só observa as mensagens das suas janelas",
    ("event", "EVENT_SYSTEM_FOREGROUND"): "só leitura",
    ("event", "EVENT_OBJECT_CREATE"): "só leitura",
    ("event", "EVENT_OBJECT_SHOW"): "só leitura",
    ("event", "EVENT_OBJECT_DESTROY"): "só leitura",
    ("event", "EVENT_OBJECT_LOCATIONCHANGE"): "só leitura",
    ("event", "EVENT_SYSTEM_MINIMIZESTART"): "só leitura",
    ("event", "EVENT_SYSTEM_MINIMIZEEND"): "só leitura",
    ("api", "loadLibraryExW"): "idem LoadLibraryExW",
    **{("api", f): "o File Explorer Styler só mexe com backgroundTranslucentEffect diferente de 'default' (o dono usa 'default'): os ganchos dele só repassam"
       for f in ("DrawThemeBackground", "DrawThemeBackgroundEx", "DwmExtendFrameIntoClientArea", "DwmSetWindowAttribute", "ExtTextOutW", "FillRect")},
    ("api", "TranslateAcceleratorW"): "o F1 Blocker só tira o F1; o Explorer GPU só trata os atalhos da lista dele",
    **{("api", f): "cada styler só olha as próprias janelas (as do Explorador, as da barra de tarefas)"
       for f in ("ixde", "pCreateWindowInBand", "pCreateWindowInBandEx")},
    ("api", "origFunc"): "só o nome da variável é igual: um tira o atalho do Hub de Comentários (RegisterHotKey), o outro o retângulo de foco (DrawFocusRect)",
    ("dwm", "DwmSetWindowAttribute"): "cada mod ajusta as próprias janelas; o Translucent Windows ignora as janelas dos mods lv (IsLvOwnedWindow)",
}

# A mod of ours that does the same job as another one: both enabled, the work is
# done twice (21/12: the window animated by two mods at once, "as janelas
# piscavam"). The original of a fork (<id> of <id>-lv / <id>-vsync) counts too.
REPLACES = {"window-motion-lv": ["windows-animations"]}


def processes(src):
    inc = re.findall(r"^// @include\s+(\S+)", src, re.M)
    exc = re.findall(r"^// @exclude\s+(\S+)", src, re.M)
    return [p.lower() for p in inc], [p.lower() for p in exc]


def shares_process(a, b):
    """Whether two mods can be loaded in the same process (windhawk.exe tool processes excluded)."""
    (ia, ea), (ib, eb) = a, b
    names = (set(ia) | set(ib)) - {"*", "windhawk.exe"}
    for name in names:
        in_a = ("*" in ia or name in ia) and name not in ea
        in_b = ("*" in ib or name in ib) and name not in eb
        if in_a and in_b:
            return True
    return "*" in ia and "*" in ib


def items(src):
    found = set()
    for m in re.finditer(r"SetFunctionHook\(\s*(?:reinterpret_cast<[^>]*>\(\s*|\(void\s*\*\)\s*)?&?(\w+)", src):
        name = re.sub(r"^p(KernelBase)?", "", m.group(1)) if m.group(1).startswith("pKernelBase") else m.group(1)
        if name not in ("entryPoint", "ptr", "invoke", "structureEvent"):
            found.add(("api", name))
    for m in re.finditer(r"HookSymbols\(\s*(\w+)", src):
        module = m.group(1).lower()
        if "taskbar" in module:
            found.add(("symbol", "taskbar.dll"))
        elif "twinui" in module:
            found.add(("symbol", "twinui.pcshell.dll"))
        else:
            found.add(("symbol", module))
    for m in re.finditer(r"SetWindowsHookExW?\(\s*(WH_\w+)", src):
        found.add(("hook", m.group(1)))
    for m in re.finditer(r"SetWinEventHook\(\s*(EVENT_\w+)", src):
        found.add(("event", m.group(1)))
    if "DwmSetWindowAttribute" in src:
        found.add(("dwm", "DwmSetWindowAttribute"))
    return found


def installed():
    """{id: source} of the enabled mods that aren't in this repository (the official ones)."""
    key = r"SOFTWARE\Windhawk\Engine\Mods"
    out = {}
    try:
        with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, key, 0, winreg.KEY_READ | winreg.KEY_WOW64_64KEY) as mods:
            for i in range(winreg.QueryInfoKey(mods)[0]):
                name = winreg.EnumKey(mods, i)
                with winreg.OpenKey(mods, name) as mod:
                    try:
                        if winreg.QueryValueEx(mod, "Disabled")[0]:
                            continue
                    except OSError:
                        pass
                f = pathlib.Path(r"C:\ProgramData\Windhawk\ModsSource") / f"{name}.wh.cpp"
                if f.exists():
                    out[name.removeprefix("local@")] = f.read_text(encoding="utf-8", errors="replace")
    except OSError:
        pass  # No Windhawk here: only the repository's mods.
    return out


def main():
    show_all = "--all" in sys.argv
    mods = {}
    for f in sorted((ROOT / "mods").glob("*/*.wh.cpp")):
        src = f.read_text(encoding="utf-8", errors="replace")
        mod_id = re.search(r"^// @id\s+(\S+)", src, re.M).group(1)
        mods[mod_id] = (processes(src), items(src))
    ours = list(mods)
    on = installed()
    doubles = [(m, o) for m in ours for o in REPLACES.get(m, []) + [re.sub(r"-(lv|vsync)$", "", m)] if o != m and o in on]
    for mod_id, src in on.items():
        if mod_id not in mods:
            mods[mod_id] = (processes(src), items(src))
    by_item = {}
    for mod_id, (_, its) in mods.items():
        for it in its:
            by_item.setdefault(it, []).append(mod_id)
    new = 0
    for mod_id, other in doubles:
        print(f"AVISO os dois ligados: {mod_id} faz o mesmo que {other} (desligar {other}, com o OK do dono)")
    for it, owners in sorted(by_item.items()):
        pairs = [(a, b) for i, a in enumerate(owners) for b in owners[i + 1:] if shares_process(mods[a][0], mods[b][0])]
        if not pairs:
            continue
        users = sorted({m for p in pairs for m in p})
        note = KNOWN.get(it)
        if note is None:
            new += 1
            print(f"NOVO  {it[0]:6} {it[1]:32} {', '.join(users)}")
        elif show_all:
            print(f"ok    {it[0]:6} {it[1]:32} {', '.join(users)}\n      -> {note}")
    print(f"\n{len(ours)} mods e {len(mods) - len(ours)} oficiais, {new} sobreposição(ões) nova(s)" +
          ("" if show_all else " (--all mostra as conhecidas)"))
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
