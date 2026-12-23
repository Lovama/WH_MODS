// lv: um processo só para cada mod de ferramenta (windhawk.exe -tool-mod). No Wh_ModInit, antes de tudo:
//   if (!LvToolAlone()) ExitProcess(1);
// Numa reinstalação espera o processo velho sair; se já há um rodando de vez, este desiste.
// O que vale é a trava existir, não quem a segura: a linha que a cria acaba logo (EntryPoint_Hook), e uma trava de
// linha morta deixa qualquer um passar. O objeto só some quando o processo dono termina (P-061).
inline bool LvToolAlone(DWORD ms = 10000) {
    static HANDLE held = nullptr;  // Aberta até o processo acabar.
    for (const ULONGLONG until = GetTickCount64() + ms;; Sleep(20)) {
        held = CreateMutexW(nullptr, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!held) return false;
        if (GetLastError() != ERROR_ALREADY_EXISTS) return true;
        CloseHandle(held);
        held = nullptr;
        if (GetTickCount64() >= until) return false;
    }
}
