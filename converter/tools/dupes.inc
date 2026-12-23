////////////////////////////////////////////////////////////////////////////////
// "Achar duplicados" (destino `dupes`): arquivos com o mesmo conteúdo (não só o mesmo nome) nas pastas
// escolhidas, com as subpastas. Primeiro por tamanho, depois pelos primeiros 64 KB e, só para os que
// ainda empatam, pelo arquivo inteiro (SHA-256). Em cada grupo fica marcada para ficar a cópia mais
// antiga; as outras vão para a Lixeira (dá para desfazer). Nunca deixa marcar todas as cópias de um grupo.
// O progresso aparece também na Media Island.
// "Parecidas": só imagens; cada foto vira um hash de diferença (dHash, 64 bits) da foto reduzida a 9×9 em
// cinza, já em pé; distância de Hamming até 6 = parecidas (a mesma foto em outro tamanho, recomprimida,
// ou fotos em sequência). Em cada grupo fica a de maior resolução.

struct DupFile {
    std::wstring path;
    ULONGLONG size = 0;
    FILETIME modified{};
    UINT w = 0, h = 0;  // Parecidas: a resolução.
};

struct DupScan {
    std::mutex m;
    std::atomic<bool> stop{false}, done{false};
    std::atomic<int> phase{0};  // 0 listando, 1 primeiros 64 KB, 2 arquivo inteiro, 3 olhando as fotos.
    std::atomic<size_t> listed{0}, suspects{0};
    std::atomic<ULONGLONG> total{0}, read{0};
    std::vector<DupFile> files;               // Só os que estão em algum grupo (depois de pronto).
    std::vector<std::vector<size_t>> groups;  // Índices em `files`, o mais antigo primeiro.
    bool truncated = false;
};

using Digest = std::array<BYTE, 32>;

bool HashFile(BCRYPT_ALG_HANDLE alg, const std::wstring& path, ULONGLONG limit, Digest& out, std::vector<BYTE>& buf,
              DupScan& sc) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    BCRYPT_HASH_HANDLE h = nullptr;
    bool ok = BCryptCreateHash(alg, &h, nullptr, 0, nullptr, 0, 0) == 0;
    ULONGLONG left = limit;
    while (ok && left > 0 && !sc.stop) {
        DWORD n = 0;
        if (!ReadFile(f, buf.data(), DWORD(std::min<ULONGLONG>(buf.size(), left)), &n, nullptr)) ok = false;
        if (!n) break;
        ok = ok && BCryptHashData(h, buf.data(), n, 0) == 0;
        left -= n;
        sc.read += n;
    }
    ok = ok && !sc.stop && BCryptFinishHash(h, out.data(), ULONG(out.size()), 0) == 0;
    if (h) BCryptDestroyHash(h);
    CloseHandle(f);
    return ok;
}

bool IsSimilarImage(const std::wstring& path) {
    const std::wstring e = ExtOf(path);
    for (auto x : {L".jpg", L".jpeg", L".jpe", L".jfif", L".png", L".heic", L".heif", L".webp", L".bmp", L".tif", L".tiff",
                   L".gif", L".avif"})
        if (e == x) return true;
    return false;
}

// Lista os arquivos das pastas escolhidas (com subpastas), sem repetir caminhos. Devolve se parou no limite.
bool ListDupFiles(DupScan* sc, const std::vector<std::wstring>& inputs, std::vector<DupFile>& all, bool imagesOnly) {
    std::vector<std::wstring> seen;  // Caminhos já vistos (pasta e arquivo dentro dela, ambos escolhidos).
    constexpr size_t kCap = 300000;
    bool truncated = false;
    auto skipDir = [](const wchar_t* n) {
        for (auto x : {L".git", L"node_modules", L"$RECYCLE.BIN", L"System Volume Information", L".svn", L"__pycache__"})
            if (!_wcsicmp(n, x)) return true;
        return false;
    };
    auto addFile = [&](const std::wstring& path, const WIN32_FIND_DATAW& fd) {
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_OFFLINE |
                                   FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS))
            return;
        const ULONGLONG size = (ULONGLONG(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
        if (!size || (imagesOnly && !IsSimilarImage(path))) return;
        all.push_back({path, size, fd.ftLastWriteTime});
        sc->listed = all.size();
    };
    std::vector<std::wstring> dirs;
    for (auto p : inputs) {
        while (p.size() > 3 && p.back() == L'\\') p.pop_back();
        const std::wstring key = Lower(p);
        if (std::find(seen.begin(), seen.end(), key) != seen.end()) continue;
        seen.push_back(key);
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileExW(p.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, 0);
        const DWORD a = GetFileAttributesW(p.c_str());
        if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) dirs.push_back(p);
        else if (h != INVALID_HANDLE_VALUE) addFile(p, fd);
        if (h != INVALID_HANDLE_VALUE) FindClose(h);
    }
    while (!dirs.empty() && !sc->stop && !truncated) {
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
                if (!(fd.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_SYSTEM)) && !skipDir(fd.cFileName))
                    dirs.push_back(full);
            } else {
                addFile(full, fd);
                if (all.size() >= kCap) truncated = true;
            }
        } while (!truncated && FindNextFileW(h, &fd));
        FindClose(h);
    }
    // Um arquivo escolhido e a pasta dele também: o mesmo caminho duas vezes não é cópia.
    std::sort(all.begin(), all.end(), [](const DupFile& a, const DupFile& b) {
        return a.size != b.size ? a.size < b.size : _wcsicmp(a.path.c_str(), b.path.c_str()) < 0;
    });
    all.erase(std::unique(all.begin(), all.end(),
                          [](const DupFile& a, const DupFile& b) { return !_wcsicmp(a.path.c_str(), b.path.c_str()); }),
              all.end());
    return truncated;
}

void DupWorker(std::shared_ptr<DupScan> sc, std::vector<std::wstring> inputs) {
    std::vector<DupFile> all;
    const bool truncated = ListDupFiles(sc.get(), inputs, all, false);
    // Grupos por tamanho.
    std::vector<std::vector<size_t>> bySize;
    for (size_t i = 0; i < all.size();) {
        size_t j = i;
        while (j < all.size() && all[j].size == all[i].size) j++;
        if (j - i >= 2) {
            bySize.emplace_back();
            for (size_t k = i; k < j; k++) bySize.back().push_back(k);
        }
        i = j;
    }
    constexpr ULONGLONG kHead = 64 * 1024;
    size_t suspects = 0;
    ULONGLONG total = 0;
    for (auto& g : bySize) {
        suspects += g.size();
        total += std::min(all[g[0]].size, kHead) * g.size();
    }
    sc->suspects = suspects;
    sc->total = total;
    sc->read = 0;
    sc->phase = 1;
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    std::vector<BYTE> buf(1 << 20);
    // Divide cada grupo pelo resumo de um trecho (ou do arquivo inteiro).
    auto split = [&](const std::vector<std::vector<size_t>>& in, bool whole) {
        std::vector<std::vector<size_t>> out;
        for (const auto& g : in) {
            if (sc->stop) break;
            std::vector<std::pair<Digest, size_t>> hashed;
            for (size_t i : g) {
                Digest d{};
                if (HashFile(alg, all[i].path, whole ? all[i].size : kHead, d, buf, *sc)) hashed.push_back({d, i});
            }
            std::sort(hashed.begin(), hashed.end());
            for (size_t a = 0; a < hashed.size();) {
                size_t b = a;
                while (b < hashed.size() && hashed[b].first == hashed[a].first) b++;
                if (b - a >= 2) {
                    out.emplace_back();
                    for (size_t k = a; k < b; k++) out.back().push_back(hashed[k].second);
                }
                a = b;
            }
        }
        return out;
    };
    std::vector<std::vector<size_t>> groups;
    if (alg) {
        auto heads = split(bySize, false);
        // Até 64 KB o trecho já é o arquivo inteiro; os maiores conferem tudo.
        std::vector<std::vector<size_t>> small, big;
        ULONGLONG bigTotal = 0;
        for (auto& g : heads) {
            if (all[g[0]].size <= kHead) small.push_back(g);
            else {
                bigTotal += all[g[0]].size * g.size();
                big.push_back(g);
            }
        }
        sc->total = bigTotal;
        sc->read = 0;
        sc->phase = 2;
        groups = std::move(small);
        for (auto& g : split(big, true)) groups.push_back(std::move(g));
        BCryptCloseAlgorithmProvider(alg, 0);
    }
    // Os grupos que liberam mais espaço primeiro; em cada um, o mais antigo primeiro.
    std::sort(groups.begin(), groups.end(), [&](auto& a, auto& b) {
        return all[a[0]].size * (a.size() - 1) > all[b[0]].size * (b.size() - 1);
    });
    std::vector<DupFile> files;
    std::vector<std::vector<size_t>> out;
    for (auto& g : groups) {
        std::sort(g.begin(), g.end(), [&](size_t a, size_t b) {
            const LONG c = CompareFileTime(&all[a].modified, &all[b].modified);
            return c != 0 ? c < 0 : all[a].path.size() < all[b].path.size();
        });
        out.emplace_back();
        for (size_t i : g) {
            out.back().push_back(files.size());
            files.push_back(all[i]);
        }
    }
    {
        std::lock_guard l(sc->m);
        sc->files = std::move(files);
        sc->groups = std::move(out);
        sc->truncated = truncated;
    }
    sc->done = true;
}

// IWICBitmapSourceTransform (wincodec.h do Windows; falta no do compilador): o decodificador entrega a
// imagem já reduzida (JPEG: 1/2, 1/4, 1/8).
struct WicSourceTransform : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CopyPixels(const WICRect* rc, UINT w, UINT h, WICPixelFormatGUID* format,
                                                 WICBitmapTransformOptions transform, UINT stride, UINT size, BYTE* out) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetClosestSize(UINT* w, UINT* h) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetClosestPixelFormat(WICPixelFormatGUID* format) = 0;
    virtual HRESULT STDMETHODCALLTYPE DoesSupportTransform(WICBitmapTransformOptions transform, BOOL* supported) = 0;
};
constexpr GUID kIidWicSourceTransform = {0x3B16811B, 0x6A43, 0x4EC9, {0xB7, 0x13, 0x3D, 0x5A, 0x0C, 0x13, 0xB9, 0x40}};

// dHash de uma foto: reduzida a 9×9 em cinza e posta em pé (orientação EXIF); em cada uma das 8 primeiras
// linhas, 8 comparações de vizinhos. JPEG decodifica já em 1/8 (IWICBitmapSourceTransform), bem mais rápido.
// Falso se não lê, ou se a foto é lisa demais (uma tela preta seria "parecida" com todas).
bool PhotoHash(IWICImagingFactory* wic, const std::wstring& path, UINT64& hash, UINT& w, UINT& h) {
    ComPtr<IWICBitmapDecoder> dec;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) ||
        FAILED(dec->GetFrame(0, &frame)) || FAILED(frame->GetSize(&w, &h)) || !w || !h)
        return false;
    const int orient = ReadOrientation(frame.Get());
    ComPtr<IWICBitmapSource> src = frame;
    ComPtr<WicSourceTransform> tr;
    std::vector<BYTE> reduced;
    ComPtr<IWICBitmap> reducedBmp;
    if (w >= 512 && h >= 512 &&
        SUCCEEDED(frame->QueryInterface(kIidWicSourceTransform, reinterpret_cast<void**>(tr.GetAddressOf())))) {
        UINT sw = std::max(1u, w / 8), sh = std::max(1u, h / 8);
        WICPixelFormatGUID pf = GUID_WICPixelFormat24bppBGR;
        if (SUCCEEDED(tr->GetClosestSize(&sw, &sh)) && SUCCEEDED(tr->GetClosestPixelFormat(&pf)) && sw && sh && sw < w) {
            UINT bpp = 0;
            ComPtr<IWICComponentInfo> ci;
            ComPtr<IWICPixelFormatInfo> pi;
            if (SUCCEEDED(wic->CreateComponentInfo(pf, &ci)) && SUCCEEDED(ci.As(&pi))) pi->GetBitsPerPixel(&bpp);
            const UINT stride = (sw * bpp + 7) / 8;
            reduced.resize(size_t(stride) * sh);
            if (bpp && SUCCEEDED(tr->CopyPixels(nullptr, sw, sh, &pf, WICBitmapTransformRotate0, stride, UINT(reduced.size()),
                                                reduced.data())) &&
                SUCCEEDED(wic->CreateBitmapFromMemory(sw, sh, pf, stride, UINT(reduced.size()), reduced.data(), &reducedBmp)))
                src = reducedBmp;
        }
    }
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICFormatConverter> gray;
    BYTE g[81];
    if (FAILED(wic->CreateBitmapScaler(&scaler)) || FAILED(scaler->Initialize(src.Get(), 9, 9, WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateFormatConverter(&gray)) ||
        FAILED(gray->Initialize(scaler.Get(), GUID_WICPixelFormat8bppGray, WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeCustom)) ||
        FAILED(gray->CopyPixels(nullptr, 9, 81, g)))
        return false;
    // Em pé: o mesmo mapa do RenderSource, numa grade quadrada (W = H = 8).
    BYTE d[81];
    for (UINT y = 0; y < 9; y++)
        for (UINT x = 0; x < 9; x++) {
            UINT X = x, Y = y;
            switch (orient) {
                case 2: X = 8 - x; break;
                case 3: X = 8 - x; Y = 8 - y; break;
                case 4: Y = 8 - y; break;
                case 5: X = y; Y = x; break;
                case 6: X = 8 - y; Y = x; break;
                case 7: X = 8 - y; Y = 8 - x; break;
                case 8: X = y; Y = 8 - x; break;
            }
            d[Y * 9 + X] = g[y * 9 + x];
        }
    const auto mm = std::minmax_element(d, d + 81);
    if (*mm.second - *mm.first < 10) return false;
    hash = 0;
    for (UINT r = 0; r < 8; r++)
        for (UINT c = 0; c < 8; c++) hash = (hash << 1) | (d[r * 9 + c] < d[r * 9 + c + 1] ? 1u : 0u);
    if (orient >= 5) std::swap(w, h);
    return true;
}

void SimilarWorker(std::shared_ptr<DupScan> sc, std::vector<std::wstring> inputs) {
    std::vector<DupFile> all;
    const bool truncated = ListDupFiles(sc.get(), inputs, all, true);
    const size_t n = all.size();
    sc->suspects = n;
    sc->total = n;
    sc->read = 0;
    sc->phase = 3;
    std::vector<UINT64> hashes(n);
    std::vector<char> ok(n, 0);
    std::atomic<size_t> next{0};
    const double t0 = NowMs();
    // Várias linhas de execução em prioridade baixa (rodamos dentro do Explorer: o cartão continua a 180 Hz).
    auto work = [&] {
        SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_BEGIN);
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        {
            ComPtr<IWICImagingFactory> wic;
            if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic)))) {
                for (;;) {
                    const size_t i = next++;
                    if (i >= n || sc->stop) break;
                    ok[i] = PhotoHash(wic.Get(), all[i].path, hashes[i], all[i].w, all[i].h);
                    sc->read += 1;
                }
            }
        }
        CoUninitialize();
        SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_END);
    };
    const unsigned threads = std::clamp(std::thread::hardware_concurrency(), 2u, 8u) - 1;
    std::vector<std::thread> pool;
    for (unsigned k = 0; k < threads; k++)
        pool.emplace_back([&] {
            try {
                work();
            } catch (...) {
                Log(L"parecidas: exceção 0x%08lX", static_cast<unsigned long>(winrt::to_hresult()));
            }
        });
    for (auto& th : pool) th.join();
    // Grupos com um líder: da maior resolução para a menor, cada foto entra no primeiro grupo cuja primeira
    // foto está a até 6 bits; senão abre um grupo. Sem encadear (A~B~C não junta A e C se A e C diferem).
    std::vector<size_t> order;
    for (size_t i = 0; i < n; i++)
        if (ok[i]) order.push_back(i);
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        const ULONGLONG pa = ULONGLONG(all[a].w) * all[a].h, pb = ULONGLONG(all[b].w) * all[b].h;
        return pa != pb ? pa > pb : all[a].size > all[b].size;
    });
    std::vector<std::vector<size_t>> groups;
    {
        std::vector<std::vector<size_t>> found;
        for (size_t i : order) {
            if (sc->stop) break;
            bool placed = false;
            for (auto& g : found)
                if (__builtin_popcountll(hashes[g[0]] ^ hashes[i]) <= 6) {
                    g.push_back(i);
                    placed = true;
                    break;
                }
            if (!placed) found.push_back({i});
        }
        for (auto& g : found)
            if (g.size() >= 2) groups.push_back(std::move(g));
    }
    // Em cada grupo, a de maior resolução primeiro (fica); empate: a maior, depois a mais antiga.
    for (auto& g : groups)
        std::sort(g.begin(), g.end(), [&](size_t a, size_t b) {
            const ULONGLONG pa = ULONGLONG(all[a].w) * all[a].h, pb = ULONGLONG(all[b].w) * all[b].h;
            if (pa != pb) return pa > pb;
            if (all[a].size != all[b].size) return all[a].size > all[b].size;
            return CompareFileTime(&all[a].modified, &all[b].modified) < 0;
        });
    auto freed = [&](const std::vector<size_t>& g) {
        ULONGLONG b = 0;
        for (size_t k = 1; k < g.size(); k++) b += all[g[k]].size;
        return b;
    };
    std::sort(groups.begin(), groups.end(), [&](auto& a, auto& b) { return freed(a) > freed(b); });
    std::vector<DupFile> files;
    std::vector<std::vector<size_t>> out;
    for (auto& g : groups) {
        out.emplace_back();
        for (size_t i : g) {
            out.back().push_back(files.size());
            files.push_back(all[i]);
        }
    }
    size_t read = 0;
    for (char c : ok) read += c != 0;
    Log(L"parecidas: %zu fotos (%zu lidas) em %.0f ms, %u linhas, %zu grupos", n, read, NowMs() - t0, threads, out.size());
    {
        std::lock_guard l(sc->m);
        sc->files = std::move(files);
        sc->groups = std::move(out);
        sc->truncated = truncated;
    }
    sc->done = true;
}

// Linhas da lista: cabeçalho de grupo (file = -1) ou arquivo.
struct DupLine {
    int group;
    int file;
    float top;  // DIPs, no conteúdo.
};

// O estado de um modo (Idênticos ou Parecidas): cada um com a sua busca e a sua lista.
struct DupView {
    std::shared_ptr<DupScan> scan = std::make_shared<DupScan>();
    bool ready = false, started = false;
    std::vector<DupFile> files;
    std::vector<std::vector<size_t>> groups;
    std::vector<char> marked;
    std::shared_ptr<ThumbBatch> thumbs;
    std::vector<ComPtr<ID2D1Bitmap1>> bitmaps;
    std::vector<char> converted;
    std::vector<DupLine> lines;
    float content = 0;
    Scroller sc;
};

struct DupesUi : ToolUi {
    // A pasta do arquivo, a partir da pasta escolhida ("Fotos\\2024"); fora dela, o caminho inteiro.
    std::vector<std::wstring> roots;  // As pastas escolhidas (lidas uma vez, em RunDupes).
    std::wstring WhereText(const std::wstring& path) const {
        const std::wstring dir = DirOf(path);
        for (const auto& root : roots) {
            if (dir.size() >= root.size() && !_wcsnicmp(dir.c_str(), root.c_str(), root.size()) &&
                (dir.size() == root.size() || dir[root.size()] == L'\\')) {
                const std::wstring rest = dir.substr(std::min(dir.size(), root.size() + 1));
                return rest.empty() ? NameOf(root) : NameOf(root) + L"\\" + rest;
            }
        }
        return dir;
    }
    std::shared_ptr<DupScan> scan = std::make_shared<DupScan>();
    std::vector<std::wstring> inputs;
    bool ready = false;
    std::vector<DupFile> files;
    std::vector<std::vector<size_t>> groups;
    std::vector<char> marked;
    std::shared_ptr<ThumbBatch> thumbs;
    std::vector<ComPtr<ID2D1Bitmap1>> bitmaps;
    std::vector<char> converted;
    using Line = DupLine;
    std::vector<Line> lines;
    bool started = false, similar = false;
    DupView other;  // O outro modo (trocado inteiro em SwapView).
    Segmented kind;
    float content = 0;
    Scroller sc;
    Button cancel, trash;
    int hotLine = -1, hotBtn = 0;
    bool hotFolder = false;
    double refuseT0 = -1e9;
    int refuseGroup = -1;
    std::shared_ptr<FileOpJob> job;
    bool islandOn = false;
    static constexpr float kTop = 94, kGroupH = 30, kFileH = 46, kMaxList = 470;

    float ListH() const {
        if (!ready) return 96;
        if (groups.empty()) return 76;
        return std::min(content, kMaxList);
    }
    float WantHeight() override { return kTop + ListH() + 8 + 72; }

    void Layout() override {
        cancel.text = L"Cancelar";
        trash.style = 2;
        kind.items = {L"Idênticos", L"Parecidas"};
        kind.Layout(0, t.card.top + 16 * t.s, 32 * t.s, t.fBodyCenter.Get());
        const float w = kind.r.right - kind.r.left;
        kind.Layout(t.card.right - 56 * t.s - w, t.card.top + 16 * t.s, 32 * t.s, t.fBodyCenter.Get());
    }

    void StartScan() {
        started = true;
        auto s = scan;
        auto list = inputs;
        if (similar) Detached([s, list] { SimilarWorker(s, list); });
        else Detached([s, list] { DupWorker(s, list); });
        // Também na ilha (Media Island), enquanto procura.
        if (!islandOn) {
            ClaimProgressSlot();
            islandOn = g_progressSlot != nullptr;
        }
    }

    void Opened() override { StartScan(); }

    // Troca de modo: a lista e a busca do outro voltam como estavam (a busca continua por trás).
    void SwapView() {
        std::swap(scan, other.scan);
        std::swap(ready, other.ready);
        std::swap(started, other.started);
        files.swap(other.files);
        groups.swap(other.groups);
        marked.swap(other.marked);
        std::swap(thumbs, other.thumbs);
        bitmaps.swap(other.bitmaps);
        converted.swap(other.converted);
        lines.swap(other.lines);
        std::swap(content, other.content);
        std::swap(sc, other.sc);
        similar = !similar;
        hotLine = refuseGroup = -1;
        if (!started) StartScan();
        Log(L"duplicados: modo %ls", similar ? L"parecidas" : L"idênticos");
    }

    void Closing() override {
        scan->stop = true;
        other.scan->stop = true;
        if (islandOn) ReleaseProgressSlot();
        islandOn = false;
    }

    void Finish() {
        {
            std::lock_guard l(scan->m);
            files = std::move(scan->files);
            groups = std::move(scan->groups);
        }
        ready = true;
        marked.assign(files.size(), 0);
        for (auto& g : groups)
            for (size_t k = 1; k < g.size(); k++) marked[g[k]] = 1;
        float y = 0;
        for (size_t gi = 0; gi < groups.size(); gi++) {
            lines.push_back({int(gi), -1, y});
            y += kGroupH;
            for (size_t f : groups[gi]) {
                lines.push_back({int(gi), int(f), y});
                y += kFileH;
            }
        }
        content = y;
        std::vector<std::wstring> paths;
        for (size_t i = 0; i < files.size() && i < 1500; i++) paths.push_back(files[i].path);
        thumbs = FetchAsync(paths, int(std::lround(32 * t.s)));
        lines.shrink_to_fit();
        bitmaps.resize(paths.size());
        converted.assign(paths.size(), 0);
        cancel.text = groups.empty() ? L"Fechar" : L"Cancelar";
        if (islandOn) ReleaseProgressSlot();
        islandOn = false;
        size_t checked = 0;
        for (char m : marked) checked += m != 0;
        Log(L"duplicados: %zu grupos, %zu cópias marcadas (%ls)", groups.size(), checked, similar ? L"parecidas" : L"idênticos");
    }

    void Island(const std::wstring& detail, double progress) {
        if (!islandOn) return;
        {
            std::lock_guard l(g.m);
            g.title = similar ? L"Procurando fotos parecidas" : L"Procurando duplicados";
            g.detail = detail;
        }
        g.progress = progress;
        PushProgress();
    }

    ULONGLONG MarkedBytes(size_t* count = nullptr) const {
        ULONGLONG b = 0;
        size_t n = 0;
        for (size_t i = 0; i < files.size(); i++)
            if (marked[i]) b += files[i].size, n++;
        if (count) *count = n;
        return b;
    }

    D2D1_RECT_F LineRect(const Line& l) const {
        const float s = t.s, top = sc.view.top + l.top * s - sc.pos;
        return {t.card.left + 8 * s, top, t.card.right - 14 * s, top + (l.file < 0 ? kGroupH : kFileH) * s};
    }
    D2D1_RECT_F FolderButton(const D2D1_RECT_F& r) const {
        const float s = t.s, cy = (r.top + r.bottom) / 2;
        return {r.right - 36 * s, cy - 14 * s, r.right - 8 * s, cy + 14 * s};
    }

    void Draw(double dt) override {
        const float s = t.s;
        auto& dc = t.dc;
        if (!ready && scan->done) Finish();
        if (job && job->done) {
            job.reset();
            ToolClose();
        }
        const D2D1_RECT_F sum{t.card.left + 20 * s, t.card.top + 64 * s, t.card.right - 20 * s, t.card.top + 86 * s};
        sc.view = {t.card.left, t.card.top + kTop * s, t.card.right - 6 * s, t.card.top + (kTop + ListH()) * s};
        if (!ready) {
            const int ph = scan->phase;
            const double k = scan->total ? std::min(1.0, double(scan->read) / double(scan->total)) : 0;
            std::wstring line = ph == 0 ? (similar ? L"Listando fotos… " : L"Listando arquivos… ") + Thousands(scan->listed)
                                : ph == 1 ? L"Comparando " + Thousands(scan->suspects) + L" suspeitos pelo começo…"
                                : ph == 2 ? L"Conferindo o conteúdo inteiro…"
                                          : L"Olhando " + Count(scan->suspects, L"foto", L"fotos") + L"… " +
                                                Thousands(scan->read) + L" de " + Thousands(scan->suspects);
            Text(L"Lendo " + Count(scan->listed, L"arquivo", L"arquivos"), t.fDetail.Get(), sum, Rgba(0xFFFFFF, 0.62f));
            const D2D1_POINT_2F c{t.card.left + 40 * s, sc.view.top + 34 * s};
            DrawSpinner(c, 12 * s);
            Text(line, t.fBody.Get(), {t.card.left + 68 * s, sc.view.top + 16 * s, t.card.right - 20 * s, sc.view.top + 52 * s},
                 Rgba(0xFFFFFF, 0.9f));
            if (ph > 0) {
                const D2D1_RECT_F bar{t.card.left + 68 * s, sc.view.top + 60 * s, t.card.right - 24 * s, sc.view.top + 64 * s};
                t.brush->SetColor(Rgba(0xFFFFFF, 0.1f));
                dc->FillRoundedRectangle({bar, 2 * s, 2 * s}, t.brush.Get());
                const float x = bar.left + float(ph == 3 ? k : ph == 1 ? k * 0.3 : 0.3 + k * 0.7) * (bar.right - bar.left);
                t.brush->SetColor(Rgba(t.accent));
                dc->FillRoundedRectangle({{bar.left, bar.top, x, bar.bottom}, 2 * s, 2 * s}, t.brush.Get());
            }
            Island(subtitle, ph == 0 ? 0.02 : ph == 3 ? k : ph == 1 ? k * 0.3 : 0.3 + k * 0.7);
        } else if (groups.empty()) {
            Text(L"Conferidos " + Count(scan->listed, L"arquivo", L"arquivos"), t.fDetail.Get(), sum, Rgba(0xFFFFFF, 0.62f));
            const D2D1_POINT_2F c{t.card.left + 42 * s, sc.view.top + 34 * s};
            t.brush->SetColor(Rgba(0x6CCB5F, 0.16f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, wchar_t(0xE73E)), t.fGlyph.Get(), {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s},
                 Rgba(0x6CCB5F));
            Text(similar ? L"Nenhuma foto parecida" : L"Nenhum arquivo repetido", t.fTitle.Get(),
                 {t.card.left + 76 * s, c.y - 20 * s, t.card.right - 20 * s, c.y}, Rgba(0xFFFFFF, 0.95f));
            Text(similar ? L"Nenhuma foto aqui se parece com outra." : L"Cada arquivo aqui é único.", t.fDetail.Get(),
                 {t.card.left + 76 * s, c.y + 2 * s, t.card.right - 20 * s, c.y + 20 * s}, Rgba(0xFFFFFF, 0.62f));
        } else {
            ULONGLONG free = 0;
            for (auto& gr : groups)
                for (size_t k = 1; k < gr.size(); k++) free += files[gr[k]].size;
            Text(Count(groups.size(), L"grupo", L"grupos") + (similar ? L" de fotos parecidas" : L" de cópias") + L" · até " +
                     SizeText(free) + L" para liberar" +
                     (scan->truncated ? L" · só os primeiros 300.000 arquivos" : L""),
                 t.fDetail.Get(), sum, Rgba(0xFFFFFF, 0.62f));
            DrawList(dt);
        }
        kind.Draw();
        // Rodapé.
        size_t count = 0;
        const ULONGLONG bytes = ready ? MarkedBytes(&count) : 0;
        trash.visible = ready && !groups.empty();
        trash.enabled = count > 0 && !job;
        trash.text = L"Mover para a Lixeira";
        cancel.enabled = !job;
        LayoutFooter({&cancel, &trash});
        DrawButton(cancel, hotBtn == 1);
        DrawButton(trash, hotBtn == 2);
        const D2D1_RECT_F foot{t.card.left + 20 * s, cancel.r.top, (trash.visible ? trash.r.left : cancel.r.left) - 8 * s,
                               cancel.r.bottom};
        if (job) {
            DrawSpinner({foot.left + 8 * s, (foot.top + foot.bottom) / 2}, 7 * s);
            Text(L"Movendo para a Lixeira…", t.fDetail.Get(), {foot.left + 22 * s, foot.top, foot.right, foot.bottom},
                 Rgba(0xFFFFFF, 0.7f));
        } else if (t.now - refuseT0 < 1600) {
            Text(L"Fica pelo menos uma cópia de cada", t.fDetail.Get(), foot, Rgba(0xFF6B5E));
        } else if (trash.visible) {
            Text(count ? Count(count, L"arquivo", L"arquivos") + L" · " + SizeText(bytes) : L"Nada marcado", t.fDetail.Get(),
                 foot, Rgba(0xFFFFFF, 0.6f));
        }
    }

    void DrawList(double dt) {
        const float s = t.s;
        auto& dc = t.dc;
        sc.SetContent(content * s);
        sc.Update(dt);
        // Miniaturas que já chegaram.
        if (thumbs) {
            std::lock_guard l(thumbs->m);
            for (size_t i = 0; i < bitmaps.size(); i++)
                if (!converted[i] && thumbs->images[i]) {
                    bitmaps[i] = ToD2D(thumbs->images[i].Get());
                    converted[i] = 1;
                }
        }
        dc->PushAxisAlignedClip(sc.view, D2D1_ANTIALIAS_MODE_ALIASED);
        for (size_t li = 0; li < lines.size(); li++) {
            const Line& l = lines[li];
            const D2D1_RECT_F r = LineRect(l);
            if (r.bottom < sc.view.top || r.top > sc.view.bottom) continue;
            const auto& gr = groups[size_t(l.group)];
            if (l.file < 0) {
                const bool flash = l.group == refuseGroup && t.now - refuseT0 < 1600;
                Text(similar ? Count(gr.size(), L"foto parecida", L"fotos parecidas") + L" · fica a maior"
                             : Count(gr.size(), L"cópia", L"cópias") + L" · " + SizeText(files[gr[0]].size) + L" cada",
                     t.fDetail.Get(),
                     {r.left + 12 * s, r.top + 8 * s, r.right, r.bottom}, flash ? Rgba(0xFF6B5E) : Rgba(0xFFFFFF, 0.5f));
                continue;
            }
            const DupFile& f = files[size_t(l.file)];
            const bool on = marked[size_t(l.file)] != 0, hot = int(li) == hotLine && !job;
            if (on) {
                t.brush->SetColor(Rgba(kDanger, 0.10f));
                dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
            }
            if (hot) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
                dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
            }
            const float cy = (r.top + r.bottom) / 2;
            DrawCheck({r.left + 12 * s, cy - 8 * s, r.left + 28 * s, cy + 8 * s}, on, hot);
            const D2D1_RECT_F th{r.left + 40 * s, cy - 16 * s, r.left + 72 * s, cy + 16 * s};
            ID2D1Bitmap1* bmp = size_t(l.file) < bitmaps.size() ? bitmaps[size_t(l.file)].Get() : nullptr;
            if (bmp) {
                const D2D1_SIZE_F z = bmp->GetSize();
                const float k = std::min((th.right - th.left) / std::max(1.0f, z.width), (th.bottom - th.top) / std::max(1.0f, z.height));
                const float w = z.width * k, h = z.height * k, x = (th.left + th.right - w) / 2, y = (th.top + th.bottom - h) / 2;
                dc->DrawBitmap(bmp, {x, y, x + w, y + h}, 1.0f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
            } else {
                Text(std::wstring(1, wchar_t(0xE7C3)), t.fGlyph.Get(), th, Rgba(0xFFFFFF, 0.45f));
            }
            const float textR = r.right - (similar ? 196 : 150) * s;
            Text(NameOf(f.path), t.fBody.Get(), {r.left + 84 * s, r.top + 5 * s, textR, cy + 2 * s},
                 Rgba(0xFFFFFF, on ? 0.7f : 0.95f));
            Text(WhereText(f.path), t.fDetail.Get(), {r.left + 84 * s, cy + 1 * s, textR, r.bottom - 5 * s}, Rgba(0xFFFFFF, 0.5f));
            const D2D1_RECT_F fb = FolderButton(r);
            const std::wstring side = on ? L"Lixeira"
                                      : similar ? std::to_wstring(f.w) + L" × " + std::to_wstring(f.h) + L" · " + SizeText(f.size)
                                                : DateText(f.modified, false);
            Text(side, t.fHint.Get(), {textR, r.top, fb.left - 8 * s, r.bottom},
                 on ? Rgba(0xFF6B5E, 0.9f) : Rgba(0xFFFFFF, 0.5f));
            if (hot) {
                if (hotFolder) {
                    t.brush->SetColor(Rgba(0xFFFFFF, 0.10f));
                    dc->FillRoundedRectangle({fb, 4 * s, 4 * s}, t.brush.Get());
                }
                Text(std::wstring(1, wchar_t(0xE838)), t.fChevron.Get(), fb, Rgba(0xFFFFFF, hotFolder ? 0.95f : 0.65f));
            }
        }
        dc->PopAxisAlignedClip();
        sc.Draw();
    }

    int LineAt(POINT p) const {
        if (!ready || !InRect(p, sc.view)) return -1;
        for (size_t i = 0; i < lines.size(); i++)
            if (lines[i].file >= 0 && InRect(p, LineRect(lines[i]))) return int(i);
        return -1;
    }

    bool Interactive(POINT p) override { return kind.HitTest(p) >= 0; }

    void Move(POINT p) override {
        hotBtn = cancel.Hit(p) ? 1 : trash.Hit(p) ? 2 : 0;
        kind.hot = kind.HitTest(p);
        sc.hot = sc.OnBar(p);
        if (sc.dragging) {
            sc.Drag(p);
            return;
        }
        hotLine = sc.hot ? -1 : LineAt(p);
        hotFolder = hotLine >= 0 && InRect(p, FolderButton(LineRect(lines[size_t(hotLine)])));
    }
    void Leave() override {
        hotLine = -1;
        hotBtn = 0;
        hotFolder = false;
        sc.hot = false;
        kind.hot = -1;
    }
    void Down(POINT p) override {
        if (const int k = kind.HitTest(p); k >= 0 && !job) {
            if (k != kind.sel) {
                kind.Select(k);
                SwapView();
            }
            return;
        }
        if (ready) sc.Down(p);
    }

    void Up(POINT p) override {
        if (sc.dragging) {
            sc.dragging = false;
            return;
        }
        if (job) return;
        if (cancel.Hit(p)) {
            ToolClose();
            return;
        }
        if (trash.Hit(p)) {
            Trash();
            return;
        }
        const int li = LineAt(p);
        if (li < 0) return;
        const Line& l = lines[size_t(li)];
        if (InRect(p, FolderButton(LineRect(l)))) {
            ShowInFolder({files[size_t(l.file)].path});
            return;
        }
        char& m = marked[size_t(l.file)];
        if (!m) {
            // A última cópia sem marca não vai.
            size_t kept = 0;
            for (size_t f : groups[size_t(l.group)]) kept += !marked[f];
            if (kept <= 1) {
                refuseT0 = t.now;
                refuseGroup = l.group;
                return;
            }
        }
        m = !m;
    }

    void Wheel(POINT p, int delta) override {
        if (ready && InRect(p, sc.view)) sc.Wheel(delta, 3 * kFileH * t.s);
    }

    void Trash() {
        std::vector<std::wstring> list;
        for (size_t i = 0; i < files.size(); i++)
            if (marked[i]) list.push_back(files[i].path);
        if (list.empty()) return;
        Log(L"duplicados: %zu para a Lixeira", list.size());
        // Para a Lixeira; se algum não couber nela, o Windows pergunta antes de apagar de vez.
        job = RunFileOp(FOF_ALLOWUNDO | FOF_WANTNUKEWARNING | FOFX_RECYCLEONDELETE, [list](IFileOperation* op) {
            for (const auto& f : list)
                if (auto item = ItemOf(f)) op->DeleteItem(item.Get(), nullptr);
            return S_OK;
        });
    }
};

int RunDupes(HINSTANCE inst, const std::vector<std::wstring>& files) {
    DupesUi ui;
    ui.inputs = files;
    for (const auto& in : files) {
        if (!PathIsDirectoryW(in.c_str())) continue;
        std::wstring root = in;
        while (root.size() > 3 && (root.back() == L'\\' || root.back() == L'/')) root.pop_back();
        ui.roots.push_back(root);
    }
    ui.title = L"Arquivos repetidos";
    ui.subtitle = files.size() == 1 ? NameOf(files[0]) + L" e subpastas" : Count(files.size(), L"item", L"itens");
    ui.width = 660;
    ui.maxHeight = DupesUi::kTop + DupesUi::kMaxList + 8 + 72;
    Log(L"duplicados: %ls", ui.subtitle.c_str());
    return RunToolWindow(inst, ui);
}
