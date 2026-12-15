"""Nomeia endereços de um DLL do Windows com os símbolos que o Windhawk já baixou.

O Windhawk guarda os PDBs dos módulos que algum mod engancha em
C:\\ProgramData\\Windhawk\\Engine\\Symbols\\<nome>.pdb\\<GUID+idade>\\ (Taskbar.View,
taskbar, explorer, ExplorerFrame...). Este script lê esse cache com o dbghelp do
Windows, sem baixar nada.

  python tools/test/simbolos.py <dll> <deslocamento hex> [...]
  python tools/test/simbolos.py <dll> -n <máscara> [...]   (ex.: -n *ShowDesktop*)
  python tools/test/simbolos.py C:\\Windows\\SystemApps\\MicrosoftWindows.Client.Core_cw5n1h2txyewy\\Taskbar.View.dll 21fc6 842f8

Uso típico: os deslocamentos de "Taskbar.View.dll+0x..." que o
tools/test/dumpstack.py mostra nas exceções guardadas de um dump completo.
"""
import ctypes
import os
import struct
import sys
import uuid
from ctypes import wintypes as w

CACHE = r"C:\ProgramData\Windhawk\Engine\Symbols"


def pdb_dir(dll):
    data = open(dll, "rb").read()
    i = data.find(b"RSDS")
    if i < 0:
        sys.exit("sem informação de PDB no DLL")
    guid = uuid.UUID(bytes_le=data[i + 4:i + 20])
    age = struct.unpack("<I", data[i + 20:i + 24])[0]
    name = data[i + 24:data.index(b"\0", i + 24)].decode()
    pasta = os.path.join(CACHE, os.path.basename(name),
                         guid.hex.upper() + format(age, "X"))
    if not os.path.isdir(pasta):
        sys.exit(f"o Windhawk não tem os símbolos desta versão: {pasta}")
    return pasta


class SymbolInfo(ctypes.Structure):
    _fields_ = [("SizeOfStruct", w.ULONG), ("TypeIndex", w.ULONG),
                ("Reserved", ctypes.c_uint64 * 2), ("Index", w.ULONG),
                ("Size", w.ULONG), ("ModBase", ctypes.c_uint64),
                ("Flags", w.ULONG), ("Value", ctypes.c_uint64),
                ("Address", ctypes.c_uint64), ("Register", w.ULONG),
                ("Scope", w.ULONG), ("Tag", w.ULONG), ("NameLen", w.ULONG),
                ("MaxNameLen", w.ULONG), ("Name", w.WCHAR * 2000)]


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    dll = sys.argv[1]
    dbg = ctypes.WinDLL(r"C:\Windows\System32\dbghelp.dll")
    proc = w.HANDLE(0x1234)  # processo de mentira: só lemos arquivos
    # UNDNAME | LOAD_LINES | NO_PROMPTS | FAIL_CRITICAL_ERRORS. Sem DEFERRED:
    # com carga adiada o dbghelp não abre o PDB em SymFromAddr.
    # Na busca por nome (-n) sem UNDNAME: o nome decorado vira o nome completo do Windhawk.
    dbg.SymSetOptions((0 if sys.argv[2] == "-n" else 0x2) | 0x10 | 0x80000 | 0x200)
    dbg.SymInitializeW.argtypes = [w.HANDLE, w.LPCWSTR, w.BOOL]
    if not dbg.SymInitializeW(proc, pdb_dir(dll), False):
        sys.exit("SymInitialize falhou")
    dbg.SymLoadModuleExW.restype = ctypes.c_uint64
    dbg.SymLoadModuleExW.argtypes = [w.HANDLE, w.HANDLE, w.LPCWSTR, w.LPCWSTR,
                                     ctypes.c_uint64, w.DWORD, ctypes.c_void_p, w.DWORD]
    base = 0x180000000
    if not dbg.SymLoadModuleExW(proc, None, dll, None, base, 0, None, 0) and ctypes.GetLastError():
        sys.exit(f"SymLoadModuleEx falhou ({ctypes.GetLastError()})")
    if sys.argv[2] == "-n":
        # Busca por nome: imprime o nome completo como o Windhawk espera no SYMBOL_HOOK.
        undec = ctypes.WinDLL(r"C:\Windows\System32\dbghelp.dll").UnDecorateSymbolNameW
        undec.argtypes = [w.LPCWSTR, w.LPWSTR, w.DWORD, w.DWORD]
        found = []
        cb_t = ctypes.WINFUNCTYPE(w.BOOL, ctypes.POINTER(SymbolInfo), w.ULONG, ctypes.c_void_p)

        def cb(info, size, ctx):
            raw = info.contents.Name[:info.contents.NameLen]
            out = ctypes.create_unicode_buffer(4000)
            name = out.value if undec(raw, out, 4000, 0x20000) else raw  # UNDNAME_NO_PTR64
            found.append((info.contents.Address - base, name))
            return True

        dbg.SymEnumSymbolsW.argtypes = [w.HANDLE, ctypes.c_uint64, w.LPCWSTR, cb_t, ctypes.c_void_p]
        for mask in sys.argv[3:]:
            dbg.SymEnumSymbolsW(proc, base, mask, cb_t(cb), None)
        for off, name in sorted(set(found), key=lambda x: x[1]):
            print(f"+0x{off:x}  {name}")
        return
    dbg.SymFromAddrW.argtypes = [w.HANDLE, ctypes.c_uint64,
                                 ctypes.POINTER(ctypes.c_uint64), ctypes.POINTER(SymbolInfo)]
    for off in sys.argv[2:]:
        info = SymbolInfo()
        info.SizeOfStruct = 88  # sizeof(SYMBOL_INFOW) com Name[1]
        info.MaxNameLen = 2000
        disp = ctypes.c_uint64()
        if dbg.SymFromAddrW(proc, base + int(off, 16), ctypes.byref(disp), ctypes.byref(info)):
            print(f"+0x{int(off, 16):x}  {info.Name}+0x{disp.value:x}")
        else:
            print(f"+0x{int(off, 16):x}  ? (erro {ctypes.GetLastError()})")


if __name__ == "__main__":
    main()
