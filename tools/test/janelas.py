"""Vazamento por janela do Explorer: abre e fecha N janelas (Win+E, no Explorer principal) e mede memória privada,
alças, GDI e USER do Explorer antes e depois; imprime o que cada janela deixou. 20/12: com o File Explorer Styler
1.7.2 dava +16 MB e +450 alças por janela; corrigido dá ~0,7 MB e ~63 (o próprio Windows). Para achar o mod culpado:
python tools/versoes.py desligar <id>, esperar ~6 s, medir, ligar de novo. Uso: python tools/test/janelas.py [N=10]."""
import ctypes, time, sys, subprocess
from ctypes import wintypes as w
import tela
tela.livre()
u=ctypes.windll.user32; k=ctypes.windll.kernel32; psapi=ctypes.windll.psapi
N=int(sys.argv[1]) if len(sys.argv)>1 else 10
def shell_pid():
    pid=w.DWORD(); u.GetWindowThreadProcessId(u.GetShellWindow(), ctypes.byref(pid)); return pid.value
class PMC(ctypes.Structure):
    _fields_=[('cb',w.DWORD),('pf',w.DWORD)]+[(n,ctypes.c_size_t) for n in ('peak_ws','ws','qppp','qpp','qpnp','qnp','pagefile','peak_pf','private')]
def measure(pid):
    h=k.OpenProcess(0x1000|0x0400,False,pid)
    pmc=PMC(); pmc.cb=ctypes.sizeof(pmc); psapi.GetProcessMemoryInfo(h,ctypes.byref(pmc),pmc.cb)
    hc=w.DWORD(); k.GetProcessHandleCount(h,ctypes.byref(hc))
    gdi=u.GetGuiResources(h,0); usr=u.GetGuiResources(h,1); k.CloseHandle(h)
    return pmc.private/2**20, hc.value, gdi, usr
def key(vk,up=False): u.keybd_event(vk,0,2 if up else 0,0)
EnumProc=ctypes.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
def cabinets(pid):
    out=[]
    def cb(h,l):
        buf=ctypes.create_unicode_buffer(64); u.GetClassNameW(h,buf,64); p=w.DWORD(); u.GetWindowThreadProcessId(h,ctypes.byref(p))
        # Só as visíveis: o Windows guarda uma janela pronta e escondida, e é ela que o primeiro Win+E mostra.
        if buf.value=='CabinetWClass' and p.value==pid and u.IsWindowVisible(h): out.append(h)
        return True
    u.EnumWindows(EnumProc(cb),0); return out
pid=shell_pid(); before=set(cabinets(pid))
m0=measure(pid); print('antes  %.1f MB, %d alças, %d GDI, %d USER'%m0, flush=True)
for i in range(N):
    key(0x5B); key(0x45); key(0x45,True); key(0x5B,True)
    t=time.time(); new=[]
    while time.time()-t<6:
        new=[h for h in cabinets(pid) if h not in before]
        if new: break
        time.sleep(0.1)
    time.sleep(2.0)
    if not new: print('o Win+E não abriu janela: a conta não vale')
    for h in new: u.PostMessageW(h,0x10,0,0)
    time.sleep(1.5)
time.sleep(4)
left=set(cabinets(pid))-before
if left: print(len(left),'janela(s) deste teste não fecharam: a conta não vale')
m1=measure(pid); print('depois %.1f MB, %d alças, %d GDI, %d USER'%m1)
print('por janela: %+.2f MB, %+.1f alças, %+.1f GDI, %+.1f USER'%tuple((b-a)/N for a,b in zip(m0,m1)))
