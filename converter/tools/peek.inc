////////////////////////////////////////////////////////////////////////////////
// Espiar (--peek): o mod Espiar com Espaço (lv) abre isto quando se aperta Espaço numa pasta. O arquivo num
// cartão de vidro no meio da tela: imagem, a primeira página de um PDF, o começo de um texto, vídeo e som
// tocando (barra de tempo; o som com a forma de onda), o que tem dentro de um .zip/.7z/.rar, ou a miniatura
// do Windows com os detalhes. ←/→ trocam de arquivo: o mod passa a pasta inteira na ordem da tela
// (--index, @lista) e a seleção no Explorer acompanha por uma mensagem à lista (--view). Espaço, Esc ou
// clicar fora fecha; Enter abre. O conteúdo é lido numa linha de execução à parte e entra com um fade; o
// cartão muda de tamanho devagar-rápido-devagar dentro de uma janela do tamanho máximo.

constexpr wchar_t kPeekClass[] = L"LvPeek";
constexpr float kPeekHeadDip = 56, kPeekPadDip = 12, kPeekLineDip = 18, kPeekBarDip = 40, kPeekRowDip = 24;
constexpr float kPeekAudioW = 520, kPeekWaveH = 112, kPeekArchiveW = 560, kPeekTextW = 760;
constexpr int kPeekArchiveRows = 14;
constexpr size_t kPeekMaxEntries = 20000;
constexpr double kPeekResizeMs = 180;

enum class PeekKind { Image, Pdf, Text, Thumb, Video, Audio, Archive };

struct PeekEntry {
    std::wstring path, name;  // Caminho dentro do pacote (com '/') e o último pedaço.
    ULONGLONG size = 0;
    bool dir = false;
    int depth = 0;
};

struct PeekLoad {
    std::mutex m;
    HANDLE metaReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);  // Tamanho natural conhecido (ou falhou).
    HANDLE finished = CreateEventW(nullptr, TRUE, FALSE, nullptr);   // A linha de execução acabou.
    ~PeekLoad() {
        if (metaReady) CloseHandle(metaReady);
        if (finished) CloseHandle(finished);
    }
    // Sob `m`.
    UINT natW = 0, natH = 0;     // Imagem: pixels orientados. PDF: a página em DIPs.
    UINT pages = 0;
    std::wstring extra;          // Detalhes lidos depois (duração, dimensões).
    UINT dispW = 0, dispH = 0;   // Tamanho final em pixels (o principal define antes de ler).
    ComPtr<IWICBitmap> image;    // Imagem, PDF, miniatura ou a capa do disco.
    std::vector<float> peaks;    // Som: a forma de onda.
    LONGLONG duration = 0;
    std::vector<PeekEntry> entries;
    ULONGLONG unpacked = 0;
    size_t files = 0, dirs = 0;
    bool truncated = false;
    std::atomic<bool> done{false}, failed{false}, stop{false};
    std::atomic<int> gen{0};  // Muda quando algo novo fica pronto.
};

////////////////////////////////////////////////////////////////////////////////
// O que tem dentro de um pacote. .zip: o diretório central lido direto (zip64 também). O resto: tar.exe -tvf.

UINT16 ZipU16(const BYTE* p) { return UINT16(p[0] | p[1] << 8); }
UINT32 ZipU32(const BYTE* p) { return UINT32(p[0]) | UINT32(p[1]) << 8 | UINT32(p[2]) << 16 | UINT32(p[3]) << 24; }
UINT64 ZipU64(const BYTE* p) { return UINT64(ZipU32(p)) | UINT64(ZipU32(p + 4)) << 32; }

// Nomes: UTF-8 (com a marca ou quando é válido), senão a página 437 do DOS, a do zip antigo.
std::wstring ArchiveName(const char* p, size_t n, bool utf8, UINT fallback = 437) {
    if (!n) return {};
    int w = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, p, int(n), nullptr, 0);
    const UINT cp = w > 0 || utf8 ? CP_UTF8 : fallback;
    if (w <= 0) w = MultiByteToWideChar(cp, 0, p, int(n), nullptr, 0);
    std::wstring out(size_t(std::max(0, w)), L'\0');
    if (w > 0) MultiByteToWideChar(cp, 0, p, int(n), out.data(), w);
    for (auto& c : out)
        if (c == L'\\') c = L'/';
    return out;
}

bool ReadZipListing(const std::wstring& path, PeekLoad& load, std::vector<PeekEntry>& out) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER li{};
    GetFileSizeEx(f, &li);
    const ULONGLONG size = ULONGLONG(li.QuadPart);
    auto readAt = [&](ULONGLONG off, void* buf, size_t n) {
        OVERLAPPED o{};
        o.Offset = DWORD(off);
        o.OffsetHigh = DWORD(off >> 32);
        DWORD got = 0;
        return n <= MAXDWORD && ReadFile(f, buf, DWORD(n), &got, &o) && got == n;
    };
    bool ok = false;
    [&] {
        if (size < 22) return;
        const size_t tail = size_t(std::min<ULONGLONG>(size, 65535 + 22));
        std::vector<BYTE> t(tail);
        if (!readAt(size - tail, t.data(), tail)) return;
        ptrdiff_t eocd = -1;
        for (ptrdiff_t i = ptrdiff_t(tail) - 22; i >= 0; i--)
            if (ZipU32(&t[size_t(i)]) == 0x06054b50) {
                eocd = i;
                break;
            }
        if (eocd < 0) return;
        const ULONGLONG eocdAt = size - tail + ULONGLONG(eocd);
        ULONGLONG cdSize = ZipU32(&t[size_t(eocd) + 12]), cdOff = ZipU32(&t[size_t(eocd) + 16]);
        ULONGLONG cdEnd = eocdAt;  // O diretório fica logo antes do fim (ou do registro zip64).
        if (eocd >= 20 && ZipU32(&t[size_t(eocd) - 20]) == 0x07064b50) {
            const ULONGLONG z64At = ZipU64(&t[size_t(eocd) - 20 + 8]);
            BYTE z[56];
            if (z64At + 56 <= size && readAt(z64At, z, 56) && ZipU32(z) == 0x06064b50) {
                cdSize = ZipU64(z + 40);
                cdOff = ZipU64(z + 48);
                cdEnd = z64At;
            }
        }
        if (cdSize > cdEnd) return;
        // Um .exe autoextraível (ou algo antes do zip): as posições contam do começo do zip.
        BYTE sig[4];
        if (cdOff + 4 > size || !readAt(cdOff, sig, 4) || ZipU32(sig) != 0x02014b50) cdOff = cdEnd - cdSize;
        const size_t want = size_t(std::min<ULONGLONG>(cdSize, 64ull << 20));
        std::vector<BYTE> cd(want);
        if (!readAt(cdOff, cd.data(), want)) return;
        bool truncated = want < cdSize;
        size_t at = 0;
        while (at + 46 <= cd.size() && ZipU32(&cd[at]) == 0x02014b50 && !load.stop) {
            const BYTE* h = &cd[at];
            const UINT16 flags = ZipU16(h + 8), nameLen = ZipU16(h + 28), extraLen = ZipU16(h + 30),
                         commentLen = ZipU16(h + 32);
            if (at + 46 + nameLen + extraLen > cd.size()) break;
            ULONGLONG usize = ZipU32(h + 24);
            // zip64: o tamanho de verdade vem no campo extra 0x0001.
            for (size_t e = 0; e + 4 <= extraLen;) {
                const BYTE* x = h + 46 + nameLen + e;
                const UINT16 id = ZipU16(x), len = ZipU16(x + 2);
                if (id == 1 && usize == 0xFFFFFFFF && len >= 8 && e + 12 <= extraLen) usize = ZipU64(x + 4);
                e += 4u + len;
            }
            PeekEntry entry;
            entry.path = ArchiveName(reinterpret_cast<const char*>(h + 46), nameLen, (flags & 0x800) != 0);
            entry.dir = !entry.path.empty() && entry.path.back() == L'/';
            entry.size = entry.dir ? 0 : usize;
            if (!entry.path.empty()) out.push_back(std::move(entry));
            if (out.size() >= kPeekMaxEntries) {
                truncated = true;
                break;
            }
            at += 46u + nameLen + extraLen + commentLen;
        }
        std::lock_guard l(load.m);
        load.truncated = truncated;
        ok = true;
    }();
    CloseHandle(f);
    return ok;
}

// Abre `exe` com o stdout num pipe; só essa alça é herdada (isto roda dentro do Explorer).
bool StartPiped(const wchar_t* exe, std::wstring cmd, HANDLE& proc, HANDLE& read) {
    proc = read = nullptr;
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
    PROCESS_INFORMATION pi{};
    ok = ok && CreateProcessW(exe, cmd.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW,
                              nullptr, nullptr, &si.StartupInfo, &pi);
    DeleteProcThreadAttributeList(list);
    CloseHandle(write);
    if (!ok) {
        CloseHandle(read);
        read = nullptr;
        return false;
    }
    CloseHandle(pi.hThread);
    proc = pi.hProcess;
    return true;
}

// "-rw-r--r--  0 dono   grupo    1234 Dec 13 15:00 pasta/arquivo.txt" (bsdtar -tv).
bool ReadTarListing(const std::wstring& path, PeekLoad& load, std::vector<PeekEntry>& out) {
    wchar_t exe[MAX_PATH];
    GetSystemDirectoryW(exe, MAX_PATH);
    wcscat_s(exe, L"\\tar.exe");
    HANDLE proc = nullptr, rd = nullptr;
    if (!StartPiped(exe, L"\"" + std::wstring(exe) + L"\" -tvf \"" + path + L"\"", proc, rd)) return false;
    std::string pending;
    char buf[8192];
    DWORD n = 0;
    bool truncated = false;
    auto parse = [&](const std::string& line) {
        // Oito campos e o nome (que pode ter espaços).
        size_t at = 0;
        std::string field[8];
        for (int i = 0; i < 8; i++) {
            while (at < line.size() && line[at] == ' ') at++;
            const size_t start = at;
            while (at < line.size() && line[at] != ' ') at++;
            field[i] = line.substr(start, at - start);
        }
        while (at < line.size() && line[at] == ' ') at++;
        if (field[0].size() != 10 || !strchr("-dlhcbps", field[0][0]) || at >= line.size()) return;
        if (field[4].empty() || !std::all_of(field[4].begin(), field[4].end(), [](char c) { return c >= '0' && c <= '9'; }))
            return;
        std::string name = line.substr(at);
        if (field[0][0] == 'l' || field[0][0] == 'h') {
            const size_t arrow = name.find(field[0][0] == 'l' ? " -> " : " link to ");
            if (arrow != std::string::npos) name.resize(arrow);
        }
        PeekEntry e;
        e.path = ArchiveName(name.data(), name.size(), false, CP_ACP);
        e.dir = field[0][0] == 'd' || (!e.path.empty() && e.path.back() == L'/');
        e.size = e.dir ? 0 : _strtoui64(field[4].c_str(), nullptr, 10);
        if (!e.path.empty()) out.push_back(std::move(e));
    };
    while (!load.stop && ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) {
        pending.append(buf, n);
        for (size_t nl; (nl = pending.find('\n')) != std::string::npos;) {
            std::string line = pending.substr(0, nl);
            pending.erase(0, nl + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            parse(line);
        }
        if (out.size() >= kPeekMaxEntries) {
            truncated = true;
            break;
        }
    }
    if (load.stop || truncated) TerminateProcess(proc, 1);
    CloseHandle(rd);
    WaitForSingleObject(proc, 5000);
    DWORD code = 1;
    GetExitCodeProcess(proc, &code);
    CloseHandle(proc);
    {
        std::lock_guard l(load.m);
        load.truncated = truncated;
    }
    return !out.empty() || code == 0;
}

// Pastas que o pacote não lista (só os arquivos dentro delas), a ordem de árvore (pastas antes) e os totais.
void FinishEntries(std::vector<PeekEntry>& e, PeekLoad& load) {
    for (auto& x : e) {
        while (x.path.rfind(L"./", 0) == 0) x.path.erase(0, 2);
        while (!x.path.empty() && x.path[0] == L'/') x.path.erase(0, 1);
        while (!x.path.empty() && x.path.back() == L'/') x.path.pop_back();
    }
    e.erase(std::remove_if(e.begin(), e.end(), [](const PeekEntry& x) { return x.path.empty() || x.path == L"."; }), e.end());
    std::vector<std::wstring> dirs;
    for (auto& x : e)
        if (x.dir) dirs.push_back(Lower(x.path));
    std::sort(dirs.begin(), dirs.end());
    std::vector<PeekEntry> extra;
    for (auto& x : e)
        for (size_t slash = x.path.find(L'/'); slash != std::wstring::npos; slash = x.path.find(L'/', slash + 1)) {
            const std::wstring parent = Lower(x.path.substr(0, slash));
            auto it = std::lower_bound(dirs.begin(), dirs.end(), parent);
            if (it != dirs.end() && *it == parent) continue;
            dirs.insert(it, parent);
            PeekEntry d;
            d.path = x.path.substr(0, slash);
            d.dir = true;
            extra.push_back(std::move(d));
        }
    for (auto& d : extra) e.push_back(std::move(d));
    // Chave de árvore: cada pedaço com 0 (pasta) ou 1 (arquivo) na frente; as pastas vêm antes.
    std::vector<std::pair<std::wstring, size_t>> keys(e.size());
    for (size_t i = 0; i < e.size(); i++) {
        const std::wstring low = Lower(e[i].path);
        std::wstring key;
        size_t start = 0;
        for (size_t slash; (slash = low.find(L'/', start)) != std::wstring::npos; start = slash + 1)
            key += L'0' + low.substr(start, slash - start) + L'\x01';
        key += (e[i].dir ? L'0' : L'1') + low.substr(start);
        keys[i] = {std::move(key), i};
    }
    std::sort(keys.begin(), keys.end());
    std::vector<PeekEntry> sorted;
    sorted.reserve(e.size());
    ULONGLONG unpacked = 0;
    size_t files = 0, folders = 0;
    for (auto& [key, i] : keys) {
        PeekEntry x = std::move(e[i]);
        x.depth = int(std::count(x.path.begin(), x.path.end(), L'/'));
        const size_t slash = x.path.rfind(L'/');
        x.name = slash == std::wstring::npos ? x.path : x.path.substr(slash + 1);
        unpacked += x.size;
        (x.dir ? folders : files)++;
        sorted.push_back(std::move(x));
    }
    e.swap(sorted);
    std::lock_guard l(load.m);
    load.unpacked = unpacked;
    load.files = files;
    load.dirs = folders;
}

////////////////////////////////////////////////////////////////////////////////
// Linha de execução: lê o conteúdo e o deixa pronto no tamanho de exibição.

void PeekLoader(std::shared_ptr<PeekLoad> load, std::wstring path, PeekKind kind, bool video, float scale, float maxW,
                float maxH, float boxW, float boxH) {
    auto meta = [&](UINT w, UINT h) {
        {
            std::lock_guard l(load->m);
            load->natW = w;
            load->natH = h;
        }
        SetEvent(load->metaReady);
    };
    auto fit = [&](float w, float h, float scaleCap) {
        const float k = std::min({scaleCap, maxW / std::max(1.0f, w), maxH / std::max(1.0f, h)});
        std::lock_guard l(load->m);
        load->dispW = std::max(1u, UINT(std::lround(w * k)));
        load->dispH = std::max(1u, UINT(std::lround(h * k)));
    };
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IWICImagingFactory> wic;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
    bool ok = false;
    if (wic && kind == PeekKind::Image) {
        ComPtr<IWICBitmapDecoder> dec;
        ComPtr<IWICBitmapFrameDecode> frame;
        UINT w = 0, h = 0;
        if (SUCCEEDED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                                     WICDecodeMetadataCacheOnDemand, &dec)) &&
            SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w && h) {
            const int orient = ReadOrientation(frame.Get());
            const bool turn = orient >= 5;
            meta(turn ? h : w, turn ? w : h);
            fit(float(turn ? h : w), float(turn ? w : h), 1.0f);
            UINT dw, dh;
            {
                std::lock_guard l(load->m);
                dw = turn ? load->dispH : load->dispW;
                dh = turn ? load->dispW : load->dispH;
            }
            static const WICBitmapTransformOptions transforms[9] = {
                WICBitmapTransformRotate0, WICBitmapTransformRotate0, WICBitmapTransformFlipHorizontal,
                WICBitmapTransformRotate180, WICBitmapTransformFlipVertical,
                WICBitmapTransformOptions(WICBitmapTransformRotate90 | WICBitmapTransformFlipHorizontal),
                WICBitmapTransformRotate90,
                WICBitmapTransformOptions(WICBitmapTransformRotate270 | WICBitmapTransformFlipHorizontal),
                WICBitmapTransformRotate270};
            ComPtr<IWICFormatConverter> conv;
            ComPtr<IWICBitmapScaler> scaler;
            ComPtr<IWICBitmapFlipRotator> rot;
            ComPtr<IWICBitmap> out;
            if (!load->stop && SUCCEEDED(wic->CreateFormatConverter(&conv)) &&
                SUCCEEDED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr,
                                           0, WICBitmapPaletteTypeCustom)) &&
                SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(conv.Get(), dw, dh,
                                             dw == w && dh == h ? WICBitmapInterpolationModeNearestNeighbor
                                                                : WICBitmapInterpolationMode(4) /* HighQualityCubic */)) &&
                SUCCEEDED(wic->CreateBitmapFlipRotator(&rot)) &&
                SUCCEEDED(rot->Initialize(scaler.Get(), transforms[orient >= 1 && orient <= 8 ? orient : 1])) &&
                SUCCEEDED(wic->CreateBitmapFromSource(rot.Get(), WICBitmapCacheOnLoad, &out))) {
                std::lock_guard l(load->m);
                load->image = out;
                ok = true;
            }
        }
    } else if (wic && kind == PeekKind::Pdf) {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
        } catch (...) {
        }
        try {
            using namespace winrt::Windows::Data::Pdf;
            using namespace winrt::Windows::Storage;
            auto doc = PdfDocument::LoadFromFileAsync(StorageFile::GetFileFromPathAsync(winrt::hstring(path)).get()).get();
            auto page = doc.GetPage(0);
            const auto size = page.Size();
            {
                std::lock_guard l(load->m);
                load->pages = doc.PageCount();
            }
            meta(UINT(std::lround(size.Width)), UINT(std::lround(size.Height)));
            // A página a 100% (os DIPs dela na escala do monitor), sem passar da caixa.
            fit(size.Width * scale, size.Height * scale, 1.0f);
            UINT dw, dh;
            {
                std::lock_guard l(load->m);
                dw = load->dispW;
                dh = load->dispH;
            }
            PdfPageRenderOptions opt;
            opt.DestinationWidth(dw);
            opt.DestinationHeight(dh);
            winrt::Windows::Storage::Streams::InMemoryRandomAccessStream stream;
            page.RenderToStreamAsync(stream, opt).get();
            ComPtr<IStream> istream;
            ComPtr<IWICBitmapDecoder> dec;
            ComPtr<IWICBitmapFrameDecode> frame;
            ComPtr<IWICFormatConverter> conv;
            ComPtr<IWICBitmap> out;
            if (SUCCEEDED(CreateStreamOverRandomAccessStream(winrt::get_unknown(stream), IID_PPV_ARGS(&istream))) &&
                SUCCEEDED(wic->CreateDecoderFromStream(istream.Get(), nullptr, WICDecodeMetadataCacheOnDemand, &dec)) &&
                SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(wic->CreateFormatConverter(&conv)) &&
                SUCCEEDED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr,
                                           0, WICBitmapPaletteTypeCustom)) &&
                SUCCEEDED(wic->CreateBitmapFromSource(conv.Get(), WICBitmapCacheOnLoad, &out))) {
                std::lock_guard l(load->m);
                load->image = out;
                ok = true;
            }
        } catch (...) {
        }
        SetEvent(load->metaReady);
    } else if (wic && kind == PeekKind::Thumb) {
        SetEvent(load->metaReady);  // A caixa é fixa.
        const int size = int(std::lround(std::max(boxW, boxH)));
        if (auto img = ShellImage(wic.Get(), path, size, SIIGBF_RESIZETOFIT)) {
            UINT w = 0, h = 0;
            img->GetSize(&w, &h);
            const float k = std::min({1.0f, boxW / std::max(1u, w), boxH / std::max(1u, h)});
            std::lock_guard l(load->m);
            load->dispW = std::max(1u, UINT(std::lround(w * k)));
            load->dispH = std::max(1u, UINT(std::lround(h * k)));
            load->image = img;
            ok = true;
        }
        // Detalhes de mídia.
        ComPtr<IShellItem2> item;
        if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item)))) {
            static const PROPERTYKEY kDuration{{0x64440490, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}}, 3};
            static const PROPERTYKEY kFrameW{{0x64440491, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}}, 3};
            static const PROPERTYKEY kFrameH{{0x64440491, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}}, 4};
            std::wstring extra;
            ULONGLONG duration = 0;
            ULONG fw = 0, fh = 0;
            if (SUCCEEDED(item->GetUInt64(kDuration, &duration)) && duration) extra += L" · " + DurationText(duration);
            if (video && SUCCEEDED(item->GetUInt32(kFrameW, &fw)) && SUCCEEDED(item->GetUInt32(kFrameH, &fh)) && fw && fh)
                extra += L" · " + std::to_wstring(fw) + L" × " + std::to_wstring(fh);
            std::lock_guard l(load->m);
            load->extra = extra;
        }
    } else if (kind == PeekKind::Audio) {
        SetEvent(load->metaReady);
        MFStartup(MF_VERSION);
        MediaInfo mi;
        if (ProbeMedia(path, mi) && mi.audio) {
            {
                std::lock_guard l(load->m);
                load->duration = mi.duration;
            }
            load->gen++;
            ok = true;
        }
        // A capa do disco, se o arquivo tiver uma.
        if (wic && !load->stop)
            if (auto art = ShellImage(wic.Get(), path, int(std::lround(kPeekWaveH * scale)), SIIGBF_THUMBNAILONLY)) {
                std::lock_guard l(load->m);
                load->image = art;
                load->gen++;
            }
        // Um pico a cada 3 DIPs de largura.
        std::vector<float> peaks;
        LONGLONG duration = 0;
        const size_t buckets = size_t(std::max(16.0f, std::round(boxW / (3 * scale))));
        if (ok && !load->stop && AudioPeaks(path, buckets, peaks, duration, &load->stop)) {
            std::lock_guard l(load->m);
            load->peaks.swap(peaks);
            if (duration > 0) load->duration = duration;
            load->gen++;
        }
        MFShutdown();
    } else if (kind == PeekKind::Archive) {
        SetEvent(load->metaReady);
        std::vector<PeekEntry> entries;
        const bool zip = ExtOf(path) == L".zip";
        ok = zip ? ReadZipListing(path, *load, entries) : false;
        if (!ok && !load->stop) ok = ReadTarListing(path, *load, entries);
        if (ok) {
            FinishEntries(entries, *load);
            std::lock_guard l(load->m);
            load->entries.swap(entries);
        }
        load->gen++;
    }
    if (!ok) load->failed = true;
    load->done = true;
    SetEvent(load->metaReady);
    wic.Reset();
    CoUninitialize();
    SetEvent(load->finished);
}

////////////////////////////////////////////////////////////////////////////////
// O arquivo no cartão agora, e a sessão (a lista da pasta e o tamanho do cartão).

struct PeekFile {
    std::wstring path, name, info, type;
    ULONGLONG bytes = 0;
    PeekKind kind = PeekKind::Thumb;
    bool video = false, folder = false;
    std::shared_ptr<PeekLoad> load;
    float boxW = 0, boxH = 0;  // A caixa fixa da miniatura (pixels).
    double openedT0 = 0;
    ComPtr<ID2D1Bitmap1> bmp;
    double shownT0 = -1;
    int loadGen = -1;
    std::wstring text;
    int textLines = 0;
    ComPtr<IDWriteTextLayout> layout;
    // Vídeo.
    std::shared_ptr<VideoFeed> feed;
    bool known = false, mediaFailed = false;
    MediaInfo media;
    UINT32 drawRotation = 0;
    ComPtr<ID2D1Bitmap1> frame;
    int frameGen = -1;
    LONGLONG frameTs = -1;
    // Som.
    std::unique_ptr<AudioOut> audio;
    std::vector<float> peaks;
    bool playing = false;
    // Vídeo e som: a agulha (parado) e a duração.
    LONGLONG pos = 0, duration = 0;
    // Pacotes.
    std::vector<PeekEntry> entries;
    bool entriesTaken = false;
    Scroller sc;
};

struct PeekSession {
    std::vector<std::wstring> files;
    size_t index = 0;
    HWND view = nullptr;
    UINT selectMsg = 0;
    float maxW = 0, maxH = 0;  // A caixa do conteúdo, no máximo (pixels).
    D2D1_RECT_F from{}, to{};
    double resizeT0 = -1e9;
    ComPtr<IDWriteTextFormat> fMono, fIcon, fRow, fRowRight, fPlay;
    bool activated = false;
    std::vector<std::shared_ptr<PeekLoad>> loads;  // Para esperar no fim (fora do Explorer).
    // Onde clicar (pixels), do último quadro.
    D2D1_RECT_F playRect{}, trackRect{}, waveRect{}, videoRect{};
    int hot = 0, downHot = 0;  // 1 tocar/pausar, 2 barra de tempo, 3 forma de onda, 4 vídeo.
    POINT mouse{-1, -1};
    bool seeking = false, wasPlaying = false;
};
PeekFile pf;
PeekSession pv;

bool PeekMedia() { return pf.kind == PeekKind::Video || pf.kind == PeekKind::Audio; }

LONGLONG PeekPosition() {
    if (pv.seeking) return pf.pos;
    if (pf.kind == PeekKind::Video && pf.feed && pf.feed->playing && pf.frameTs >= 0) return pf.frameTs;
    if (pf.kind == PeekKind::Audio && pf.playing && pf.audio && pf.audio->position >= 0) return pf.audio->position;
    return pf.pos;
}

bool PeekPlaying() {
    if (pf.kind == PeekKind::Video) return pf.feed && pf.feed->playing;
    return pf.kind == PeekKind::Audio && pf.playing;
}

void ClosePeekFile() {
    if (pf.feed) pf.feed->Stop();
    if (pf.audio) {
        // Parar o som espera a linha dele: numa linha à parte, para a troca de arquivo não perder quadro.
        pf.audio->stop = true;
        AudioOut* audio = pf.audio.release();
        Detached([audio] { delete audio; });
    }
    if (pf.load) pf.load->stop = true;
    pv.seeking = false;
    pv.hot = 0;
    pf = PeekFile{};
    // Nunca sem carga: um arquivo que sumiu mostra "Não deu para mostrar".
    pf.load = std::make_shared<PeekLoad>();
    pf.load->done = true;
    pf.load->failed = true;
    SetEvent(pf.load->metaReady);
    SetEvent(pf.load->finished);
}

bool OpenPeekFile(const std::wstring& path, bool first) {
    const DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) return false;
    pf.path = path;
    pf.name = NameOf(path);
    pf.folder = (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
    pf.openedT0 = NowMs();
    const Kind kind = pf.folder ? kOther : KindOf(path);
    pf.video = kind == kVideo;
    pf.kind = pf.folder                                  ? PeekKind::Thumb
              : kind == kImage && ExtOf(path) != L".ico" ? PeekKind::Image
              : kind == kPdf                             ? PeekKind::Pdf
              : kind == kVideo                           ? PeekKind::Video
              : kind == kAudio                           ? PeekKind::Audio
              : kind == kArchive                         ? PeekKind::Archive
              : IsTextFile(path)                         ? PeekKind::Text
                                                         : PeekKind::Thumb;
    const float s = t.s ? t.s : 1.0f;
    // Detalhes: tipo e tamanho; o resto vem com o conteúdo.
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(path.c_str(), attrs, &sfi, sizeof(sfi), SHGFI_TYPENAME | SHGFI_USEFILEATTRIBUTES)) pf.type = sfi.szTypeName;
    if (!pf.folder && !ExtOf(path).empty()) {
        std::wstring ext = ExtOf(path).substr(1);
        for (auto& c : ext) c = wchar_t(towupper(c));
        if (ext.size() <= 5) pf.type = ext;
        if (Lower(ExtOf(StemOf(path))) == L".tar") pf.type = L"TAR." + ext;  // pacote.tar.gz
    }
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (!pf.folder && GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad))
        pf.bytes = (ULONGLONG(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
    pf.info = pf.folder ? L"Pasta" : pf.type + L" · " + SizeText(pf.bytes);
    if (pf.folder) {
        int items = 0;
        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW((path + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, 0);
        if (f != INVALID_HANDLE_VALUE) {
            do {
                if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L"..")) items++;
            } while (items < 10000 && FindNextFileW(f, &fd));
            FindClose(f);
        }
        pf.info = L"Pasta · " + std::to_wstring(items) + (items == 1 ? L" item" : L" itens");
    }
    pf.load = std::make_shared<PeekLoad>();
    pv.loads.push_back(pf.load);
    if (pf.kind == PeekKind::Text) {
        const int maxLines = std::max(4, int(pv.maxH / (kPeekLineDip * s)));
        pf.text = ReadTextStart(path, maxLines, pf.textLines);
        pf.textLines = std::min(pf.textLines, maxLines);
        pf.load->done = true;
        SetEvent(pf.load->metaReady);
        SetEvent(pf.load->finished);
        pf.shownT0 = NowMs();
        return true;
    }
    if (pf.kind == PeekKind::Video) {
        // O vídeo toca sozinho, com som, assim que abrir.
        pf.load->done = true;
        SetEvent(pf.load->metaReady);
        SetEvent(pf.load->finished);
        pf.feed = std::make_shared<VideoFeed>();
        auto f = pf.feed;
        const std::wstring p = path;
        const float bw = pv.maxW, bh = pv.maxH - kPeekBarDip * s;
        Detached([f, p, bw, bh] { VideoFeedThread(f, p, bw, bh); });
        for (int i = 0; first && i < 80; i++) {  // O cartão já nasce do tamanho do vídeo.
            {
                std::lock_guard l(f->m);
                if (f->opened) break;
            }
            Sleep(5);
        }
        return true;
    }
    if (pf.kind == PeekKind::Audio) {
        pf.audio = std::make_unique<AudioOut>();
        pf.audio->Play(path, 0, 0);
        pf.playing = true;
    }
    pf.boxW = pf.kind == PeekKind::Thumb ? 256 * s : pf.kind == PeekKind::Audio ? (kPeekAudioW - kPeekWaveH - 12) * s : pv.maxW;
    pf.boxH = pf.kind == PeekKind::Thumb ? 256 * s : pv.maxH;
    auto load = pf.load;
    const std::wstring p = path;
    const PeekKind k = pf.kind;
    const bool video = pf.video;
    const float maxW = pv.maxW, maxH = pv.maxH, boxW = pf.boxW, boxH = pf.boxH;
    Detached([load, p, k, video, s, maxW, maxH, boxW, boxH] { PeekLoader(load, p, k, video, s, maxW, maxH, boxW, boxH); });
    // Na primeira vez, espera o tamanho natural (rápido) para o cartão já nascer do tamanho certo.
    if (first) WaitForSingleObject(pf.load->metaReady, pf.kind == PeekKind::Archive ? 0 : 300);
    if (first && pf.kind == PeekKind::Archive)
        for (int i = 0; i < 60 && !pf.load->done; i++) Sleep(5);
    return true;
}

// O que chegou das linhas de execução: o quadro, a imagem, a lista do pacote, a forma de onda.
void PeekSync() {
    auto& load = *pf.load;
    const bool image = pf.kind == PeekKind::Image || pf.kind == PeekKind::Pdf || pf.kind == PeekKind::Thumb;
    if (image && !pf.bmp && pf.shownT0 < 0 && load.done) {
        ComPtr<IWICBitmap> img;
        {
            std::lock_guard l(load.m);
            img = load.image;
            if (!load.extra.empty()) pf.info += load.extra;
            if (pf.kind == PeekKind::Image && load.natW)
                pf.info = pf.type + L" · " + std::to_wstring(load.natW) + L" × " + std::to_wstring(load.natH) + L" · " +
                          SizeText(pf.bytes);
            else if (pf.kind == PeekKind::Pdf && load.pages)
                pf.info = pf.type + L" · " + std::to_wstring(load.pages) + (load.pages == 1 ? L" página" : L" páginas") +
                          L" · " + SizeText(pf.bytes);
        }
        if (img) pf.bmp = ToD2D(img.Get());
        pf.shownT0 = t.now;
    }
    if (pf.kind == PeekKind::Audio && load.gen != pf.loadGen) {
        pf.loadGen = load.gen;
        ComPtr<IWICBitmap> art;
        {
            std::lock_guard l(load.m);
            pf.duration = load.duration;
            if (!load.peaks.empty() && pf.peaks.empty()) pf.peaks = load.peaks;
            art = load.image;
        }
        if (art && !pf.bmp) pf.bmp = ToD2D(art.Get());
        if (pf.shownT0 < 0) pf.shownT0 = t.now;
        pf.info = pf.type + L" · " + DurationText(ULONGLONG(std::max<LONGLONG>(0, pf.duration))) + L" · " + SizeText(pf.bytes);
    }
    if (pf.kind == PeekKind::Audio && pf.playing && pf.audio && pf.audio->done) {
        pf.playing = false;  // Acabou: a agulha fica no fim.
        pf.pos = pf.duration;
    }
    if (pf.kind == PeekKind::Archive && load.done && !pf.entriesTaken) {
        pf.entriesTaken = true;
        size_t files = 0, dirs = 0;
        ULONGLONG unpacked = 0;
        bool truncated = false;
        {
            std::lock_guard l(load.m);
            pf.entries.swap(load.entries);
            files = load.files;
            dirs = load.dirs;
            unpacked = load.unpacked;
            truncated = load.truncated;
        }
        if (!pf.entries.empty()) {
            pf.info = pf.type + L" · " + (files ? Count(files, L"arquivo", L"arquivos") : L"") +
                      (files && dirs ? L", " : L"") + (dirs ? Count(dirs, L"pasta", L"pastas") : L"") +
                      (truncated ? L" (os primeiros)" : L"") + L" · " + SizeText(pf.bytes) +
                      (unpacked > pf.bytes + pf.bytes / 10 ? L" → " + SizeText(unpacked) : L"");
        }
        pf.shownT0 = t.now;
    }
    if (pf.kind == PeekKind::Video && pf.feed) {
        std::lock_guard l(pf.feed->m);
        if (!pf.known && pf.feed->opened) {
            pf.known = true;
            pf.mediaFailed = pf.feed->failed;
            pf.media = pf.feed->info;
            pf.drawRotation = pf.feed->drawRotation;
            pf.duration = pf.media.duration;
            if (!pf.mediaFailed) {
                pf.info = pf.type + L" · " + std::to_wstring(pf.media.DispW()) + L" × " + std::to_wstring(pf.media.DispH()) +
                          L" · " + DurationText(ULONGLONG(pf.duration)) + L" · " + SizeText(pf.bytes);
                pf.feed->sound = true;
                pf.feed->Play(0, 0);
            }
            pf.shownT0 = t.now;
        }
        if (pf.feed->frameGen != pf.frameGen && !pf.feed->frame.empty()) {
            pf.frameGen = pf.feed->frameGen;
            pf.frameTs = pf.feed->frameTs;
            const UINT32 w = pf.feed->fw, h = pf.feed->fh;
            if (pf.feed->frame.size() >= size_t(w) * h * 4 && w && h) {
                if (pf.frame && pf.frame->GetPixelSize().width == w && pf.frame->GetPixelSize().height == h) {
                    const D2D1_RECT_U all{0, 0, w, h};
                    pf.frame->CopyFromMemory(&all, pf.feed->frame.data(), w * 4);
                } else {
                    pf.frame.Reset();
                    auto props = D2D1::BitmapProperties1(
                        D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
                    t.dc->CreateBitmap(D2D1::SizeU(w, h), pf.feed->frame.data(), w * 4, props, &pf.frame);
                }
            }
        }
        if (!pf.feed->playing && !pv.seeking && pf.frameTs >= 0 && pf.pos != pf.frameTs && pf.known) pf.pos = pf.frameTs;
    }
}

// O tamanho do conteúdo (pixels): false enquanto não se sabe (o cartão fica como está).
bool PeekContentSize(float& w, float& h) {
    const float s = t.s, pad2 = 2 * kPeekPadDip * s, minW = 360 * s - pad2;
    switch (pf.kind) {
        case PeekKind::Text:
            w = std::round(std::min(kPeekTextW * s, pv.maxW));
            h = std::round((std::max(1, pf.textLines) * kPeekLineDip + 4) * s);
            return true;
        case PeekKind::Thumb:
            w = pf.boxW;
            h = pf.boxH;
            return true;
        case PeekKind::Image:
        case PeekKind::Pdf: {
            UINT natW, natH;
            {
                std::lock_guard l(pf.load->m);
                natW = pf.load->natW;
                natH = pf.load->natH;
            }
            if (natW && natH) {
                const float nw = pf.kind == PeekKind::Pdf ? natW * s : float(natW);
                const float nh = pf.kind == PeekKind::Pdf ? natH * s : float(natH);
                const float k = std::min({1.0f, pv.maxW / nw, pv.maxH / nh});
                w = std::round(nw * k);
                h = std::round(nh * k);
                return true;
            }
            if (!pf.load->done) return false;
            w = minW;
            h = 120 * s;
            return true;
        }
        case PeekKind::Video: {
            const float bar = std::round(kPeekBarDip * s);
            if (!pf.known) return false;
            if (pf.mediaFailed || !pf.media.DispW() || !pf.media.DispH()) {
                w = minW;
                h = 120 * s + bar;
                return true;
            }
            const float k = std::min({1.0f, pv.maxW / pf.media.DispW(), (pv.maxH - bar) / pf.media.DispH()});
            w = std::round(pf.media.DispW() * k);
            h = std::round(pf.media.DispH() * k) + bar;
            w = std::max(w, minW);  // A barra de tempo precisa de espaço.
            return true;
        }
        case PeekKind::Audio:
            w = std::round(kPeekAudioW * s);
            h = std::round((kPeekWaveH + kPeekBarDip) * s);
            return true;
        case PeekKind::Archive: {
            if (!pf.entriesTaken) return false;
            const size_t rows = std::clamp<size_t>(pf.entries.size(), 3, kPeekArchiveRows);
            w = std::round(kPeekArchiveW * s);
            h = std::round((rows * kPeekRowDip + 8) * s);
            return true;
        }
    }
    return false;
}

D2D1_RECT_F PeekWantRect() {
    const float s = t.s;
    float w = 0, h = 0;
    if (!PeekContentSize(w, h)) {
        if (pv.to.right > pv.to.left && NowMs() - pf.openedT0 < 600) return pv.to;
        w = 480 * s;
        h = 270 * s;
    }
    const float cw = std::round(std::max(360 * s, w + 2 * kPeekPadDip * s));
    const float ch = std::round(kPeekHeadDip * s + h + kPeekPadDip * s);
    const float left = std::round((t.winW - cw) / 2), top = std::round((t.winH - ch) / 2);
    return {left, top, left + cw, top + ch};
}

bool SameRect(const D2D1_RECT_F& a, const D2D1_RECT_F& b) {
    return std::abs(a.left - b.left) < 0.25f && std::abs(a.top - b.top) < 0.25f && std::abs(a.right - b.right) < 0.25f &&
           std::abs(a.bottom - b.bottom) < 0.25f;
}

// Um bitmap girado `rot` graus (sentido horário) cabendo em `r`.
void PeekDrawTurned(ID2D1Bitmap1* b, D2D1_RECT_F r, float alpha, UINT32 rot) {
    if (!b) return;
    const D2D1_SIZE_F z = b->GetSize();
    const bool turned = rot == 90 || rot == 270;
    const float dw = turned ? z.height : z.width, dh = turned ? z.width : z.height;
    const float k = std::min((r.right - r.left) / dw, (r.bottom - r.top) / dh);
    const D2D1_POINT_2F c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    D2D1::Matrix3x2F base;
    t.dc->GetTransform(&base);
    t.dc->SetTransform(D2D1::Matrix3x2F::Rotation(float(rot), c) * base);
    const float w = z.width * k, h = z.height * k;
    t.dc->DrawBitmap(b, {c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2}, alpha, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
    t.dc->SetTransform(base);
}

// A barra de baixo do vídeo e do som: tocar/pausar, o tempo e (no vídeo) a barra de tempo.
void DrawMediaBar(D2D1_RECT_F bar, bool track, float alpha) {
    const float s = t.s, cy = std::round((bar.top + bar.bottom) / 2);
    const LONGLONG pos = PeekPosition(), dur = std::max<LONGLONG>(pf.duration, 0);
    pv.playRect = {bar.left, cy - 16 * s, bar.left + 32 * s, cy + 16 * s};
    if (pv.hot == 1) {
        t.brush->SetColor(Rgba(0xFFFFFF, 0.09f * alpha));
        t.dc->FillRoundedRectangle({pv.playRect, 4 * s, 4 * s}, t.brush.Get());
    }
    Text(std::wstring(1, wchar_t(PeekPlaying() ? 0xE769 : 0xE768)), pv.fIcon.Get(), pv.playRect, Rgba(0xFFFFFF, 0.92f * alpha));
    const float timeL = pv.playRect.right + 8 * s;
    const std::wstring now = DurationText(ULONGLONG(std::clamp<LONGLONG>(pos, 0, std::max<LONGLONG>(dur, 0))));
    if (!track) {
        pv.trackRect = {};
        Text(now + L" / " + DurationText(ULONGLONG(dur)), t.fDetail.Get(), {timeL, bar.top, bar.right, bar.bottom},
             Rgba(0xFFFFFF, 0.75f * alpha));
        return;
    }
    Text(now, t.fDetail.Get(), {timeL, bar.top, timeL + 48 * s, bar.bottom}, Rgba(0xFFFFFF, 0.75f * alpha));
    Text(DurationText(ULONGLONG(dur)), t.fHint.Get(), {bar.right - 48 * s, bar.top, bar.right, bar.bottom},
         Rgba(0xFFFFFF, 0.75f * alpha));
    pv.trackRect = {timeL + 52 * s, bar.top, bar.right - 56 * s, bar.bottom};
    const float x0 = pv.trackRect.left, x1 = pv.trackRect.right;
    const float frac = dur > 0 ? std::clamp(float(double(pos) / double(dur)), 0.0f, 1.0f) : 0.0f;
    const float x = x0 + (x1 - x0) * frac;
    t.brush->SetColor(Rgba(0xFFFFFF, 0.18f * alpha));
    t.dc->FillRoundedRectangle({{x0, cy - 2 * s, x1, cy + 2 * s}, 2 * s, 2 * s}, t.brush.Get());
    t.brush->SetColor(Rgba(t.accent, alpha));
    if (x > x0) t.dc->FillRoundedRectangle({{x0, cy - 2 * s, std::max(x, x0 + 4 * s), cy + 2 * s}, 2 * s, 2 * s}, t.brush.Get());
    if (pv.hot == 2 || pv.seeking) {
        t.brush->SetColor(Rgba(0xFFFFFF, alpha));
        t.dc->FillEllipse({{x, cy}, 6 * s, 6 * s}, t.brush.Get());
    }
}

// A forma de onda: a parte já tocada na cor de destaque; serve de barra de tempo.
void DrawWave(D2D1_RECT_F r, float alpha) {
    const float s = t.s, cy = (r.top + r.bottom) / 2;
    pv.waveRect = r;
    const LONGLONG pos = PeekPosition();
    const float frac = pf.duration > 0 ? std::clamp(float(double(pos) / double(pf.duration)), 0.0f, 1.0f) : 0.0f;
    const float progX = r.left + (r.right - r.left) * frac;
    if (pf.peaks.empty()) {
        t.brush->SetColor(Rgba(0xFFFFFF, 0.18f * alpha));
        t.dc->FillRectangle({r.left, cy - 1 * s, r.right, cy + 1 * s}, t.brush.Get());
        t.brush->SetColor(Rgba(t.accent, alpha));
        t.dc->FillRectangle({r.left, cy - 1 * s, progX, cy + 1 * s}, t.brush.Get());
    } else {
        const size_t n = pf.peaks.size();
        const float step = (r.right - r.left) / float(n), barW = std::max(1.0f, std::round(step * 0.66f));
        const float waveIn = pf.shownT0 < 0 ? 0.0f : Phase(pf.shownT0, kThumbMs);
        for (size_t i = 0; i < n; i++) {
            const float x = std::round(r.left + i * step);
            const float h = std::max(2 * s, pf.peaks[i] * (r.bottom - r.top) * 0.92f * waveIn);
            const bool played = x + barW <= progX;
            t.brush->SetColor(played ? Rgba(t.accent, alpha) : Rgba(0xFFFFFF, 0.32f * alpha));
            t.dc->FillRectangle({x, std::round(cy - h / 2), x + barW, std::round(cy + h / 2)}, t.brush.Get());
        }
    }
    if (pv.hot == 3 && !pv.seeking) {  // Onde o clique vai levar.
        t.brush->SetColor(Rgba(0xFFFFFF, 0.35f * alpha));
        const float x = std::clamp(float(pv.mouse.x), r.left, r.right);
        t.dc->FillRectangle({x, r.top, x + 1 * s, r.bottom}, t.brush.Get());
    }
    t.brush->SetColor(Rgba(0xFFFFFF, 0.9f * alpha));
    t.dc->FillRectangle({std::round(progX), r.top, std::round(progX) + 2 * s, r.bottom}, t.brush.Get());
}

void DrawArchive(D2D1_RECT_F box, float alpha) {
    const float s = t.s, rowH = kPeekRowDip * s;
    if (pf.entries.empty()) {
        if (pf.entriesTaken)
            Text(pf.load->failed ? L"Não deu para ler o que tem dentro" : L"Vazio", t.fBodyCenter.Get(), box,
                 Rgba(0xFFFFFF, 0.55f * alpha));
        return;
    }
    pf.sc.view = {box.left, box.top + 4 * s, box.right, box.bottom - 4 * s};
    pf.sc.SetContent(pf.entries.size() * rowH);
    const size_t first = size_t(std::max(0.0f, pf.sc.pos / rowH));
    t.dc->PushAxisAlignedClip(pf.sc.view, D2D1_ANTIALIAS_MODE_ALIASED);
    for (size_t i = first; i < pf.entries.size(); i++) {
        const float top = pf.sc.view.top + i * rowH - pf.sc.pos;
        if (top > pf.sc.view.bottom) break;
        const PeekEntry& e = pf.entries[i];
        const float indent = std::min(e.depth, 8) * 16 * s, x = box.left + 6 * s + indent;
        const D2D1_RECT_F icon{x, top, x + 20 * s, top + rowH};
        Text(std::wstring(1, wchar_t(e.dir ? 0xE8B7 : 0xE7C3)), pv.fIcon.Get(), icon,
             e.dir ? Rgba(0xFFC83D, 0.95f * alpha) : Rgba(0xFFFFFF, 0.62f * alpha));
        const float sizeW = e.dir ? 0 : 84 * s;
        Text(e.name, pv.fRow.Get(), {icon.right + 6 * s, top, box.right - 14 * s - sizeW, top + rowH},
             Rgba(0xFFFFFF, 0.9f * alpha));
        if (!e.dir)
            Text(SizeText(e.size), pv.fRowRight.Get(), {box.right - 14 * s - sizeW, top, box.right - 14 * s, top + rowH},
                 Rgba(0xFFFFFF, 0.5f * alpha));
    }
    t.dc->PopAxisAlignedClip();
    pf.sc.Draw();
}

bool PeekStep(double dt) {
    PeekSync();
    t.alive = PeekPlaying();
    // O cartão acompanha o arquivo, devagar-rápido-devagar.
    const D2D1_RECT_F want = PeekWantRect();
    if (!SameRect(want, pv.to)) {
        pv.from = t.card;
        pv.to = want;
        pv.resizeT0 = t.now;
    }
    const float k = float(EaseInOut((t.now - pv.resizeT0) / kPeekResizeMs));
    const D2D1_RECT_F r = k >= 1 ? pv.to
                                 : D2D1_RECT_F{std::round(pv.from.left + (pv.to.left - pv.from.left) * k),
                                               std::round(pv.from.top + (pv.to.top - pv.from.top) * k),
                                               std::round(pv.from.right + (pv.to.right - pv.from.right) * k),
                                               std::round(pv.from.bottom + (pv.to.bottom - pv.from.bottom) * k)};
    if (!SameRect(r, t.card)) SetCardRect(r);
    pf.sc.Update(dt);
    BeginCard();
    const float s = t.s;
    const bool many = pv.files.size() > 1;
    const float countW = many ? 72 * s : 0;
    const D2D1_RECT_F head{t.card.left + 16 * s, t.card.top + 12 * s, t.card.right - 48 * s - countW, t.card.top + 32 * s};
    Text(pf.name, t.fTitle.Get(), head, Rgba(0xFFFFFF, 0.95f));
    Text(pf.info, t.fDetail.Get(), {head.left, head.bottom + 2 * s, head.right, head.bottom + 20 * s}, Rgba(0xFFFFFF, 0.62f));
    if (many)
        Text(std::to_wstring(pv.index + 1) + L" de " + std::to_wstring(pv.files.size()), t.fHint.Get(),
             {t.card.right - 44 * s - countW, t.card.top + 12 * s, t.card.right - 44 * s, t.card.top + 32 * s},
             Rgba(0xFFFFFF, 0.5f));
    DrawCloseButton();
    const D2D1_RECT_F box{t.card.left + kPeekPadDip * s, t.card.top + kPeekHeadDip * s, t.card.right - kPeekPadDip * s,
                          t.card.bottom - kPeekPadDip * s};
    const float alpha = pf.shownT0 < 0 ? 0.0f : Phase(pf.shownT0, kThumbMs);
    t.dc->PushAxisAlignedClip(box, D2D1_ANTIALIAS_MODE_ALIASED);
    switch (pf.kind) {
        case PeekKind::Text:
            if (!pf.layout && t.dw && pv.fMono && !pf.text.empty())
                t.dw->CreateTextLayout(pf.text.c_str(), UINT32(pf.text.size()), pv.fMono.Get(), std::min(kPeekTextW * s, pv.maxW),
                                       box.bottom - box.top, &pf.layout);
            if (pf.layout) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.86f * alpha));
                t.dc->DrawTextLayout({box.left + 4 * s, box.top}, pf.layout.Get(), t.brush.Get());
            } else if (pf.text.empty()) {
                Text(L"(arquivo vazio)", t.fBodyCenter.Get(), box, Rgba(0xFFFFFF, 0.5f));
            }
            break;
        case PeekKind::Video: {
            const D2D1_RECT_F bar{box.left, box.bottom - std::round(kPeekBarDip * s), box.right, box.bottom};
            pv.videoRect = {box.left, box.top, box.right, bar.top};
            if (pf.frame) {
                PeekDrawTurned(pf.frame.Get(), pv.videoRect, alpha, pf.drawRotation);
                if (!PeekPlaying() && !pv.seeking) {  // Parado: o botão de tocar no meio.
                    const D2D1_POINT_2F c{(pv.videoRect.left + pv.videoRect.right) / 2, (pv.videoRect.top + pv.videoRect.bottom) / 2};
                    t.brush->SetColor(Rgba(0, 0.5f * alpha));
                    t.dc->FillEllipse({c, 28 * s, 28 * s}, t.brush.Get());
                    Text(std::wstring(1, wchar_t(0xE768)), pv.fPlay.Get(), {c.x - 28 * s + 3 * s, c.y - 28 * s, c.x + 28 * s + 3 * s, c.y + 28 * s},
                         Rgba(0xFFFFFF, 0.95f * alpha));
                }
            } else if (pf.known && pf.mediaFailed) {
                Text(L"Não deu para tocar este vídeo", t.fBodyCenter.Get(), pv.videoRect, Rgba(0xFFFFFF, 0.55f));
            }
            if (pf.known && !pf.mediaFailed) DrawMediaBar(bar, true, alpha);
            break;
        }
        case PeekKind::Audio: {
            const D2D1_RECT_F bar{box.left, box.bottom - std::round(kPeekBarDip * s), box.right, box.bottom};
            float waveL = box.left;
            if (pf.bmp) {  // A capa.
                const float side = bar.top - box.top;
                t.dc->DrawBitmap(pf.bmp.Get(), {box.left, box.top, box.left + side, box.top + side}, alpha,
                                 D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                waveL += side + 12 * s;
            }
            if (pf.load->failed && pf.load->done && pf.peaks.empty() && pf.duration <= 0) {
                Text(L"Não deu para tocar este arquivo", t.fBodyCenter.Get(), {waveL, box.top, box.right, bar.top},
                     Rgba(0xFFFFFF, 0.55f));
                break;
            }
            DrawWave({waveL, box.top + 8 * s, box.right, bar.top - 8 * s}, std::max(alpha, 0.6f));
            DrawMediaBar(bar, false, 1.0f);
            break;
        }
        case PeekKind::Archive:
            DrawArchive(box, alpha);
            break;
        default:
            if (pf.bmp) {
                UINT w, h;
                {
                    std::lock_guard l(pf.load->m);
                    w = pf.load->dispW;
                    h = pf.load->dispH;
                }
                const D2D1_SIZE_F bs = pf.bmp->GetSize();
                if (!w || !h) {
                    w = UINT(bs.width);
                    h = UINT(bs.height);
                }
                const float kk = std::min({1.0f, (box.right - box.left) / float(w), (box.bottom - box.top) / float(h)});
                const float dw = std::round(w * kk), dh = std::round(h * kk);
                const float cx = std::round((box.left + box.right - dw) / 2), cy = std::round((box.top + box.bottom - dh) / 2);
                const bool exact = std::abs(bs.width - dw) < 0.5f && std::abs(bs.height - dh) < 0.5f;
                t.dc->DrawBitmap(pf.bmp.Get(), {cx, cy, cx + dw, cy + dh}, alpha,
                                 exact ? D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR : D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
            } else if (pf.shownT0 >= 0) {
                Text(L"Não deu para mostrar este arquivo", t.fBodyCenter.Get(), box, Rgba(0xFFFFFF, 0.55f * alpha));
            }
    }
    t.dc->PopAxisAlignedClip();
    EndCard();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Teclado e mouse.

void PeekGo(int dir) {
    bool closed = false;
    for (ptrdiff_t i = ptrdiff_t(pv.index) + dir; i >= 0 && i < ptrdiff_t(pv.files.size()); i += dir) {
        ClosePeekFile();
        closed = true;
        if (!OpenPeekFile(pv.files[size_t(i)], false)) continue;  // Apagado nesse meio-tempo: o próximo.
        pv.index = size_t(i);
        Log(L"espiar: %ls (%zu de %zu)", pf.name.c_str(), pv.index + 1, pv.files.size());
        if (pv.view && IsWindow(pv.view)) PostMessageW(pv.view, pv.selectMsg, pv.index, 0);
        return;
    }
    // Nenhum dos próximos abriu: volta ao de agora. Nas pontas, nada muda.
    if (closed && !OpenPeekFile(pv.files[pv.index], false)) pf.name = NameOf(pv.files[pv.index]);
}

LONGLONG PeekTimeAt(POINT p, const D2D1_RECT_F& r) {
    const float frac = std::clamp((p.x - r.left) / std::max(1.0f, r.right - r.left), 0.0f, 1.0f);
    return LONGLONG(double(frac) * double(std::max<LONGLONG>(pf.duration, 0)));
}

void PeekToggle() {
    Log(L"espiar: %ls em %.2f s", PeekPlaying() ? L"pausa" : L"toca", PeekPosition() / 1e7);
    if (pf.kind == PeekKind::Video && pf.feed && pf.known && !pf.mediaFailed) {
        if (pf.feed->playing) {
            pf.feed->Pause();
            if (pf.frameTs >= 0) pf.pos = pf.frameTs;
        } else {
            const LONGLONG from = pf.pos >= pf.duration - 2000000 ? 0 : pf.pos;  // No fim: do começo.
            pf.pos = from;
            pf.feed->Play(from, 0);
        }
    } else if (pf.kind == PeekKind::Audio && pf.audio) {
        if (pf.playing) {
            if (pf.audio->position >= 0) pf.pos = pf.audio->position;
            pf.audio->Halt();
            pf.playing = false;
        } else {
            if (pf.pos >= pf.duration - 2000000) pf.pos = 0;
            pf.audio->Play(pf.path, pf.pos, 0);
            pf.playing = true;
        }
    }
}

void PeekSeekTo(LONGLONG ts) {
    pf.pos = ts;
    if (pf.kind == PeekKind::Video && pf.feed) pf.feed->Show(ts);
}

// O que está sob o ponteiro (cada clique confere de novo: não depende do último movimento).
int PeekHit(POINT p) {
    if (!PeekMedia() || !InCard(p)) return 0;
    if (InRect(p, pv.playRect)) return 1;
    if (pf.kind == PeekKind::Video && InRect(p, pv.trackRect)) return 2;
    if (pf.kind == PeekKind::Audio && InRect(p, pv.waveRect)) return 3;
    if (pf.kind == PeekKind::Video && InRect(p, pv.videoRect)) return 4;
    return 0;
}

void PeekMove(POINT p) {
    pv.mouse = p;
    t.hoverX = InRect(p, t.CloseRect());
    if (pv.seeking) {
        PeekSeekTo(PeekTimeAt(p, pf.kind == PeekKind::Audio ? pv.waveRect : pv.trackRect));
        return;
    }
    if (pf.sc.dragging) {
        pf.sc.Drag(p);
        return;
    }
    pf.sc.hot = pf.kind == PeekKind::Archive && pf.sc.OnBar(p);
    pv.hot = PeekHit(p);
}

void PeekDown(POINT p) {
    pv.mouse = p;
    pv.hot = pv.downHot = PeekHit(p);
    if (pf.kind == PeekKind::Archive && pf.sc.Down(p)) return;
    if ((pv.hot == 2 || pv.hot == 3) && pf.duration > 0) {
        pv.seeking = true;
        pv.wasPlaying = PeekPlaying();
        if (pf.kind == PeekKind::Audio && pf.playing) {
            pf.audio->Halt();
            pf.playing = false;
        }
        PeekSeekTo(PeekTimeAt(p, pv.hot == 3 ? pv.waveRect : pv.trackRect));
    }
}

void PeekUp(POINT p) {
    if (pf.sc.dragging) {
        pf.sc.dragging = false;
        return;
    }
    if (pv.seeking) {
        pv.seeking = false;
        Log(L"espiar: agulha em %.2f s%ls", pf.pos / 1e7, pv.wasPlaying ? L", continua tocando" : L"");
        if (pv.wasPlaying) {
            if (pf.kind == PeekKind::Video && pf.feed) pf.feed->Play(pf.pos, 0);
            if (pf.kind == PeekKind::Audio && pf.audio) {
                pf.audio->Play(pf.path, pf.pos, 0);
                pf.playing = true;
            }
        }
        return;
    }
    if (InRect(p, t.CloseRect())) {
        StartClose();
        return;
    }
    const int hit = PeekHit(p);
    if ((hit == 1 || hit == 4) && hit == pv.downHot) PeekToggle();
    pv.downHot = 0;
}

LRESULT CALLBACK PeekProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (DragCard(hwnd, msg, wp)) return 0;
    switch (msg) {
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &p);
            if (!InCard(p)) return HTTRANSPARENT;
            if (p.y < t.card.top + kPeekHeadDip * t.s && !InRect(p, t.CloseRect())) return HTCAPTION;
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            PeekMove({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (!t.tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                t.tracking = TrackMouseEvent(&tme);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            t.hoverX = t.tracking = false;
            if (!pv.seeking) pv.hot = 0;
            pf.sc.hot = false;
            return 0;
        case WM_LBUTTONDOWN:
            SetCapture(hwnd);
            PeekDown({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            return 0;
        case WM_LBUTTONUP:
            ReleaseCapture();
            PeekUp({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            return 0;
        case WM_MOUSEWHEEL:
            if (pf.kind == PeekKind::Archive) pf.sc.Wheel(GET_WHEEL_DELTA_WPARAM(wp), 3 * kPeekRowDip * t.s);
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_RETURN) {
                ShellExecuteW(nullptr, nullptr, pf.path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                StartClose();
            } else if (wp == VK_ESCAPE || wp == VK_SPACE) {
                if (g_fgAtStart && IsWindow(g_fgAtStart)) SetForegroundWindow(g_fgAtStart);
                StartClose();
            } else if ((wp == VK_LEFT || wp == VK_RIGHT) && t.closeT0 < 0) {
                PeekGo(wp == VK_LEFT ? -1 : 1);
            }
            return 0;
        case WM_ACTIVATE:
            // Clicar em outra janela fecha, como um menu.
            if (LOWORD(wp) != WA_INACTIVE) pv.activated = true;
            else if (pv.activated) StartClose();
            return 0;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int RunPeek(HINSTANCE inst, const std::vector<std::wstring>& files, size_t index, HWND view) {
    pv = PeekSession{};
    pf = PeekFile{};
    pv.files = files;
    pv.index = std::min(index, files.size() - 1);
    pv.view = view;
    pv.selectMsg = RegisterWindowMessageW(L"LvPeekSelect");

    // A caixa máxima: boa parte da área de trabalho do monitor do cursor.
    POINT cursor;
    GetCursorPos(&cursor);
    HMONITOR mon = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    t.s = s;
    const float workW = float(mi.rcWork.right - mi.rcWork.left), workH = float(mi.rcWork.bottom - mi.rcWork.top);
    pv.maxW = std::max(240 * s, std::round(workW * 0.66f));
    pv.maxH = std::max(160 * s, std::round(workH * 0.80f - (kPeekHeadDip + kPeekPadDip + 56) * s));
    if (!OpenPeekFile(pv.files[pv.index], true)) return 2;

    // A janela tem o tamanho do maior cartão; o cartão muda dentro dela.
    const float maxCardW = std::max({pv.maxW / s, kPeekTextW, kPeekArchiveW, kPeekAudioW}) + 2 * kPeekPadDip;
    const float maxCardH = kPeekHeadDip + pv.maxH / s + kPeekPadDip;
    if (!InitWin(inst, maxCardW, maxCardH, maxCardH, true, PeekProc, kPeekClass)) {
        ClosePeekFile();
        ReleaseWin();
        return 1;
    }
    const wchar_t* mono = FamilyExists(L"Cascadia Mono") ? L"Cascadia Mono" : L"Consolas";
    const wchar_t* text = FamilyExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
    const wchar_t* icons = FamilyExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
    pv.fMono = MakeFormat(mono, DWRITE_FONT_WEIGHT_NORMAL, 13 * t.s, DWRITE_TEXT_ALIGNMENT_LEADING);
    if (pv.fMono) {
        pv.fMono->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        pv.fMono->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, kPeekLineDip * t.s, 14 * t.s);
    }
    pv.fIcon = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 14 * t.s, DWRITE_TEXT_ALIGNMENT_CENTER);
    pv.fPlay = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 20 * t.s, DWRITE_TEXT_ALIGNMENT_CENTER);
    pv.fRow = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 12 * t.s, DWRITE_TEXT_ALIGNMENT_LEADING);
    pv.fRowRight = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 12 * t.s, DWRITE_TEXT_ALIGNMENT_TRAILING);
    if (pv.fRow) {  // Nomes compridos terminam em "…".
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        ComPtr<IDWriteInlineObject> dots;
        if (SUCCEEDED(t.dw->CreateEllipsisTrimmingSign(pv.fRow.Get(), &dots))) pv.fRow->SetTrimming(&trim, dots.Get());
    }
    t.now = NowMs();
    PeekSync();  // O vídeo já aberto: o cartão nasce do tamanho dele.
    pv.from = pv.to = PeekWantRect();
    SetCardRect(pv.to);
    t.openT0 = g_snapT0 = t.now;
    if (pf.kind == PeekKind::Text) pf.shownT0 = t.now;
    Log(L"espiar: %ls (%zu de %zu), cartão %.0f × %.0f DIPs", pf.path.c_str(), pv.index + 1, pv.files.size(),
        (pv.to.right - pv.to.left) / s, (pv.to.bottom - pv.to.top) / s);
    ShowWindow(t.hwnd, SW_SHOW);
    SetForegroundWindow(t.hwnd);
    SetFocus(t.hwnd);
    RunLoop(PeekStep);
    ClosePeekFile();
    ReleaseWin();
    pv.fMono.Reset();
    pv.fIcon.Reset();
    pv.fPlay.Reset();
    pv.fRow.Reset();
    pv.fRowRight.Reset();
    // A janela já sumiu; a miniatura de uma pasta pode ainda estar sendo montada pelo Shell. Sair no meio
    // dela derruba o processo na descarga das DLLs.
    const double until = NowMs() + 5000;
    for (auto& l : pv.loads) WaitForSingleObject(l->finished, DWORD(std::max(0.0, until - NowMs())));
    pv.loads.clear();
    return 0;
}
