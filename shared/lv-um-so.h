// lv: um Explorer só. Pastas em processo separado, ou um Explorer aberto como administrador, carregam o mod
// outra vez, e dois cartões iguais apareceriam um sobre o outro. A linha do cartão começa com
//   LvOnlyOne one;
//   if (!one.Wait(L"Local\\lv-<nome>", g_quit)) return;
// e só segue no processo dono; se ele sair (ou cair), o próximo assume. Enquanto espera, o mod não tem janela
// (g_osdWnd nulo) e os ganchos têm de deixar as teclas passar.
struct LvOnlyOne {
    HANDLE mutex = nullptr;

    bool Wait(const wchar_t* name, HANDLE quit) {
        mutex = CreateMutexW(nullptr, FALSE, name);
        if (!mutex) mutex = OpenMutexW(SYNCHRONIZE, FALSE, name);  // Criado por um Explorer de administrador.
        if (!mutex) return true;
        const HANDLE waits[2] = {quit, mutex};
        if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0) return true;
        CloseHandle(mutex);
        mutex = nullptr;
        return false;
    }
    ~LvOnlyOne() {
        if (!mutex) return;
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
};
