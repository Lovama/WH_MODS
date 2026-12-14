# dbwin.py <segundos> [filtro...]: mostra o OutputDebugString (o Wh_Log dos mods) de todos os processos.
import ctypes, ctypes.wintypes as w, sys, time
k = ctypes.WinDLL('kernel32', use_last_error=True)
k.CreateEventW.restype = w.HANDLE; k.CreateFileMappingW.restype = w.HANDLE; k.MapViewOfFile.restype = ctypes.c_void_p
k.MapViewOfFile.argtypes = [w.HANDLE, w.DWORD, w.DWORD, w.DWORD, ctypes.c_size_t]
k.CreateFileMappingW.argtypes = [w.HANDLE, ctypes.c_void_p, w.DWORD, w.DWORD, w.DWORD, w.LPCWSTR]
k.WaitForSingleObject.argtypes = [w.HANDLE, w.DWORD]; k.SetEvent.argtypes = [w.HANDLE]
ready = k.CreateEventW(None, False, False, "DBWIN_BUFFER_READY")
data = k.CreateEventW(None, False, False, "DBWIN_DATA_READY")
m = k.CreateFileMappingW(w.HANDLE(-1), None, 4, 0, 4096, "DBWIN_BUFFER")
view = k.MapViewOfFile(m, 4, 0, 0, 4096)
end = time.time() + float(sys.argv[1])
k.SetEvent(ready)
while time.time() < end:
    if k.WaitForSingleObject(data, 200) == 0:
        pid = ctypes.c_uint32.from_address(view).value
        msg = ctypes.string_at(view + 4).decode('mbcs', 'replace')
        if any(s in msg for s in sys.argv[2:]) or len(sys.argv) == 2: print(pid, msg.rstrip(), flush=True)
        k.SetEvent(ready)
