// lv: fecha uma captura do Windows (WGC) sem prender quem pediu. O serviço de captura pode travar sozinho (P-071, 23/12): o Close()
// nunca volta, e a linha que o chamou para com ele (era a do Flip 3D: o Alt+Tab sumia até reiniciar o PC).
//   LvCaptureClose(std::move(session), std::move(pool), 1000)   fecha numa linha só para isso e espera no máximo isso; false: não voltou
//   LvCaptureStuck()   uma captura está fechando há mais de 2 s: não volta mais, e as próximas podem prender também
//   LvToolReborn()     só em mod de ferramenta (precisa de lv-processo): abre um processo novo igual a este e encerra este
// Teste: com o evento "lv-captura-presa" existindo (tools/test/captura_presa.py), todo fechamento fica preso.
inline std::atomic<int> g_lvCapturesClosing{0};
inline std::atomic<ULONGLONG> g_lvCaptureSince{0};

template <class Session, class Pool>
struct LvCaptureJob {
    Session session;
    Pool pool;
    static DWORD WINAPI Run(void* param) {
        auto* job = static_cast<LvCaptureJob*>(param);
        const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (HANDLE test = OpenEventW(SYNCHRONIZE, FALSE, L"lv-captura-presa")) WaitForSingleObject(test, INFINITE);
        try { if (job->session) job->session.Close(); } catch (...) {}
        try { if (job->pool) job->pool.Close(); } catch (...) {}
        delete job;
        g_lvCapturesClosing--;
        if (SUCCEEDED(com)) CoUninitialize();
        return 0;
    }
};

template <class Session, class Pool>
bool LvCaptureClose(Session session, Pool pool, DWORD wait) {
    if (!session && !pool) return true;
    using Job = LvCaptureJob<Session, Pool>;
    auto* job = new Job{std::move(session), std::move(pool)};
    if (g_lvCapturesClosing++ == 0) g_lvCaptureSince = GetTickCount64();
    HANDLE thread = CreateThread(nullptr, 0, Job::Run, job, 0, nullptr);
    if (!thread) return Job::Run(job), true;
    const bool closed = wait && WaitForSingleObject(thread, wait) == WAIT_OBJECT_0;
    CloseHandle(thread);
    return closed;
}

inline bool LvCaptureStuck() {
    return g_lvCapturesClosing && GetTickCount64() - g_lvCaptureSince > 2000;
}

inline void LvToolReborn() {
    wchar_t path[MAX_PATH], line[MAX_PATH + 100];
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return;
    swprintf_s(line, L"\"%s\" -tool-mod \"%s\"", path, WH_MOD_ID);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(path, line, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi)) return;
    LvHandlerFailed(L"captura presa no Windows: processo novo", 0, 0);  // Para o saude.py contar.
    TerminateProcess(GetCurrentProcess(), 1);  // A linha presa não deixaria sair de outro jeito.
}
