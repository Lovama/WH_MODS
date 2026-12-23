"""Leitor (lv): o que o build precisa fora do compilador, e o lugar dele no Windows.

  python tools/leitor_registro.py                  registra o Leitor como opção para .md (só HKCU) e no Menu Iniciar
  python tools/leitor_registro.py --tirar          desfaz o registro
  python tools/leitor_registro.py --iids <WebView2.h> <saída>   os identificadores das interfaces, para o MinGW
  python tools/leitor_registro.py --icone <.ico> <.exe>         põe o ícone dentro do .exe
  python tools/leitor_registro.py --desenhar <.ico>             redesenha o ícone (precisa do Pillow)

O Windows não deixa um programa se pôr como padrão: o dono escolhe uma vez em "Abrir com > Escolher outro aplicativo
> Leitor > Sempre". O registro só acrescenta: a lista de quem abre .md continua a mesma.
"""
import ctypes
import os
import re
import struct
import subprocess
import sys
import winreg

EXE = os.path.expandvars(r'%LOCALAPPDATA%\Programs\lv-leitor\lv-leitor.exe')
PROG = 'Lovama.Leitor.md'
EXTS = ('.md', '.markdown', '.mdown', '.mkd')
CLASSES = r'Software\Classes'


def iids(header, out):
    text = open(header, encoding='utf-8', errors='replace').read()
    lines = ['// Gerado por tools/leitor_registro.py --iids; não editar.']
    for uuid, name in re.findall(r'MIDL_INTERFACE\("([0-9A-Fa-f-]{36})"\)\s+(\w+)\s*:', text):
        a, b, c, d, e = uuid.split('-')
        tail = ', '.join('0x' + (d + e)[i:i + 2] for i in range(0, 16, 2))
        lines.append(f'__CRT_UUID_DECL({name}, 0x{a}, 0x{b}, 0x{c}, {tail})')
    open(out, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')


def icon(ico, exe):
    data = open(ico, 'rb').read()
    count = struct.unpack_from('<HHH', data)[2]
    k = ctypes.WinDLL('kernel32', use_last_error=True)
    k.BeginUpdateResourceW.argtypes = [ctypes.c_wchar_p, ctypes.c_int]
    k.BeginUpdateResourceW.restype = ctypes.c_void_p
    k.UpdateResourceW.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_ushort, ctypes.c_char_p,
                                  ctypes.c_uint]
    k.EndUpdateResourceW.argtypes = [ctypes.c_void_p, ctypes.c_int]
    h = k.BeginUpdateResourceW(exe, False)
    if not h:
        raise ctypes.WinError(ctypes.get_last_error())
    group = struct.pack('<HHH', 0, 1, count)
    for i in range(count):
        entry = struct.unpack_from('<BBBBHHII', data, 6 + 16 * i)
        image = data[entry[7]:entry[7] + entry[6]]
        group += struct.pack('<BBBBHHIH', *entry[:7], i + 1)
        if not k.UpdateResourceW(h, 3, i + 1, 0, image, len(image)):
            raise ctypes.WinError(ctypes.get_last_error())
    if not k.UpdateResourceW(h, 14, 1, 0, group, len(group)) or not k.EndUpdateResourceW(h, False):
        raise ctypes.WinError(ctypes.get_last_error())


def draw(ico):
    """Uma página escura com linhas de texto cor de areia, sem nada claro."""
    from PIL import Image, ImageDraw
    images = []
    for size in (16, 20, 24, 32, 48, 64, 256):
        s = size * 4
        im = Image.new('RGBA', (s, s))
        d = ImageDraw.Draw(im)
        u = s / 16
        d.rounded_rectangle((2 * u, .8 * u, 14 * u, 15.2 * u), 2 * u, fill='#2a2219', outline='#6d5c43',
                            width=max(1, int(.5 * u)))
        for y, x, color in ((4, 9, '#d9a55c'), (6.9, 11.4, '#cbb994'), (9.3, 11.4, '#cbb994'), (11.7, 8.6, '#cbb994')):
            d.rounded_rectangle((4.6 * u, (y - .55) * u, x * u, (y + .55) * u), .5 * u, fill=color)
        images.append(im.resize((size, size), Image.LANCZOS))
    images[-1].save(ico, sizes=[i.size for i in images], append_images=images[:-1])


def put(path, name, value):
    with winreg.CreateKeyEx(winreg.HKEY_CURRENT_USER, path) as k:
        winreg.SetValueEx(k, name, 0, winreg.REG_SZ, value)


def drop(path):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, path) as k:
            subs = [winreg.EnumKey(k, i) for i in range(winreg.QueryInfoKey(k)[0])]
        for s in subs:
            drop(path + '\\' + s)
        winreg.DeleteKey(winreg.HKEY_CURRENT_USER, path)
    except FileNotFoundError:
        pass


def notify():
    ctypes.windll.shell32.SHChangeNotify(0x08000000, 0, None, None)  # SHCNE_ASSOCCHANGED


def shortcut(make):
    """O atalho no Menu Iniciar."""
    link = os.path.expandvars(r'%APPDATA%\Microsoft\Windows\Start Menu\Programs\Leitor.lnk')
    if not make:
        if os.path.exists(link):
            os.remove(link)
        return
    script = ('$s=(New-Object -ComObject WScript.Shell).CreateShortcut($env:LV_LINK);$s.TargetPath=$env:LV_EXE;'
              '$s.Description="Lê .md com temas escuros";$s.Save()')
    subprocess.run(['powershell', '-NoProfile', '-Command', script], check=True, env={**os.environ, 'LV_LINK': link, 'LV_EXE': EXE})


def register():
    if not os.path.exists(EXE):
        sys.exit('falta instalar: tools/build-leitor.sh')
    command = f'"{EXE}" "%1"'
    put(rf'{CLASSES}\{PROG}', '', 'Documento Markdown')
    put(rf'{CLASSES}\{PROG}\DefaultIcon', '', f'{EXE},0')
    put(rf'{CLASSES}\{PROG}\shell\open\command', '', command)
    app = rf'{CLASSES}\Applications\lv-leitor.exe'
    put(app, 'FriendlyAppName', 'Leitor')
    put(rf'{app}\shell\open\command', '', command)
    put(rf'{app}\DefaultIcon', '', f'{EXE},0')
    caps = r'Software\Lovama\Leitor\Capabilities'
    put(caps, 'ApplicationName', 'Leitor')
    put(caps, 'ApplicationDescription', 'Lê .md com temas escuros')
    put(r'Software\RegisteredApplications', 'Lovama.Leitor', caps)
    for e in EXTS:
        put(rf'{app}\SupportedTypes', e, '')
        put(rf'{caps}\FileAssociations', e, PROG)
        put(rf'{CLASSES}\{e}\OpenWithProgids', PROG, '')
    shortcut(True)
    notify()
    print('registrado; falta o dono escolher o Leitor em "Abrir com > Sempre"')


def unregister():
    drop(rf'{CLASSES}\{PROG}')
    drop(rf'{CLASSES}\Applications\lv-leitor.exe')
    drop(r'Software\Lovama\Leitor\Capabilities')
    for path, name in [(r'Software\RegisteredApplications', 'Lovama.Leitor')] + [
            (rf'{CLASSES}\{e}\OpenWithProgids', PROG) for e in EXTS]:
        try:
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER, path, 0, winreg.KEY_SET_VALUE) as k:
                winreg.DeleteValue(k, name)
        except FileNotFoundError:
            pass
    shortcut(False)
    notify()
    print('registro desfeito')


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    a = sys.argv[1:]
    if not a:
        register()
    elif a[0] == '--tirar':
        unregister()
    elif a[0] == '--iids' and len(a) == 3:
        iids(a[1], a[2])
    elif a[0] == '--icone' and len(a) == 3:
        icon(a[1], a[2])
    elif a[0] == '--desenhar' and len(a) == 2:
        draw(a[1])
    else:
        sys.exit(__doc__)
