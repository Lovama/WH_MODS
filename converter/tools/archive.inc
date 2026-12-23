////////////////////////////////////////////////////////////////////////////////
// Compactar e extrair pela biblioteca que o próprio tar.exe e o Explorer usam (archiveint.dll, a libarchive do
// Windows). O tar.exe só entende nomes na página ANSI: com um emoji ou japonês no nome ele fechava com erro ao
// compactar e pulava o arquivo ao extrair. Aqui os nomes vão em Unicode, os arquivos que já são compactados
// (fotos, vídeos, outros .zip) entram sem recompactar, e o progresso é por bytes. Só no conversor (--worker).
// Sem a biblioteca (ou se ela mudar num Windows futuro), o tar.exe continua fazendo o trabalho (RunTar).
// Incluído pelo lv-convert.cpp antes do Unzip.

struct ArcLib {
    using Arc = struct archive;
    using Entry = struct archive_entry;
    static constexpr int kEof = 1, kOk = 0, kWarn = -20, kFailed = -25, kFatal = -30;
    Arc* (*write_new)();
    int (*write_free)(Arc*);
    int (*write_close)(Arc*);
    int (*write_set_format_zip)(Arc*);
    int (*write_set_options)(Arc*, const char*);
    int (*write_zip_set_compression_deflate)(Arc*);
    int (*write_zip_set_compression_store)(Arc*);
    int (*write_set_bytes_per_block)(Arc*, int);
    int (*write_set_bytes_in_last_block)(Arc*, int);
    int (*write_open_filename_w)(Arc*, const wchar_t*);
    int (*write_header)(Arc*, Entry*);
    long long (*write_data)(Arc*, const void*, size_t);
    int (*write_finish_entry)(Arc*);
    Arc* (*write_disk_new)();
    int (*write_disk_set_options)(Arc*, int);
    Entry* (*entry_new)();
    void (*entry_free)(Entry*);
    Entry* (*entry_clear)(Entry*);
    void (*entry_copy_pathname_w)(Entry*, const wchar_t*);
    const wchar_t* (*entry_pathname_w)(Entry*);
    const char* (*entry_pathname)(Entry*);
    const wchar_t* (*entry_hardlink_w)(Entry*);
    void (*entry_copy_hardlink_w)(Entry*, const wchar_t*);
    void (*entry_set_size)(Entry*, long long);
    void (*entry_set_filetype)(Entry*, unsigned int);
    unsigned short (*entry_filetype)(Entry*);
    void (*entry_set_perm)(Entry*, unsigned short);
    void (*entry_set_mtime)(Entry*, long long, long);
    int (*entry_is_encrypted)(Entry*);
    Arc* (*read_new)();
    int (*read_free)(Arc*);
    int (*read_support_format_all)(Arc*);
    int (*read_support_filter_all)(Arc*);
    int (*read_open_filename_w)(Arc*, const wchar_t*, size_t);
    int (*read_next_header)(Arc*, Entry**);
    int (*read_data_block)(Arc*, const void**, size_t*, long long*);
    long long (*write_data_block)(Arc*, const void*, size_t, long long);
    long long (*filter_bytes)(Arc*, int);
    const char* (*error_string)(Arc*);
    bool ok = false;

    static const ArcLib& Get() {
        static const ArcLib lib;
        return lib;
    }

private:
    ArcLib() {
        const HMODULE dll = LoadLibraryExW(L"archiveint.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        bool all = dll != nullptr;
        auto get = [&](auto& fn, const char* name) {
            fn = dll ? reinterpret_cast<std::decay_t<decltype(fn)>>(GetProcAddress(dll, name)) : nullptr;
            if (!fn) all = false;
        };
#define LV_ARC(name) get(name, "archive_" #name)
        LV_ARC(write_new);
        LV_ARC(write_free);
        LV_ARC(write_close);
        LV_ARC(write_set_format_zip);
        LV_ARC(write_set_options);
        LV_ARC(write_zip_set_compression_deflate);
        LV_ARC(write_zip_set_compression_store);
        LV_ARC(write_set_bytes_per_block);
        LV_ARC(write_set_bytes_in_last_block);
        LV_ARC(write_open_filename_w);
        LV_ARC(write_header);
        LV_ARC(write_data);
        LV_ARC(write_finish_entry);
        LV_ARC(write_disk_new);
        LV_ARC(write_disk_set_options);
        LV_ARC(entry_new);
        LV_ARC(entry_free);
        LV_ARC(entry_clear);
        LV_ARC(entry_copy_pathname_w);
        LV_ARC(entry_pathname_w);
        LV_ARC(entry_pathname);
        LV_ARC(entry_hardlink_w);
        LV_ARC(entry_copy_hardlink_w);
        LV_ARC(entry_set_size);
        LV_ARC(entry_set_filetype);
        LV_ARC(entry_filetype);
        LV_ARC(entry_set_perm);
        LV_ARC(entry_set_mtime);
        LV_ARC(entry_is_encrypted);
        LV_ARC(read_new);
        LV_ARC(read_free);
        LV_ARC(read_support_format_all);
        LV_ARC(read_support_filter_all);
        LV_ARC(read_open_filename_w);
        LV_ARC(read_next_header);
        LV_ARC(read_data_block);
        LV_ARC(write_data_block);
        LV_ARC(filter_bytes);
        LV_ARC(error_string);
#undef LV_ARC
        ok = all && !GetEnvironmentVariableW(L"LVCONVERT_TAR", nullptr, 0);  // Testes: LVCONVERT_TAR=1 usa o tar.exe.
        if (!all) Log(L"arquivos: archiveint.dll sem o que preciso; vai o tar.exe");
    }
};

std::wstring ArcError(const ArcLib& lib, ArcLib::Arc* a) {
    const char* s = lib.error_string(a);
    if (!s || !*s) return L"erro desconhecido";
    std::wstring w(size_t(MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0)), L'\0');
    MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), int(w.size()));
    w.resize(wcslen(w.c_str()));
    return w;
}

// Tipos que já são compactados: recompactar só gasta tempo.
bool AlreadyPacked(const std::wstring& name) {
    const std::wstring e = Lower(PathFindExtensionW(name.c_str()));
    for (auto x : {L".jpg", L".jpeg", L".jfif", L".png", L".gif", L".webp", L".heic", L".heif", L".avif", L".jxl", L".mp4", L".m4v",
                   L".mov", L".mkv", L".webm", L".avi", L".wmv", L".3gp", L".mp3", L".m4a", L".aac", L".ogg", L".opus", L".flac",
                   L".wma", L".zip", L".7z", L".rar", L".gz", L".tgz", L".bz2", L".xz", L".zst", L".cab", L".docx", L".xlsx",
                   L".pptx", L".odt", L".ods", L".odp", L".epub", L".apk", L".jar", L".msix", L".appx", L".woff2", L".nupkg", L".whl"})
        if (e == x) return true;
    return false;
}

struct ArcItem {
    std::wstring path, name;  // No disco; dentro do .zip (com "/").
    ULONGLONG size = 0;
    FILETIME when{};
    bool folder = false;
};

// Tudo o que há dentro, na ordem das pastas. Atalho de pasta (junção, link simbólico) entra sem o que há do outro lado.
void ArcCollect(const std::wstring& path, const std::wstring& name, std::vector<ArcItem>& out) {
    WIN32_FIND_DATAW fd;
    HANDLE one = FindFirstFileExW(path.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, 0);
    if (one == INVALID_HANDLE_VALUE) {
        out.push_back({path, name});  // Sumiu ou não deixa ver: o erro sai ao abrir.
        return;
    }
    FindClose(one);
    struct Dir {
        std::wstring path, name;
    };
    std::vector<Dir> dirs;
    auto add = [&](const std::wstring& p, const std::wstring& n, const WIN32_FIND_DATAW& f) {
        const bool folder = (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        const bool link = (f.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) && IsReparseTagNameSurrogate(f.dwReserved0);
        out.push_back({p, folder ? n + L"/" : n, folder ? 0 : (ULONGLONG(f.nFileSizeHigh) << 32) | f.nFileSizeLow,
                       f.ftLastWriteTime, folder});
        if (folder && !link) dirs.push_back({p, n});
    };
    add(path, name, fd);
    while (!dirs.empty() && !g.cancel) {
        const Dir d = std::move(dirs.back());
        dirs.pop_back();
        HANDLE f = FindFirstFileExW((d.path + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                    FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) continue;
        do {
            if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L".."))
                add(d.path + L"\\" + fd.cFileName, d.name + L"/" + fd.cFileName, fd);
        } while (FindNextFileW(f, &fd));
        FindClose(f);
    }
}

bool ArcZip(const ArcLib& lib, const std::vector<std::wstring>& files, const std::wstring& out, std::wstring& err) {
    std::vector<ArcItem> items;
    for (const auto& f : files) ArcCollect(f, NameOf(f), items);
    ULONGLONG total = 0, done = 0;
    for (const auto& it : items) total += it.size + 4096;  // Um pouco por arquivo: mil arquivos vazios também andam.
    std::unique_ptr<ArcLib::Arc, int (*)(ArcLib::Arc*)> a(lib.write_new(), lib.write_free);
    std::unique_ptr<ArcLib::Entry, void (*)(ArcLib::Entry*)> e(lib.entry_new(), lib.entry_free);
    if (!a || !e || lib.write_set_format_zip(a.get()) != ArcLib::kOk ||
        lib.write_set_options(a.get(), "zip:hdrcharset=UTF-8") < ArcLib::kWarn) {
        err = L"A biblioteca de arquivos do Windows não respondeu";
        return false;
    }
    lib.write_set_bytes_per_block(a.get(), 1 << 20);
    lib.write_set_bytes_in_last_block(a.get(), 1);
    if (lib.write_open_filename_w(a.get(), out.c_str()) != ArcLib::kOk) {
        err = L"Não deu para criar o .zip: " + ArcError(lib, a.get());
        return false;
    }
    std::vector<BYTE> buf(1 << 20);
    const double t0 = NowMs();
    ULONGLONG raw = 0;
    auto failed = [](const std::wstring& path, DWORD code) {
        return NameOf(path) + (code == ERROR_SHARING_VIOLATION || code == ERROR_LOCK_VIOLATION
                                   ? std::wstring(L" está em uso por outro programa")
                                   : L": " + HrText(HRESULT_FROM_WIN32(code)));
    };
    for (const auto& it : items) {
        if (g.cancel) return false;
        HANDLE f = INVALID_HANDLE_VALUE;
        LARGE_INTEGER size{};
        if (!it.folder) {
            // Aberto por outro programa sem dividir: como cópia de segurança o Windows ainda deixa ler (o tar faz assim).
            for (DWORD how : {DWORD(FILE_FLAG_SEQUENTIAL_SCAN), DWORD(FILE_FLAG_SEQUENTIAL_SCAN | FILE_FLAG_BACKUP_SEMANTICS)}) {
                f = CreateFileW(it.path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                OPEN_EXISTING, how, nullptr);
                if (f != INVALID_HANDLE_VALUE || GetLastError() != ERROR_SHARING_VIOLATION) break;
            }
            if (f == INVALID_HANDLE_VALUE || !GetFileSizeEx(f, &size)) {
                const DWORD code = GetLastError();
                if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
                err = failed(it.path, code);
                return false;
            }
        }
        std::unique_ptr<void, decltype(&CloseHandle)> hold(f == INVALID_HANDLE_VALUE ? nullptr : f, CloseHandle);
        lib.entry_clear(e.get());
        lib.entry_copy_pathname_w(e.get(), it.name.c_str());
        lib.entry_set_filetype(e.get(), it.folder ? 0040000 : 0100000);
        lib.entry_set_perm(e.get(), it.folder ? 0755 : 0644);
        lib.entry_set_size(e.get(), size.QuadPart);
        const LONGLONG ticks = LONGLONG(ULONGLONG(it.when.dwHighDateTime) << 32 | it.when.dwLowDateTime) - 116444736000000000LL;
        lib.entry_set_mtime(e.get(), ticks / 10000000, long(ticks % 10000000) * 100);
        if (!it.folder) (size.QuadPart < 16 || AlreadyPacked(it.path) ? lib.write_zip_set_compression_store
                                                                     : lib.write_zip_set_compression_deflate)(a.get());
        if (lib.write_header(a.get(), e.get()) < ArcLib::kWarn) {
            err = NameOf(it.path) + L": " + ArcError(lib, a.get());
            return false;
        }
        LONGLONG left = size.QuadPart;
        while (left > 0) {
            if (g.cancel) return false;
            DWORD got = 0;
            if (!ReadFile(f, buf.data(), DWORD(std::min<LONGLONG>(left, LONGLONG(buf.size()))), &got, nullptr)) {
                err = failed(it.path, GetLastError());
                return false;
            }
            if (!got) {
                err = NameOf(it.path) + L" mudou enquanto era lido";
                return false;
            }
            if (lib.write_data(a.get(), buf.data(), got) != LONGLONG(got)) {
                err = L"Não deu para gravar o .zip: " + ArcError(lib, a.get());
                return false;
            }
            left -= got;
            raw += got;
            g.progress = std::min(0.995, double(done + raw) / double(std::max<ULONGLONG>(total, 1)));
        }
        if (lib.write_finish_entry(a.get()) < ArcLib::kWarn) {
            err = NameOf(it.path) + L": " + ArcError(lib, a.get());
            return false;
        }
        done += 4096;
    }
    if (lib.write_close(a.get()) != ArcLib::kOk) {
        err = L"Não deu para fechar o .zip: " + ArcError(lib, a.get());
        return false;
    }
    Log(L"compactar: %zu itens, %.1f MB em %.0f ms", items.size(), raw / 1e6, NowMs() - t0);
    return true;
}

// O nome de dentro do arquivo, sempre dentro da pasta (P-069): sem unidade, sem barra no começo e sem ":". Vazio se tem ".." ou não
// sobra nada. A biblioteca só recusa "C:\" e "..": um nome como "/Users/fulano/foto.jpg" ela gravava por cima do arquivo de verdade.
std::wstring ArcInside(std::wstring n) {
    std::replace(n.begin(), n.end(), L'\\', L'/');
    size_t at = 0;
    while (at < n.size()) {
        const wchar_t c = n[at], c2 = at + 1 < n.size() ? n[at + 1] : 0;
        if (c == L'/') at++;
        else if ((c == L'?' || c == L'.') && c2 == L'/') at += 2;
        else if (((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) && c2 == L':') at += 2;
        else break;
    }
    n.erase(0, at);
    for (size_t i = 0; i < n.size();) {
        const size_t end = std::min(n.find(L'/', i), n.size());
        // O Windows ignora pontos e espaços no fim de um nome: ".. " também sobe.
        const std::wstring part = n.substr(i, end - i);
        if (part.starts_with(L"..") && part.find_first_not_of(L". ") == part.npos) return {};
        i = end + 1;
    }
    std::replace(n.begin(), n.end(), L':', L'_');
    return n;
}

// Extrai em `folder` (vazia, criada por quem chama). `saved` e `lost`: arquivos que saíram e que não saíram.
bool ArcUnzip(const ArcLib& lib, const std::wstring& in, const std::wstring& folder, size_t index, size_t total, size_t& saved,
              size_t& lost, std::wstring& err) {
    std::unique_ptr<ArcLib::Arc, int (*)(ArcLib::Arc*)> a(lib.read_new(), lib.read_free), disk(lib.write_disk_new(), lib.write_free);
    if (!a || !disk) {
        err = L"A biblioteca de arquivos do Windows não respondeu";
        return false;
    }
    lib.read_support_format_all(a.get());
    lib.read_support_filter_all(a.get());
    // Datas, sem link simbólico que leve para fora, sem "..", sem caminho absoluto.
    lib.write_disk_set_options(disk.get(), 0x0004 | 0x0100 | 0x0200 | 0x10000);
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    GetFileAttributesExW(in.c_str(), GetFileExInfoStandard, &fa);
    const double bytes = std::max(1.0, double((ULONGLONG(fa.nFileSizeHigh) << 32) | fa.nFileSizeLow));
    if (lib.read_open_filename_w(a.get(), in.c_str(), 1 << 20) != ArcLib::kOk) {
        err = L"Não deu para abrir: " + ArcError(lib, a.get());
        return false;
    }
    // A biblioteca grava a partir da pasta atual (como o tar -C); volta no fim, senão a pasta fica presa.
    wchar_t before[MAX_PATH * 2] = {};
    GetCurrentDirectoryW(ARRAYSIZE(before), before);
    if (!SetCurrentDirectoryW(folder.c_str())) {
        err = L"Não deu para abrir a pasta nova";
        return false;
    }
    std::unique_ptr<wchar_t, void (*)(wchar_t*)> back(before, [](wchar_t* d) { SetCurrentDirectoryW(d); });
    const double t0 = NowMs();
    bool locked = false;
    auto note = [&](const std::wstring& why) {
        lost++;
        if (err.empty()) err = why;
    };
    for (;;) {
        if (g.cancel) return false;
        ArcLib::Entry* e = nullptr;
        const int r = lib.read_next_header(a.get(), &e);
        if (r == ArcLib::kEof) break;
        if (r < ArcLib::kWarn) {
            note(ArcError(lib, a.get()));
            if (r <= ArcLib::kFatal) break;
            continue;
        }
        g.progress = (double(index) + std::min(0.995, double(lib.filter_bytes(a.get(), -1)) / bytes)) / double(total);
        const bool file = lib.entry_filetype(e) == 0100000;
        if (!lib.entry_pathname_w(e)) {
            // Nome que nem a biblioteca entende: sai com um nome qualquer, não some.
            lib.entry_copy_pathname_w(e, (L"arquivo " + std::to_wstring(saved + lost + 1)).c_str());
        }
        const std::wstring asked = lib.entry_pathname_w(e) ? lib.entry_pathname_w(e) : L"?", name = ArcInside(asked);
        if (name.empty()) {
            if (file || asked.find(L"..") != asked.npos) note(asked + L": o caminho sai da pasta");
            continue;  // "/" ou "./": a própria pasta.
        }
        if (name != asked) lib.entry_copy_pathname_w(e, name.c_str());
        if (const wchar_t* link = lib.entry_hardlink_w(e)) {  // O mesmo conteúdo de outro item: só de um daqui de dentro.
            const std::wstring to = ArcInside(link);
            if (to.empty()) {
                note(name + L": o caminho sai da pasta");
                continue;
            }
            lib.entry_copy_hardlink_w(e, to.c_str());
        }
        if (lib.entry_is_encrypted(e)) locked = true;
        if (lib.write_header(disk.get(), e) < ArcLib::kWarn) {
            note(name + L": " + ArcError(lib, disk.get()));
            continue;
        }
        bool good = true;
        for (;;) {
            if (g.cancel) return false;
            const void* data = nullptr;
            size_t n = 0;
            long long at = 0;
            const int d = lib.read_data_block(a.get(), &data, &n, &at);
            if (d == ArcLib::kEof) break;
            if (d < ArcLib::kWarn) {
                good = false;
                if (err.empty()) err = locked ? std::wstring(L"tem senha") : ArcError(lib, a.get());
                break;
            }
            if (n && lib.write_data_block(disk.get(), data, n, at) < ArcLib::kWarn) {
                good = false;
                if (err.empty()) err = name + L": " + ArcError(lib, disk.get());
                break;
            }
            g.progress = (double(index) + std::min(0.995, double(lib.filter_bytes(a.get(), -1)) / bytes)) / double(total);
        }
        if (lib.write_finish_entry(disk.get()) < ArcLib::kWarn && good) {
            good = false;
            if (err.empty()) err = name + L": " + ArcError(lib, disk.get());
        }
        if (!good) {
            lost++;
            if (file) DeleteFileW(name.c_str());  // Metade de um arquivo não é um arquivo.
            if (locked && !saved) break;
        } else if (file) {
            saved++;
        }
    }
    lib.write_close(disk.get());
    Log(L"extrair: %zu arquivos, %zu perdidos, %.0f ms%ls%ls", saved, lost, NowMs() - t0, err.empty() ? L"" : L": ", err.c_str());
    if (locked && lost) err = L"O arquivo tem senha: use o programa que o criou";
    return lost == 0;
}
