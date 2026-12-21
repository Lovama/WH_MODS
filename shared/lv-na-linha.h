// lv: roda uma função na linha de execução de uma janela, a partir do LAÇO DE MENSAGENS dela, e espera acabar.
//   LvOnWindowThread(janela, [](void* p) { ... }, p, &rodou, 200)
// Devolve true se a função rodou sem exceção. "rodou" diz se ela chegou a começar. O número é quanto esperar por uma
// linha ocupada antes de nem tentar (0: tenta de qualquer jeito; o descarregamento do mod usa 0). Mais um número limita
// a espera pela vez da função: só para um gancho que roda na partida do Explorer, quando a outra linha pode estar
// esperando pela nossa. Depois dele a função não roda mais.
//
// O RunFromWindowThread de costume dos mods do Windhawk roda a função dentro de um SendMessage. A linha da barra de
// tarefas atende mensagens enviadas também no MEIO do layout do XAML: com a barra escondida, cada mudança de largura
// da bandeja chama ShowWindow/SetWindowPos lá de dentro (TrayUI::InvisibleUnhide). Tirar um elemento da barra nessa
// hora deixava o laço do XAML com um filho já destruído e o Explorer caía (P-020). A mensagem postada só sai pelo
// laço de mensagens, nunca dentro de um layout. De quebra, ali o COM pode chamar outros processos (dentro de um
// SendMessage ele recusa: RPC_E_CANTCALLOUT_ININPUTSYNCCALL).
struct LvThreadCall {
    void (*proc)(void*);
    void* param;
    HANDLE done;
    bool ran = false, ok = false;
};

inline UINT LvThreadCallMessage() {
    static const UINT message = RegisterWindowMessageW(L"LvOnWindowThread");
    return message;
}

inline LRESULT CALLBACK LvThreadCallHook(int code, WPARAM wParam, LPARAM lParam) {
    auto msg = reinterpret_cast<MSG*>(lParam);
    // O wParam da mensagem é o endereço deste gancho: a cópia desta peça em outro mod não atende as nossas.
    if (code == HC_ACTION && (wParam & PM_REMOVE) && msg->message == LvThreadCallMessage() &&
        msg->wParam == reinterpret_cast<WPARAM>(&LvThreadCallHook)) {
        auto call = reinterpret_cast<LvThreadCall*>(msg->lParam);
        *msg = {};
        call->ran = true;
        try {
            call->proc(call->param);
            call->ok = true;
        } catch (...) {
            Wh_Log(L"exception in a call on another thread");
        }
        SetEvent(call->done);  // Daqui em diante "call" pode não existir mais.
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

inline bool LvOnWindowThread(HWND hwnd, void (*proc)(void*), void* param, bool* ran = nullptr, UINT probeMs = 200,
                             DWORD waitMs = INFINITE) {
    if (ran) *ran = false;
    const DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        if (ran) *ran = true;
        try {
            proc(param);
            return true;
        } catch (...) {
            Wh_Log(L"exception in a call on this thread");
            return false;
        }
    }
    if (probeMs && !SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, probeMs, nullptr)) {
        Wh_Log(L"the window's thread is busy");
        return false;
    }
    LvThreadCall call{proc, param, CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    HANDLE waits[2] = {call.done, OpenThread(SYNCHRONIZE, FALSE, tid)};
    // Enquanto espera, atende as mensagens enviadas às janelas desta linha: a outra pode estar esperando por elas.
    auto wait = [&waits](DWORD ms) {
        const ULONGLONG until = GetTickCount64() + ms;
        for (;;) {
            const ULONGLONG now = GetTickCount64();
            const DWORD left = ms == INFINITE ? INFINITE : now < until ? static_cast<DWORD>(until - now) : 0;
            const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, left, QS_SENDMESSAGE, 0);
            if (r == WAIT_FAILED) return WaitForMultipleObjects(2, waits, FALSE, left);
            if (r != WAIT_OBJECT_0 + 2) return r;
            MSG m;
            PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
        }
    };
    HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid) : nullptr;
    // Para a linha, e não para a janela: uma mensagem de janela some se a janela for destruída antes.
    if (hook && PostThreadMessageW(tid, LvThreadCallMessage(), reinterpret_cast<WPARAM>(&LvThreadCallHook),
                                   reinterpret_cast<LPARAM>(&call))) {
        wait(waitMs);
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
        // O evento é sinalizado de dentro do gancho: antes de voltar (e, quem sabe, descarregar esta DLL), espera a
        // linha sair dele. Ela só responde a uma mensagem enviada depois de voltar ao seu laço.
        HWND alive = IsWindow(hwnd) ? hwnd : nullptr;
        if (!alive) {
            EnumThreadWindows(tid, [](HWND h, LPARAM out) -> BOOL {
                *reinterpret_cast<HWND*>(out) = h;
                return FALSE;
            }, reinterpret_cast<LPARAM>(&alive));
        }
        if (alive) SendMessageTimeoutW(alive, WM_NULL, 0, 0, SMTO_NORMAL, 5000, nullptr);
        if (call.ran) wait(INFINITE);  // O limite acabou com ela já rodando: "call" é desta pilha.
    }
    if (waits[1]) CloseHandle(waits[1]);
    if (call.done) CloseHandle(call.done);
    if (ran) *ran = call.ran;
    return call.ok;
}
