////////////////////////////////////////////////////////////////////////////////
// "Quem está usando?" (destino `locks`): os programas que seguram um arquivo ou uma pasta, pelo Restart
// Manager do Windows (o mesmo que os instaladores usam), atualizados sozinhos a cada 0,6 s. "Fechar" pede
// com educação (WM_CLOSE: o programa ainda pergunta se quer salvar); se em 4 s ele não fechou, o botão
// vira "Forçar". Explorer, serviços e processos do sistema não têm botão.
// Modo disco (a raiz de um disco, como "E:\\"; o mod in-use-lv abre assim quando o Windows recusa ejetar):
// as alças abertas de todos os processos que dá para ler (NtQuerySystemInformation), os programas que
// rodam do disco e quem recusou a ejeção (evento 225 do Kernel-PnP). O Explorer ganha "Fechar janelas"
// (as pastas abertas no disco).

struct LockFound {
    DWORD pid = 0;
    FILETIME start{};
    std::wstring app, detail, exe;
    int type = 0;  // RM_APP_TYPE.
    ComPtr<IWICBitmap> icon;
    bool folders = false;  // Modo disco, Explorer: o botão fecha as janelas abertas no disco.
    bool veto = false;     // Recusou a ejeção (o evento do Windows).
};

struct LockShared {
    std::mutex m;
    std::vector<LockFound> found;
    std::atomic<int> generation{0};
    std::atomic<bool> stop{false}, ready{false}, scanning{false};
    size_t files = 0;
    bool truncated = false, failed = false;
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ~LockShared() {
        if (wake) CloseHandle(wake);
    }
};

// Os arquivos de uma pasta (sem seguir atalhos de pasta), até `cap`.
void CollectFiles(const std::wstring& path, std::vector<std::wstring>& out, size_t cap, bool& truncated,
                  const std::atomic<bool>* stop = nullptr) {
    const DWORD a = GetFileAttributesW(path.c_str());
    if (a == INVALID_FILE_ATTRIBUTES) return;
    if (!(a & FILE_ATTRIBUTE_DIRECTORY)) {
        out.push_back(path);
        return;
    }
    std::vector<std::wstring> dirs{path};
    while (!dirs.empty()) {
        if (stop && *stop) return;
        const std::wstring dir = dirs.back();
        dirs.pop_back();
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                    FIND_FIRST_EX_LARGE_FETCH);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
            const std::wstring full = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) dirs.push_back(full);
            } else {
                out.push_back(full);
                if (out.size() >= cap) {
                    truncated = true;
                    FindClose(h);
                    return;
                }
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
}

std::wstring ProcessPath(DWORD pid) {
    std::wstring out;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t buf[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(buf);
        if (QueryFullProcessImageNameW(p, 0, buf, &n)) out.assign(buf, n);
        CloseHandle(p);
    }
    return out;
}

bool IsDriveRoot(const std::wstring& p) {
    return (p.size() == 2 || (p.size() == 3 && (p[2] == L'\\' || p[2] == L'/'))) && iswalpha(p[0]) && p[1] == L':';
}

// "HDD (E:)": o nome do volume e a letra.
std::wstring DriveText(wchar_t letter) {
    const std::wstring root = std::wstring(1, letter) + L":\\";
    wchar_t label[MAX_PATH + 1] = {};
    GetVolumeInformationW(root.c_str(), label, MAX_PATH, nullptr, nullptr, nullptr, nullptr, 0);
    const std::wstring name = label[0] ? label : GetDriveTypeW(root.c_str()) == DRIVE_REMOVABLE ? L"Pendrive" : L"Disco";
    return name + L" (" + std::wstring(1, letter) + L":)";
}

// "\\Device\\HarddiskVolume3\\x" → "C:\\x".
std::wstring DosPath(const std::wstring& device) {
    if (device.size() < 2 || device[0] != L'\\' || device[1] == L'\\') return device;
    wchar_t target[MAX_PATH];
    for (wchar_t d = L'A'; d <= L'Z'; d++) {
        const wchar_t name[3] = {d, L':', 0};
        if (!QueryDosDeviceW(name, target, MAX_PATH)) continue;
        const size_t n = wcslen(target);
        if (device.size() > n && !_wcsnicmp(device.c_str(), target, n) && device[n] == L'\\') return name + device.substr(n);
    }
    return device;
}

// Quem recusou a última ejeção (até 2 min atrás): o evento 225 do Kernel-PnP ("o aplicativo X com o
// processo N impediu a remoção"). O registro é legível pelo usuário interativo.
bool VetoFromLog(DWORD& pid, std::wstring& image) {
    pid = 0;
    image.clear();
    EVT_HANDLE q = EvtQuery(nullptr, L"Microsoft-Windows-Kernel-PnP/Configuration",
                            L"*[System[(EventID=225) and TimeCreated[timediff(@SystemTime) <= 120000]]]",
                            EvtQueryChannelPath | EvtQueryReverseDirection);
    if (!q) return false;
    EVT_HANDLE ev = nullptr;
    DWORD got = 0;
    std::wstring xml;
    if (EvtNext(q, 1, &ev, 0, 0, &got) && got) {
        DWORD used = 0, props = 0;
        EvtRender(nullptr, ev, EvtRenderEventXml, 0, nullptr, &used, &props);
        std::vector<wchar_t> buf(used / sizeof(wchar_t) + 2);
        if (EvtRender(nullptr, ev, EvtRenderEventXml, DWORD(buf.size() * sizeof(wchar_t)), buf.data(), &used, &props))
            xml = buf.data();
        EvtClose(ev);
    }
    EvtClose(q);
    // <Data Name='ProcessId'>1234</Data>: os nomes por segurança (um número em "Process…", um caminho).
    for (size_t at = 0; (at = xml.find(L"<Data Name=", at)) != std::wstring::npos;) {
        const size_t q1 = at + 11, q2 = xml.find(xml[q1], q1 + 1);
        const size_t gt = xml.find(L'>', q2), end = xml.find(L"</Data>", gt);
        if (q2 == std::wstring::npos || gt == std::wstring::npos || end == std::wstring::npos) break;
        const std::wstring name = Lower(xml.substr(q1 + 1, q2 - q1 - 1)), value = xml.substr(gt + 1, end - gt - 1);
        at = end;
        const bool digits = !value.empty() && std::all_of(value.begin(), value.end(), [](wchar_t c) { return iswdigit(c); });
        if (!pid && digits && name.find(L"process") != std::wstring::npos) pid = DWORD(_wtoi(value.c_str()));
        else if (image.empty() && (value.rfind(L"\\Device\\", 0) == 0 || value.find(L":\\") == 1)) image = DosPath(value);
    }
    if (pid) Log(L"quem usa: o Windows registrou a recusa: PID %lu %ls", pid, image.c_str());
    return pid != 0;
}

// As alças abertas (de arquivo) no disco, por processo. Lê a tabela de alças do sistema e pergunta o
// caminho de cada alça de arquivo que dá para copiar. Qualquer pergunta sobre um pipe síncrono com
// leitura pendente trava (até o modo do arquivo), e os consoles têm vários: por isso a varredura roda
// num processo ajudante (`lv-convert.exe --handles E`), nunca no Explorer. Cada pergunta vai para uma
// linha auxiliar com 50 ms de limite; se passar, a linha fica para trás (morre com o ajudante) e o
// objeto não é perguntado de novo. As respostas ficam guardadas entre uma volta e outra.
struct SysHandle {
    PVOID object;
    ULONG_PTR pid;
    ULONG_PTR value;
    ULONG access;
    USHORT backTrace;
    USHORT typeIndex;
    ULONG attributes;
    ULONG reserved;
};
struct SysHandles {
    ULONG_PTR count;
    ULONG_PTR reserved;
    SysHandle handles[1];
};

struct PathAsker {
    HANDLE go = CreateEventW(nullptr, FALSE, FALSE, nullptr), done = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE h = nullptr;
    DWORD n = 0;
    std::vector<wchar_t> buf = std::vector<wchar_t>(32768);
    std::atomic<bool> quit{false};
    ~PathAsker() {
        CloseHandle(go);
        CloseHandle(done);
    }
    static std::shared_ptr<PathAsker> Start() {
        auto a = std::make_shared<PathAsker>();
        Detached([a] {
            for (;;) {
                WaitForSingleObject(a->go, INFINITE);
                if (a->quit) break;
                a->n = GetFinalPathNameByHandleW(a->h, a->buf.data(), DWORD(a->buf.size()),
                                                 FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
                CloseHandle(a->h);
                if (a->quit) break;  // Ficou para trás: ninguém espera mais.
                SetEvent(a->done);
            }
        });
        return a;
    }
};

struct HandleCache {
    std::map<std::tuple<PVOID, DWORD, ULONG_PTR>, std::wstring> known;  // "" = fora do disco ou sem nome.
    std::vector<PVOID> stuck;
    int abandoned = 0;
    bool off = false;  // Travou demais: daqui em diante só os programas do disco.
    DWORD skip = 0;    // O próprio ajudante.
    USHORT fileType = 0xFFFF;
};

// Quantos arquivos cada processo tem abertos no disco, e um deles.
void ScanHandles(HandleCache& cache, wchar_t letter, const std::atomic<bool>& stop,
                 std::map<DWORD, std::pair<size_t, std::wstring>>& byPid) {
    using QueryFn = LONG(NTAPI*)(ULONG, PVOID, ULONG, PULONG);
    static auto query = reinterpret_cast<QueryFn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQuerySystemInformation"));
    if (!query || cache.off) return;
    // O tipo "File": o índice muda entre versões do Windows; vem de uma alça nossa.
    HANDLE mine = INVALID_HANDLE_VALUE;
    if (cache.fileType == 0xFFFF) {
        wchar_t self[MAX_PATH];
        GetModuleFileNameW(nullptr, self, MAX_PATH);
        mine = CreateFileW(self, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    }
    std::vector<BYTE> buf(8 << 20);
    for (int tries = 0; tries < 5; tries++) {
        ULONG need = 0;
        const LONG st = query(64 /* SystemExtendedHandleInformation */, buf.data(), ULONG(buf.size()), &need);
        if (st == LONG(0xC0000004)) {
            buf.resize(std::max<size_t>(buf.size() * 2, need + (1 << 20)));
            continue;
        }
        if (st < 0) buf.clear();
        break;
    }
    const auto* table = buf.size() >= sizeof(SysHandles) ? reinterpret_cast<const SysHandles*>(buf.data()) : nullptr;
    const DWORD me = GetCurrentProcessId();
    if (mine != INVALID_HANDLE_VALUE) {
        for (ULONG_PTR i = 0; table && i < table->count; i++)
            if (table->handles[i].pid == me && table->handles[i].value == reinterpret_cast<ULONG_PTR>(mine)) {
                cache.fileType = table->handles[i].typeIndex;
                break;
            }
        CloseHandle(mine);
    }
    if (!table || cache.fileType == 0xFFFF) return;
    const std::wstring prefix = std::wstring(L"\\\\?\\") + letter + L":";
    std::map<DWORD, HANDLE> procs;
    std::shared_ptr<PathAsker> asker;
    decltype(cache.known) seen;
    for (ULONG_PTR i = 0; i < table->count && !stop; i++) {
        const SysHandle& h = table->handles[i];
        if (h.typeIndex != cache.fileType || h.pid <= 4 || h.pid == cache.skip) continue;
        if (std::find(cache.stuck.begin(), cache.stuck.end(), h.object) != cache.stuck.end()) continue;
        const DWORD pid = DWORD(h.pid);
        const auto key = std::make_tuple(h.object, pid, h.value);
        auto known = cache.known.find(key);
        std::wstring path;
        if (known != cache.known.end()) {
            path = known->second;
        } else {
            auto it = procs.find(pid);
            if (it == procs.end())
                it = procs.emplace(pid, pid == me ? GetCurrentProcess() : OpenProcess(PROCESS_DUP_HANDLE, FALSE, pid)).first;
            HANDLE dup = nullptr;
            if (!it->second || !DuplicateHandle(it->second, reinterpret_cast<HANDLE>(h.value), GetCurrentProcess(), &dup, 0,
                                                FALSE, DUPLICATE_SAME_ACCESS))
                continue;
            if (!asker) asker = PathAsker::Start();
            asker->h = dup;
            SetEvent(asker->go);
            if (WaitForSingleObject(asker->done, 50) != WAIT_OBJECT_0) {
                asker->quit = true;  // A linha fecha a cópia quando voltar.
                asker.reset();
                cache.stuck.push_back(h.object);
                if (++cache.abandoned >= 200) {
                    cache.off = true;
                    Log(L"quem usa: alças que não respondem; continua só com os programas do disco");
                    break;
                }
                continue;
            }
            const DWORD n = asker->n;
            if (n && n < asker->buf.size() && n >= prefix.size() && !_wcsnicmp(asker->buf.data(), prefix.c_str(), prefix.size()))
                path.assign(asker->buf.data() + 4, n - 4);
        }
        seen.emplace(key, path);
        if (path.empty()) continue;
        auto& e = byPid[pid];
        if (!e.first++) e.second = path;
    }
    if (asker) {
        asker->quit = true;
        SetEvent(asker->go);
    }
    for (auto& [pid, ph] : procs)
        if (ph && pid != me) CloseHandle(ph);
    if (!stop) cache.known = std::move(seen);  // Só as alças que ainda existem.
}

std::string Narrow(const std::wstring& w) {
    std::string out(WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr), 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), out.data(), int(out.size()), nullptr, nullptr);
    return out;
}
std::wstring Widen(const std::string& u) {
    std::wstring out(MultiByteToWideChar(CP_UTF8, 0, u.data(), int(u.size()), nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, u.data(), int(u.size()), out.data(), int(out.size()));
    return out;
}

// O ajudante: a cada volta escreve no stdout "pid\tquantos\tum caminho" por processo e uma linha vazia.
// Sai quando o Explorer fecha o pipe (a escrita falha) ou quando o cartão o encerra.
int HandleHelper(wchar_t letter) {
    letter = wchar_t(towupper(letter));
    if (letter < L'A' || letter > L'Z') return 2;
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    HandleCache cache;
    cache.skip = GetCurrentProcessId();
    std::atomic<bool> stop{false};
    for (;;) {
        std::map<DWORD, std::pair<size_t, std::wstring>> uses;
        ScanHandles(cache, letter, stop, uses);
        std::wstring text;
        for (auto& [pid, u] : uses) text += std::to_wstring(pid) + L"\t" + std::to_wstring(u.first) + L"\t" + u.second + L"\n";
        text += cache.off ? L"-\n\n" : text.empty() ? L"\n\n" : L"\n";  // Ninguém: o bloco vazio também termina agora.
        const std::string utf8 = Narrow(text);
        DWORD wrote = 0;
        if (!WriteFile(out, utf8.data(), DWORD(utf8.size()), &wrote, nullptr)) return 0;
        Sleep(1200);
    }
}

// O lado do cartão: abre o ajudante com um pipe (só essa alça é herdada) e lê o último bloco.
struct HandleFeed {
    HANDLE proc = nullptr, read = nullptr;
    std::string pending;
    bool Start(wchar_t letter) {
        wchar_t exe[MAX_PATH];
        ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-convert.exe", exe, MAX_PATH);
        if (GetFileAttributesW(exe) == INVALID_FILE_ATTRIBUTES) return false;
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        HANDLE write = nullptr;
        if (!CreatePipe(&read, &write, &sa, 1 << 16)) return false;
        SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0);
        SIZE_T size = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
        std::vector<BYTE> attrs(size);
        auto* list = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrs.data());
        bool ok = InitializeProcThreadAttributeList(list, 1, 0, &size) &&
                  UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, &write, sizeof(write), nullptr, nullptr);
        STARTUPINFOEXW si{};
        si.StartupInfo.cb = sizeof(si);
        si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        si.StartupInfo.hStdOutput = write;
        si.lpAttributeList = list;
        std::wstring cmd = Quote(exe) + L" --handles " + std::wstring(1, letter);
        PROCESS_INFORMATION pi{};
        ok = ok && CreateProcessW(exe, cmd.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW,
                                  nullptr, nullptr, &si.StartupInfo, &pi);
        if (ok) {
            CloseHandle(pi.hThread);
            proc = pi.hProcess;
        } else {
            Log(L"quem usa: não abriu o ajudante (%lu)", GetLastError());
        }
        DeleteProcThreadAttributeList(list);
        CloseHandle(write);
        return ok;
    }
    // true: chegou um bloco novo em `uses`. `off`: o ajudante desistiu das alças.
    bool Read(std::map<DWORD, std::pair<size_t, std::wstring>>& uses, bool& off) {
        DWORD avail = 0;
        if (!read || !PeekNamedPipe(read, nullptr, 0, nullptr, &avail, nullptr) || !avail) return false;
        std::string chunk(avail, 0);
        DWORD got = 0;
        if (!ReadFile(read, chunk.data(), avail, &got, nullptr)) return false;
        pending.append(chunk.data(), got);
        size_t end = pending.rfind("\n\n");
        if (end == std::string::npos) return false;
        size_t start = pending.rfind("\n\n", end ? end - 1 : 0);
        start = start == std::string::npos || start >= end ? 0 : start + 2;
        const std::wstring block = Widen(pending.substr(start, end - start + 1));
        pending.erase(0, end + 2);
        uses.clear();
        size_t at = 0;
        while (at < block.size()) {
            size_t nl = block.find(L'\n', at);
            if (nl == std::wstring::npos) nl = block.size();
            const std::wstring line = block.substr(at, nl - at);
            at = nl + 1;
            if (line == L"-") off = true;
            const size_t t1 = line.find(L'\t'), t2 = t1 == std::wstring::npos ? t1 : line.find(L'\t', t1 + 1);
            if (t2 == std::wstring::npos) continue;
            uses[DWORD(_wtoi(line.c_str()))] = {size_t(_wtoi(line.c_str() + t1 + 1)), line.substr(t2 + 1)};
        }
        return true;
    }
    ~HandleFeed() {
        if (proc) {
            TerminateProcess(proc, 0);
            CloseHandle(proc);
        }
        if (read) CloseHandle(read);
    }
};

std::wstring FileDescription(const std::wstring& exe) {
    static const PROPERTYKEY kDescription{{0x0CEF7D53, 0xFA64, 0x11D1, {0xA2, 0x03, 0x00, 0x00, 0xF8, 0x1F, 0xED, 0xEE}}, 3};
    ComPtr<IShellItem2> item;
    PWSTR text = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHCreateItemFromParsingName(exe.c_str(), nullptr, IID_PPV_ARGS(&item))) &&
        SUCCEEDED(item->GetString(kDescription, &text)) && text) {
        out = text;
        CoTaskMemFree(text);
    }
    return out;
}

void DiskPoller(std::shared_ptr<LockShared> sh, wchar_t letter, int iconPx) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
        DWORD vetoPid = 0;
        std::wstring vetoImage;
        VetoFromLog(vetoPid, vetoImage);
        const std::wstring root = std::wstring(1, letter) + L":\\";
        std::vector<std::pair<std::wstring, ComPtr<IWICBitmap>>> icons;
        std::map<std::wstring, std::wstring> names;
        HandleFeed feed;
        const bool fed = feed.Start(letter);
        bool off = !fed, gotHandles = false;
        std::map<DWORD, std::pair<size_t, std::wstring>> uses;
        const double opened = NowMs();
        double last = -1e9;
        int logged = 0;
        while (!sh->stop) {
            const bool fresh = feed.Read(uses, off);
            gotHandles |= fresh;
            if (!gotHandles && !off && NowMs() - opened > 15000) {
                off = true;  // O ajudante não respondeu: segue sem as alças.
                Log(L"quem usa: o ajudante não respondeu em 15 s");
            }
            if (!fresh && NowMs() - last < 1500) {
                WaitForSingleObject(sh->wake, 150);
                continue;
            }
            last = NowMs();
            const double t0 = NowMs();
            std::vector<LockFound> found;
            std::vector<DWORD> running;
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            if (snap != INVALID_HANDLE_VALUE) {
                PROCESSENTRY32W pe{sizeof(pe)};
                for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
                    const std::wstring exe = ProcessPath(pe.th32ProcessID);
                    if (exe.size() > 3 && !_wcsnicmp(exe.c_str(), root.c_str(), 3)) running.push_back(pe.th32ProcessID);
                }
                CloseHandle(snap);
            }
            std::vector<DWORD> pids;
            for (auto& [pid, u] : uses) pids.push_back(pid);
            for (DWORD pid : running)
                if (!uses.count(pid)) pids.push_back(pid);
            if (vetoPid && std::find(pids.begin(), pids.end(), vetoPid) == pids.end()) {
                // Quem recusou e ainda está rodando (e não deu para ver as alças dele).
                if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, vetoPid)) {
                    DWORD code = 0;
                    if (GetExitCodeProcess(p, &code) && code == STILL_ACTIVE) pids.insert(pids.begin(), vetoPid);
                    CloseHandle(p);
                }
            }
            const DWORD me = GetCurrentProcessId();
            for (DWORD pid : pids) {
                LockFound f;
                f.pid = pid;
                f.veto = pid == vetoPid;
                f.exe = ProcessPath(pid);
                if (f.exe.empty() && f.veto) f.exe = vetoImage;
                if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
                    FILETIME c{}, e{}, k{}, u{};
                    if (GetProcessTimes(p, &c, &e, &k, &u)) f.start = c;
                    CloseHandle(p);
                }
                if (!f.exe.empty()) {
                    auto nm = names.find(f.exe);
                    if (nm == names.end()) nm = names.emplace(f.exe, FileDescription(f.exe)).first;
                    f.app = nm->second;
                }
                if (f.app.empty()) f.app = f.exe.empty() ? L"Processo " + std::to_wstring(pid) : NameOf(f.exe);
                DWORD session = 1;
                ProcessIdToSessionId(pid, &session);
                const bool explorer = !_wcsicmp(NameOf(f.exe).c_str(), L"explorer.exe");
                const auto u = uses.find(pid);
                const size_t n = u == uses.end() ? 0 : u->second.first;
                std::wstring one = n ? NameOf(u->second.second) : L"";
                if (n && one.empty()) one = u->second.second;
                std::wstring what = n == 1   ? one + L" aberto"
                                    : n > 1  ? Count(n, L"arquivo aberto", L"arquivos abertos")
                                    : std::find(running.begin(), running.end(), pid) != running.end() ? L"Roda deste disco"
                                                                                                       : L"";
                if (explorer) {
                    f.type = RmExplorer;
                    f.folders = true;
                    f.detail = L"Uma pasta aberta no disco ou uma miniatura" + (what.empty() ? L"" : L" · " + what);
                    if (pid == me) f.app = L"Explorador de Arquivos";
                } else if (session == 0) {
                    f.type = RmService;
                    f.detail = L"Serviço do Windows" + (what.empty() ? L"" : L" · " + what);
                } else {
                    f.type = RmUnknownApp;
                    f.detail = (what.empty() ? NameOf(f.exe) : what) + L" · PID " + std::to_wstring(pid);
                }
                if (f.veto) f.detail = L"Recusou a ejeção · " + f.detail;
                if (!f.exe.empty() && wic) {
                    auto it = std::find_if(icons.begin(), icons.end(), [&](auto& x) { return x.first == f.exe; });
                    if (it == icons.end()) {
                        icons.push_back({f.exe, ShellImage(wic.Get(), f.exe, iconPx, SIIGBF_ICONONLY)});
                        it = icons.end() - 1;
                    }
                    f.icon = it->second;
                }
                found.push_back(std::move(f));
            }
            // Quem recusou primeiro; depois quem tem mais arquivos abertos.
            std::stable_sort(found.begin(), found.end(), [](const LockFound& a, const LockFound& b) { return a.veto > b.veto; });
            {
                std::lock_guard l(sh->m);
                sh->found = std::move(found);
                sh->files = 0;
            }
            if (gotHandles && logged++ < 2)
                Log(L"quem usa: disco %lc: %zu programa(s), %zu com arquivos abertos, em %.0f ms (aberto há %.0f ms)", letter,
                    pids.size(), uses.size(), NowMs() - t0, NowMs() - opened);
            sh->scanning = !gotHandles && !off;
            sh->generation++;
            if (gotHandles || off) sh->ready = true;
        }
    }
    CoUninitialize();
}

// Fecha as janelas do Explorer abertas no disco (o Explorer em si continua).
int CloseFolderWindowsOn(wchar_t letter) {
    int n = 0;
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows)))) return 0;
    long count = 0;
    windows->get_Count(&count);
    for (long i = count - 1; i >= 0; i--) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_I4;
        v.lVal = i;
        ComPtr<IDispatch> disp;
        ComPtr<IWebBrowser2> browser;
        if (FAILED(windows->Item(v, &disp)) || !disp || FAILED(disp.As(&browser))) continue;
        ComPtr<IServiceProvider> sp;
        ComPtr<IShellBrowser> sb;
        ComPtr<IShellView> view;
        ComPtr<IFolderView> fv;
        ComPtr<IPersistFolder2> pf;
        PIDLIST_ABSOLUTE pidl = nullptr;
        wchar_t path[MAX_PATH] = {};
        if (SUCCEEDED(browser.As(&sp)) && SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&sb))) &&
            SUCCEEDED(sb->QueryActiveShellView(&view)) && SUCCEEDED(view.As(&fv)) && SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&pf))) &&
            SUCCEEDED(pf->GetCurFolder(&pidl)) && SHGetPathFromIDListW(pidl, path) && towupper(path[0]) == towupper(letter) &&
            path[1] == L':') {
            browser->Quit();
            n++;
        }
        if (pidl) CoTaskMemFree(pidl);
    }
    return n;
}

void LockPoller(std::shared_ptr<LockShared> sh, std::vector<std::wstring> inputs, int iconPx) {
    if (inputs.size() == 1 && IsDriveRoot(inputs[0])) {
        DiskPoller(sh, wchar_t(towupper(inputs[0][0])), iconPx);
        return;
    }
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
        std::vector<std::wstring> files;
        bool truncated = false;
        for (const auto& p : inputs) {
            CollectFiles(p, files, 5000, truncated, &sh->stop);
            if (truncated) break;
        }
        {
            std::lock_guard l(sh->m);
            sh->files = files.size();
            sh->truncated = truncated;
        }
        DWORD session = 0;
        WCHAR key[CCH_RM_SESSION_KEY + 1] = {};
        if (RmStartSession(&session, 0, key) != ERROR_SUCCESS) {
            std::lock_guard l(sh->m);
            sh->failed = true;
            sh->ready = true;
        } else {
            std::vector<LPCWSTR> ptrs;
            for (const auto& f : files) ptrs.push_back(f.c_str());
            for (size_t i = 0; i < ptrs.size(); i += 1000)
                RmRegisterResources(session, UINT(std::min<size_t>(1000, ptrs.size() - i)), ptrs.data() + i, 0, nullptr,
                                    0, nullptr);
            std::vector<std::pair<std::wstring, ComPtr<IWICBitmap>>> icons;  // Por programa.
            while (!sh->stop) {
                UINT needed = 0, count = 0;
                DWORD reasons = 0;
                std::vector<RM_PROCESS_INFO> info;
                DWORD r = RmGetList(session, &needed, &count, nullptr, &reasons);
                if (r == ERROR_MORE_DATA) {
                    info.resize(needed + 4);
                    count = UINT(info.size());
                    r = RmGetList(session, &needed, &count, info.data(), &reasons);
                    info.resize(r == ERROR_SUCCESS ? count : 0);
                }
                std::vector<LockFound> found;
                for (const auto& pi : info) {
                    LockFound f;
                    f.pid = pi.Process.dwProcessId;
                    f.start = pi.Process.ProcessStartTime;
                    f.app = pi.strAppName;
                    f.type = pi.ApplicationType;
                    f.exe = ProcessPath(f.pid);
                    if (f.app.empty()) f.app = f.exe.empty() ? L"Processo " + std::to_wstring(f.pid) : NameOf(f.exe);
                    switch (f.type) {
                        case RmService: f.detail = std::wstring(L"Serviço do Windows · ") + pi.strServiceShortName; break;
                        case RmExplorer: f.detail = L"Uma pasta aberta ou o painel de visualização (Alt+P)"; break;
                        case RmCritical: f.detail = L"Processo do sistema"; break;
                        default:
                            f.detail = (f.exe.empty() ? std::wstring(L"Processo") : NameOf(f.exe)) + L" · PID " +
                                       std::to_wstring(f.pid);
                    }
                    if (!f.exe.empty()) {
                        auto it = std::find_if(icons.begin(), icons.end(), [&](auto& x) { return x.first == f.exe; });
                        if (it == icons.end()) {
                            icons.push_back({f.exe, ShellImage(wic.Get(), f.exe, iconPx, SIIGBF_ICONONLY)});
                            it = icons.end() - 1;
                        }
                        f.icon = it->second;
                    }
                    found.push_back(std::move(f));
                }
                {
                    std::lock_guard l(sh->m);
                    sh->found = std::move(found);
                }
                sh->generation++;
                sh->ready = true;
                WaitForSingleObject(sh->wake, 600);
            }
            RmEndSession(session);
        }
    }
    CoUninitialize();
}

struct LockRow {
    LockFound f;
    ComPtr<ID2D1Bitmap1> icon;
    double inT0 = 0, outT0 = -1, closeT0 = 0;
    int state = 0;  // 0 nada, 1 fechando, 2 pode forçar, 3 sem permissão.
    Button btn;
    bool Closable() const {
        if (f.folders) return true;
        return f.type != RmService && f.type != RmExplorer && f.type != RmCritical && f.pid != GetCurrentProcessId();
    }
};

int CloseWindowsOf(DWORD pid) {
    struct Ctx {
        DWORD pid;
        int n;
    } c{pid, 0};
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(l);
            DWORD p = 0;
            GetWindowThreadProcessId(h, &p);
            if (p == c->pid && IsWindowVisible(h) && !GetWindow(h, GW_OWNER)) {
                PostMessageW(h, WM_CLOSE, 0, 0);
                c->n++;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&c));
    return c.n;
}

struct LocksUi : ToolUi {
    std::shared_ptr<LockShared> sh = std::make_shared<LockShared>();
    std::vector<std::wstring> inputs;
    std::vector<LockRow> rows;
    int seen = -1, hotRow = -1;
    Scroller sc;
    Button all, ok;
    int hotBtn = 0;  // 1 todos, 2 pronto.
    static constexpr float kRowH = 52, kTop = 68, kMaxRows = 6;

    size_t Live() const {
        return size_t(std::count_if(rows.begin(), rows.end(), [](const LockRow& r) { return r.outT0 < 0; }));
    }
    float BodyH() const {
        if (!sh->ready) return 56;
        if (rows.empty()) return 96;
        return std::min<float>(float(rows.size()), kMaxRows) * kRowH;
    }
    float WantHeight() override { return kTop + BodyH() + 12 + 72; }

    void Layout() override {
        all.text = L"Fechar todos";
        ok.text = L"Pronto";
        ok.style = 1;
    }

    // Aberto ao lado do diálogo "Arquivo em Uso" (--beside): fecha junto quando ele fecha ou volta a
    // copiar (o título muda).
    std::wstring besideTitle;
    double besideCheck = 0;
    bool besideGone = false;
    void WatchBeside() {
        if (!g_beside || besideGone || t.now - besideCheck < 100) return;
        besideCheck = t.now;
        wchar_t title[128] = {};
        if (IsWindow(g_beside) && IsWindowVisible(g_beside) && InternalGetWindowText(g_beside, title, 128) &&
            besideTitle == title)
            return;
        besideGone = true;
        Log(L"quem usa: o diálogo fechou; o cartão também");
        ToolClose();
    }

    void Opened() override {
        if (g_beside) {
            wchar_t title[128] = {};
            InternalGetWindowText(g_beside, title, 128);
            besideTitle = title;
        }
        const int px = int(std::lround(32 * t.s));
        auto shared = sh;
        auto list = inputs;
        Detached([shared, list, px] { LockPoller(shared, list, px); });
    }

    void Closing() override {
        sh->stop = true;
        SetEvent(sh->wake);
    }

    void Sync() {
        if (sh->generation == seen) return;
        seen = sh->generation;
        std::vector<LockFound> found;
        {
            std::lock_guard l(sh->m);
            found = sh->found;
            if (sh->truncated) subtitle = DisplayTarget() + L" · os primeiros " + Thousands(sh->files) + L" arquivos";
        }
        auto same = [](const LockFound& a, const LockFound& b) {
            return a.pid == b.pid && CompareFileTime(&a.start, &b.start) == 0;
        };
        for (auto& r : rows)
            if (r.outT0 < 0 && std::none_of(found.begin(), found.end(), [&](auto& f) { return same(f, r.f); }))
                r.outT0 = t.now;
        for (auto& f : found) {
            auto it = std::find_if(rows.begin(), rows.end(), [&](auto& r) { return same(r.f, f); });
            if (it != rows.end()) {
                it->f.app = f.app;
                it->f.detail = f.detail;  // "3 arquivos abertos" muda enquanto o cartão está aberto.
                if (it->outT0 >= 0) it->outT0 = -1, it->inT0 = t.now;  // Voltou.
                continue;
            }
            LockRow r;
            r.f = f;
            r.icon = ToD2D(f.icon.Get());
            r.inT0 = t.now;
            r.btn.text = L"Fechar";
            rows.push_back(std::move(r));
        }
    }

    bool Disk() const { return inputs.size() == 1 && IsDriveRoot(inputs[0]); }
    std::wstring DisplayTarget() const {
        if (inputs.size() != 1) return Count(inputs.size(), L"item", L"itens");
        if (Disk()) return DriveText(wchar_t(towupper(inputs[0][0])));
        return NameOf(inputs[0]);
    }

    D2D1_RECT_F RowRect(size_t i) const {
        const float s = t.s, top = t.card.top + kTop * s + i * kRowH * s - sc.pos;
        return {t.card.left + 8 * s, top, t.card.right - 8 * s, top + kRowH * s};
    }

    void Draw(double dt) override {
        WatchBeside();
        Sync();
        const float s = t.s;
        auto& dc = t.dc;
        // Linhas que sumiram somem com um fade e saem da lista.
        rows.erase(std::remove_if(rows.begin(), rows.end(),
                                  [](const LockRow& r) { return r.outT0 >= 0 && t.now - r.outT0 > kRowFadeMs; }),
                   rows.end());
        // Quem fechou de vez some; quem não fechou em 4 s pode ser forçado.
        for (auto& r : rows)
            if (r.state == 1 && t.now - r.closeT0 > 4000) r.state = 2;
        sc.view = {t.card.left, t.card.top + kTop * s, t.card.right - 8 * s, t.card.top + (kTop + BodyH()) * s};
        sc.SetContent(rows.size() * kRowH * s);
        sc.Update(dt);
        const D2D1_RECT_F body{t.card.left, sc.view.top, t.card.right, sc.view.bottom};
        if (!sh->ready) {
            DrawSpinner({t.card.left + 36 * s, body.top + 26 * s}, 9 * s);
            Text(L"Procurando…", t.fBody.Get(), {t.card.left + 60 * s, body.top + 8 * s, t.card.right - 20 * s, body.top + 44 * s},
                 Rgba(0xFFFFFF, 0.8f));
        } else if (rows.empty()) {
            const bool failed = sh->failed;
            const D2D1_POINT_2F c{t.card.left + 42 * s, body.top + 44 * s};
            t.brush->SetColor(Rgba(failed ? kDanger : 0x6CCB5F, 0.16f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, wchar_t(failed ? 0xE783 : 0xE73E)), t.fGlyph.Get(),
                 {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s}, Rgba(failed ? kDanger : 0x6CCB5F));
            Text(failed ? L"O Windows não respondeu" : L"Nenhum programa está usando", t.fTitle.Get(),
                 {t.card.left + 76 * s, body.top + 24 * s, t.card.right - 20 * s, body.top + 44 * s}, Rgba(0xFFFFFF, 0.95f));
            Text(failed ? L"Tente de novo em instantes."
                 : Disk() ? L"Já dá para ejetar."
                          : L"Já dá para apagar, mover ou renomear.",
                 t.fDetail.Get(),
                 {t.card.left + 76 * s, body.top + 46 * s, t.card.right - 20 * s, body.top + 64 * s}, Rgba(0xFFFFFF, 0.62f));
        } else {
            dc->PushAxisAlignedClip(body, D2D1_ANTIALIAS_MODE_ALIASED);
            for (size_t i = 0; i < rows.size(); i++) {
                LockRow& r = rows[i];
                const D2D1_RECT_F rr = RowRect(i);
                if (rr.bottom < body.top || rr.top > body.bottom) continue;
                const float a = Phase(r.inT0, kRowFadeMs) * (r.outT0 >= 0 ? 1 - Phase(r.outT0, kRowFadeMs) : 1);
                dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                     D2D1::IdentityMatrix(), a),
                              nullptr);
                if (int(i) == hotRow) {
                    t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
                    dc->FillRoundedRectangle({rr, 6 * s, 6 * s}, t.brush.Get());
                }
                const float cy = (rr.top + rr.bottom) / 2;
                const D2D1_RECT_F ic{rr.left + 12 * s, cy - 16 * s, rr.left + 44 * s, cy + 16 * s};
                if (r.icon) {
                    dc->DrawBitmap(r.icon.Get(), ic, 1.0f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                } else {
                    Text(std::wstring(1, wchar_t(0xE7C4)), t.fGlyph.Get(), ic, Rgba(0xFFFFFF, 0.7f));
                }
                const float textRight = rr.right - 128 * s;
                Text(r.f.app, t.fBody.Get(), {rr.left + 56 * s, rr.top + 7 * s, textRight, cy + 1 * s}, Rgba(0xFFFFFF, 0.95f));
                Text(r.f.detail, t.fDetail.Get(), {rr.left + 56 * s, cy + 1 * s, textRight, rr.bottom - 7 * s},
                     Rgba(0xFFFFFF, 0.55f));
                r.btn.r = {rr.right - 112 * s, cy - 15 * s, rr.right - 12 * s, cy + 15 * s};
                r.btn.visible = r.Closable() && (r.state == 0 || r.state == 2);
                r.btn.style = r.state == 2 ? 2 : 0;
                r.btn.text = r.f.folders ? L"Fechar janelas" : r.state == 2 ? L"Forçar" : L"Fechar";
                if (r.btn.visible) {
                    DrawButton(r.btn, int(i) == hotRow && hotBtn == 10);
                } else if (r.state == 1) {
                    DrawSpinner({rr.right - 100 * s, cy}, 7 * s);
                    Text(L"Fechando…", t.fDetail.Get(), {rr.right - 88 * s, rr.top, rr.right - 12 * s, rr.bottom},
                         Rgba(0xFFFFFF, 0.7f));
                } else if (r.state == 3) {
                    Text(r.f.folders ? L"Nenhuma janela" : L"Precisa de admin", t.fDetail.Get(),
                         {rr.right - 120 * s, rr.top, rr.right - 12 * s, rr.bottom}, Rgba(0xFFFFFF, 0.55f));
                }
                dc->PopLayer();
            }
            dc->PopAxisAlignedClip();
            sc.Draw();
        }
        size_t closable = 0;
        for (auto& r : rows) closable += r.outT0 < 0 && r.Closable() && r.state == 0;
        all.visible = closable >= 2;
        LayoutFooter({&all, &ok});
        DrawButton(all, hotBtn == 1);
        DrawButton(ok, hotBtn == 2);
        if (!rows.empty())
            Text(L"Atualiza sozinho", t.fDetail.Get(),
                 {t.card.left + 20 * s, ok.r.top, all.visible ? all.r.left - 8 * s : ok.r.left - 8 * s, ok.r.bottom},
                 Rgba(0xFFFFFF, 0.42f));
    }

    void Move(POINT p) override {
        hotRow = -1;
        hotBtn = 0;
        sc.hot = sc.OnBar(p);
        if (sc.dragging) {
            sc.Drag(p);
            return;
        }
        if (all.Hit(p)) hotBtn = 1;
        else if (ok.Hit(p)) hotBtn = 2;
        else if (InRect(p, sc.view))
            for (size_t i = 0; i < rows.size(); i++)
                if (InRect(p, RowRect(i))) {
                    hotRow = int(i);
                    if (rows[i].btn.Hit(p)) hotBtn = 10;
                }
    }
    void Leave() override {
        hotRow = -1;
        hotBtn = 0;
        sc.hot = false;
    }
    void Down(POINT p) override { sc.Down(p); }

    void CloseRow(LockRow& r, bool force) {
        if (r.f.folders) {
            // Explorer: fecha as pastas abertas no disco; o resto (miniaturas) solta sozinho logo depois.
            const int n = CloseFolderWindowsOn(wchar_t(towupper(inputs[0][0])));
            Log(L"quem usa: %d janela(s) fechada(s)", n);
            r.state = n ? 1 : 3;
            r.closeT0 = t.now;
            SetEvent(sh->wake);
            return;
        }
        if (force || r.state == 2) {
            HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, r.f.pid);
            if (!h || !TerminateProcess(h, 1)) r.state = 3;
            else r.state = 1, r.closeT0 = t.now;
            if (h) CloseHandle(h);
        } else if (CloseWindowsOf(r.f.pid) > 0) {
            r.state = 1;
            r.closeT0 = t.now;
        } else {
            r.state = 2;  // Sem janela: só forçando.
        }
        SetEvent(sh->wake);
    }

    void Up(POINT p) override {
        if (sc.dragging) {
            sc.dragging = false;
            return;
        }
        if (ok.Hit(p)) {
            ToolClose();
            return;
        }
        if (all.Hit(p)) {
            for (auto& r : rows)
                if (r.outT0 < 0 && r.Closable() && r.state == 0) CloseRow(r, false);
            return;
        }
        if (!InRect(p, sc.view)) return;
        for (auto& r : rows)
            if (r.outT0 < 0 && r.btn.Hit(p)) CloseRow(r, false);
    }

    void Wheel(POINT, int delta) override { sc.Wheel(delta, 3 * kRowH * t.s); }

    bool Key(WPARAM vk) override {
        if (vk == VK_RETURN) {
            ToolClose();
            return true;
        }
        return false;
    }
};

int RunLocks(HINSTANCE inst, const std::vector<std::wstring>& files) {
    LocksUi ui;
    ui.inputs = files;
    ui.title = ui.Disk() ? L"Quem está usando o disco" : L"Quem está usando";
    ui.subtitle = ui.DisplayTarget();
    ui.width = 480;
    ui.maxHeight = LocksUi::kTop + LocksUi::kMaxRows * LocksUi::kRowH + 12 + 72;
    Log(L"quem usa: %ls", ui.subtitle.c_str());
    return RunToolWindow(inst, ui);
}
