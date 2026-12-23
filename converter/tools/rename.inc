////////////////////////////////////////////////////////////////////////////////
// "Renomear em lote…" (destino `rename`): três modos, com a lista "antes → depois" ao vivo.
//   Numerar     "Viagem 01.jpg, Viagem 02.jpg…", na ordem do nome ou da data.
//   Substituir  troca um trecho do nome (sem diferenciar maiúsculas; a extensão fica).
//   Data        "2026-12-13 14.05.32.jpg": a data da foto ou do vídeo, ou a de modificação.
//   Ajustar     letras (abc, ABC, Abc) e separador (espaço vira - ou _, ou - e _ viram espaço).
// Depois de renomear, o cartão fica com o resultado e um botão Desfazer (renomeia de volta).
// Renomeia pelo IFileOperation do Explorer: Ctrl+Z na pasta desfaz. Nomes que já existem, repetidos ou
// vazios ficam em vermelho e travam o botão. Trocas entre os próprios itens (A→B, B→A) passam por um nome
// provisório.

const PROPERTYKEY kPhotoDateTaken{{0x14B81DA1, 0x0135, 0x4D31, {0x96, 0xD9, 0x6C, 0xBF, 0xC9, 0x67, 0x1A, 0x99}}, 36867};
const PROPERTYKEY kMediaDateEncoded{{0x2E4B640D, 0x5019, 0x46D8, {0x88, 0x81, 0x55, 0x41, 0x4C, 0xC5, 0xCA, 0xA0}}, 100};

struct RenameItem {
    std::wstring path, dir, name, stem, ext;
    bool folder = false;
    FILETIME modified{};
    std::wstring newName;
    int problem = 0;  // 1 já existe, 2 repetido, 3 vazio, 4 caminho longo.
    std::wstring before;  // O nome antes do último renomear (para Desfazer).
};

// "Primeira Maiúscula": a primeira letra de cada palavra.
std::wstring CaseText(std::wstring s, int how) {
    if (how == 1) CharLowerBuffW(s.data(), DWORD(s.size()));
    else if (how == 2) CharUpperBuffW(s.data(), DWORD(s.size()));
    else if (how == 3) {
        CharLowerBuffW(s.data(), DWORD(s.size()));
        bool start = true;
        for (auto& c : s) {
            if (start && IsCharAlphaW(c)) CharUpperBuffW(&c, 1);
            start = !IsCharAlphaNumericW(c) && c != L'\'';
        }
    }
    return s;
}

// Separador: 1 e 2 trocam o espaço por - ou _; 3 troca - e _ por espaço. Separadores seguidos viram um
// só ("a - b" → "a-b").
std::wstring SeparatorText(const std::wstring& s, int how) {
    if (!how) return s;
    const wchar_t to = how == 1 ? L'-' : how == 2 ? L'_' : L' ';
    auto isSep = [&](wchar_t c) { return how == 3 ? c == L' ' : (c == L'-' || c == L'_'); };
    std::wstring out;
    for (wchar_t c : s) {
        const bool swap = how == 3 ? (c == L'-' || c == L'_') : c == L' ';
        const wchar_t w = swap ? to : c;
        if (isSep(w) && !out.empty() && isSep(out.back())) continue;
        out += w;
    }
    return out;
}

struct DateLoad {
    std::mutex m;
    std::vector<FILETIME> when;
    std::atomic<bool> done{false}, stop{false};
};

bool SameText(const std::wstring& a, const std::wstring& b) {
    return CompareStringOrdinal(a.c_str(), int(a.size()), b.c_str(), int(b.size()), TRUE) == CSTR_EQUAL;
}

std::wstring ReplaceNoCase(const std::wstring& s, const std::wstring& find, const std::wstring& repl) {
    if (find.empty()) return s;
    std::wstring lower = s, f = find, out;
    for (auto& c : lower) c = wchar_t(towlower(c));
    for (auto& c : f) c = wchar_t(towlower(c));
    size_t at = 0;
    for (;;) {
        const size_t hit = lower.find(f, at);
        if (hit == std::wstring::npos) break;
        out += s.substr(at, hit - at) + repl;
        at = hit + f.size();
    }
    return out + s.substr(at);
}

std::wstring TrimName(std::wstring s) {
    while (!s.empty() && (s.back() == L' ' || s.back() == L'.')) s.pop_back();
    while (!s.empty() && s.front() == L' ') s.erase(s.begin());
    return s;
}

std::wstring StampText(const FILETIME& utc) {
    SYSTEMTIME u{}, l{};
    if (!FileTimeToSystemTime(&utc, &u) || !SystemTimeToTzSpecificLocalTime(nullptr, &u, &l)) return L"";
    wchar_t b[64];
    swprintf_s(b, L"%04u-%02u-%02u %02u.%02u.%02u", l.wYear, l.wMonth, l.wDay, l.wHour, l.wMinute, l.wSecond);
    return b;
}

// Nomes numa pasta, comparados como o Windows compara (sem diferença de maiúscula). Com milhares de arquivos, procurar
// cada um na lista inteira a cada tecla levava segundos.
struct NameLess {
    bool operator()(const std::wstring& a, const std::wstring& b) const {
        return CompareStringOrdinal(a.c_str(), int(a.size()), b.c_str(), int(b.size()), TRUE) == CSTR_LESS_THAN;
    }
};
using NameCount = std::map<std::wstring, int, NameLess>;

struct RenameStep {
    std::wstring from, to;
};

struct RenameUi : ToolUi {
    std::vector<RenameItem> items;  // Na ordem natural dos nomes.
    std::vector<size_t> order;      // Ordem de numeração.
    std::shared_ptr<DateLoad> dates = std::make_shared<DateLoad>();
    Segmented mode, sortBy, letters, separator;
    TextBox name, start, find, repl, suffix;
    Scroller sc;
    Button cancel, apply;
    int hotBtn = 0, hotTab = -1, hotSort = -1, hotLetters = -1, hotSep = -1;
    bool renamed = false, undoing = false;  // Renomeado: o cartão mostra o resultado e Desfazer.
    double noticeT0 = -1e9;
    std::wstring notice;
    TextBox* hotBox = nullptr;
    size_t changed = 0, problems = 0;
    bool datesSeen = false;
    std::shared_ptr<FileOpJob> job;
    static constexpr float kRowH = 26, kListTop = 182, kMaxRows = 12;

    std::vector<TextBox*> Boxes() {
        if (mode.sel == 0) return {&name, &start};
        if (mode.sel == 1) return {&find, &repl};
        if (mode.sel == 2) return {&suffix};
        return {};
    }

    float ListH() const { return std::min<float>(float(items.size()), kMaxRows) * kRowH; }
    float WantHeight() override { return kListTop + ListH() + 12 + 72; }

    void Layout() override {
        const float s = t.s, top = t.card.top + 66 * s;
        mode.items = {L"Numerar", L"Substituir", L"Data", L"Ajustar"};
        mode.Layout(t.card.left + 20 * s, top, 32 * s, t.fBodyCenter.Get());
        const float boxTop = t.card.top + 128 * s, boxBottom = boxTop + 32 * s;
        const float L = t.card.left + 20 * s, R = t.card.right - 20 * s;
        name.r = {L, boxTop, L + 330 * s, boxBottom};
        start.r = {L + 342 * s, boxTop, L + 422 * s, boxBottom};
        sortBy.items = {L"Nome", L"Data"};
        sortBy.Layout(L + 434 * s, boxTop, 32 * s, t.fBodyCenter.Get());
        const float mid = (L + R) / 2;
        find.r = {L, boxTop, mid - 6 * s, boxBottom};
        repl.r = {mid + 6 * s, boxTop, R, boxBottom};
        suffix.r = {L, boxTop, L + 330 * s, boxBottom};
        letters.items = {L"Manter", L"abc", L"ABC", L"Abc"};
        letters.Layout(L, boxTop, 32 * s, t.fBodyCenter.Get());
        separator.items = {L"Manter", L"a-b", L"a_b", L"a b"};
        separator.Layout(letters.r.right + 24 * s, boxTop, 32 * s, t.fBodyCenter.Get());
        cancel.text = L"Cancelar";
        apply.text = L"Renomear";
        apply.style = 1;
    }

    void Opened() override {
        auto d = dates;
        std::vector<std::wstring> paths;
        for (auto& it : items) paths.push_back(it.path);
        Detached([d, paths] {
            CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            std::vector<FILETIME> out(paths.size());
            for (size_t i = 0; i < paths.size() && !d->stop; i++) {
                ComPtr<IShellItem2> item;
                if (SUCCEEDED(SHCreateItemFromParsingName(paths[i].c_str(), nullptr, IID_PPV_ARGS(&item))) &&
                    (SUCCEEDED(item->GetFileTime(kPhotoDateTaken, &out[i])) ||
                     SUCCEEDED(item->GetFileTime(kMediaDateEncoded, &out[i]))))
                    continue;
                WIN32_FILE_ATTRIBUTE_DATA fa{};
                if (GetFileAttributesExW(paths[i].c_str(), GetFileExInfoStandard, &fa)) out[i] = fa.ftLastWriteTime;
            }
            {
                std::lock_guard l(d->m);
                d->when = std::move(out);
            }
            d->done = true;
            CoUninitialize();
        });
        g_focus = &name;
        name.SelectAll();
        Recompute();
    }

    void Closing() override { dates->stop = true; }

    std::vector<FILETIME> When() {
        std::lock_guard l(dates->m);
        return dates->when;
    }

    void Recompute() {
        const size_t n = items.size();
        std::vector<FILETIME> when = dates->done ? When() : std::vector<FILETIME>{};
        auto byDate = [&](size_t a, size_t b) {
            const LONG c = CompareFileTime(&when[a], &when[b]);
            return c != 0 ? c < 0 : a < b;
        };
        order.resize(n);
        for (size_t i = 0; i < n; i++) order[i] = i;
        if (((mode.sel == 0 && sortBy.sel == 1) || mode.sel == 2) && when.size() == n)
            std::stable_sort(order.begin(), order.end(), byDate);
        if (mode.sel == 0) {
            const std::wstring base = TrimName(name.text);
            const long first = start.text.empty() ? 1 : std::wcstol(start.text.c_str(), nullptr, 10);
            const size_t digits = std::max<size_t>(2, std::to_wstring(first + long(n) - 1).size());
            for (size_t k = 0; k < n; k++) {
                RenameItem& it = items[order[k]];
                std::wstring num = std::to_wstring(first + long(k));
                if (num.size() < digits) num.insert(0, digits - num.size(), L'0');
                it.newName = (base.empty() ? num : base + L" " + num) + it.ext;
            }
        } else if (mode.sel == 1) {
            for (auto& it : items) it.newName = TrimName(ReplaceNoCase(it.stem, find.text, repl.text)) + it.ext;
        } else if (mode.sel == 3) {
            for (auto& it : items)
                it.newName = TrimName(CaseText(SeparatorText(it.stem, separator.sel), letters.sel)) +
                             (letters.sel == 1 ? CaseText(it.ext, 1) : it.ext);  // "abc": a extensão também.
        } else {
            const std::wstring tail = TrimName(suffix.text);
            NameCount used;
            for (size_t k = 0; k < n; k++) {
                RenameItem& it = items[order[k]];
                if (when.size() != n) {
                    it.newName = it.name;
                    continue;
                }
                std::wstring stem = StampText(when[order[k]]);
                if (!tail.empty()) stem += L" " + tail;
                // Duas no mesmo segundo: "(2)", "(3)".
                if (const int same = ++used[it.dir + L"\\" + stem + it.ext]; same > 1) stem += L" (" + std::to_wstring(same) + L")";
                it.newName = stem + it.ext;
            }
        }
        // Problemas.
        changed = problems = 0;
        NameCount now, next;
        for (const auto& it : items) {
            now[it.dir + L"\\" + it.name]++;
            next[it.dir + L"\\" + it.newName]++;
        }
        for (size_t i = 0; i < n; i++) {
            RenameItem& it = items[i];
            it.problem = 0;
            if (it.newName == it.name) continue;
            changed++;
            const std::wstring stem = it.folder ? it.newName : it.newName.substr(0, it.newName.size() - it.ext.size());
            if (TrimName(stem).empty()) it.problem = 3;
            else if (it.dir.size() + 1 + it.newName.size() >= MAX_PATH) it.problem = 4;
            else {
                const std::wstring target = it.dir + L"\\" + it.newName;
                if (next[target] > 1) it.problem = 2;
                else if (!SameText(it.newName, it.name) && !now.count(target) &&
                         GetFileAttributesW(target.c_str()) != INVALID_FILE_ATTRIBUTES)
                    it.problem = 1;
            }
            problems += it.problem != 0;
        }
    }

    void Draw(double dt) override {
        const float s = t.s;
        auto& dc = t.dc;
        if (dates->done && !datesSeen) {
            datesSeen = true;
            Recompute();
        }
        bool any = false;
        for (TextBox* b : {&name, &start, &find, &repl, &suffix})
            if (b->changed) {
                b->changed = false;
                any = true;
            }
        if (any) Recompute();
        if (job && job->done) {
            const bool ok = job->ok;
            job.reset();
            if (!ok) {
                ToolClose();
            } else if (!undoing) {
                // Fica aberto com o resultado e Desfazer.
                for (auto& it : items) {
                    if (it.newName == it.name) {
                        it.before.clear();
                        continue;
                    }
                    it.before = it.name;
                    it.name = it.newName;
                    it.path = it.dir + L"\\" + it.name;
                    it.ext = it.folder ? L"" : PathFindExtensionW(it.name.c_str());
                    it.stem = it.name.substr(0, it.name.size() - it.ext.size());
                }
                renamed = true;
            } else {
                for (auto& it : items) {
                    if (it.before.empty()) continue;
                    it.name = it.before;
                    it.path = it.dir + L"\\" + it.name;
                    it.ext = it.folder ? L"" : PathFindExtensionW(it.name.c_str());
                    it.stem = it.name.substr(0, it.name.size() - it.ext.size());
                    it.before.clear();
                }
                renamed = undoing = false;
                notice = L"Nomes de volta";
                noticeT0 = t.now;
                Recompute();
            }
        }
        mode.hot = hotTab;
        mode.Draw();
        const float labelTop = t.card.top + 108 * s, labelBottom = labelTop + 18 * s;
        auto label = [&](const wchar_t* text, const D2D1_RECT_F& under) {
            Text(text, t.fDetail.Get(), {under.left, labelTop, under.right + 200 * s, labelBottom}, Rgba(0xFFFFFF, 0.62f));
        };
        if (mode.sel == 0) {
            label(L"Nome", name.r);
            label(L"Começar em", start.r);
            label(L"Ordem", sortBy.r);
            DrawTextBox(name, hotBox == &name);
            DrawTextBox(start, hotBox == &start);
            sortBy.hot = hotSort;
            sortBy.Draw();
        } else if (mode.sel == 1) {
            label(L"Procurar", find.r);
            label(L"Trocar por", repl.r);
            DrawTextBox(find, hotBox == &find);
            DrawTextBox(repl, hotBox == &repl);
        } else if (mode.sel == 3) {
            label(L"Letras", letters.r);
            Text(L"Separador entre palavras", t.fDetail.Get(), {separator.r.left, labelTop, separator.r.right + 200 * s, labelBottom},
                 Rgba(0xFFFFFF, 0.62f));
            letters.hot = hotLetters;
            separator.hot = hotSep;
            letters.Draw();
            separator.Draw();
        } else {
            label(L"Texto depois da data (opcional)", suffix.r);
            DrawTextBox(suffix, hotBox == &suffix);
            const D2D1_RECT_F info{suffix.r.right + 14 * s, suffix.r.top - 6 * s, t.card.right - 20 * s, suffix.r.bottom + 6 * s};
            if (!dates->done) {
                DrawSpinner({info.left + 8 * s, (info.top + info.bottom) / 2}, 6 * s);
                Text(L"Lendo as datas…", t.fDetail.Get(), {info.left + 22 * s, info.top, info.right, info.bottom},
                     Rgba(0xFFFFFF, 0.7f));
            } else {
                Text(L"Da foto ou do vídeo; sem ela, a de modificação", t.fDetail.Get(), info, Rgba(0xFFFFFF, 0.5f));
            }
        }
        // Linha divisória e a lista.
        const float lineY = t.card.top + 172 * s;
        t.brush->SetColor(Rgba(0xFFFFFF, 0.07f));
        dc->FillRectangle({t.card.left + 20 * s, lineY, t.card.right - 20 * s, lineY + 1}, t.brush.Get());
        sc.view = {t.card.left, t.card.top + kListTop * s, t.card.right - 6 * s, t.card.top + (kListTop + ListH()) * s};
        sc.SetContent(items.size() * kRowH * s);
        sc.Update(dt);
        dc->PushAxisAlignedClip(sc.view, D2D1_ANTIALIAS_MODE_ALIASED);
        const float L = t.card.left + 20 * s, R = t.card.right - 24 * s, mid = (L + R) / 2;
        const std::vector<size_t>& rowsOrder = order;
        for (size_t k = 0; k < rowsOrder.size(); k++) {
            const RenameItem& it = items[rowsOrder[k]];
            const float top = sc.view.top + k * kRowH * s - sc.pos, bottom = top + kRowH * s;
            if (bottom < sc.view.top || top > sc.view.bottom) continue;
            if (renamed) {
                // O que foi feito: antes → agora.
                const bool same = it.before.empty();
                Text(same ? it.name : it.before, t.fDetail.Get(), {L, top, mid - 14 * s, bottom}, Rgba(0xFFFFFF, same ? 0.45f : 0.6f));
                Text(std::wstring(1, wchar_t(0xE72A)), t.fChevron.Get(), {mid - 12 * s, top, mid + 12 * s, bottom},
                     Rgba(0xFFFFFF, same ? 0.25f : 0.55f));
                Text(it.name, t.fDetail.Get(), {mid + 14 * s, top, R, bottom}, Rgba(0xFFFFFF, same ? 0.45f : 0.95f));
                continue;
            }
            const bool same = it.newName == it.name;
            Text(it.name, t.fDetail.Get(), {L, top, mid - 14 * s, bottom}, Rgba(0xFFFFFF, same ? 0.45f : 0.6f));
            Text(std::wstring(1, wchar_t(0xE72A)), t.fChevron.Get(), {mid - 12 * s, top, mid + 12 * s, bottom},
                 Rgba(0xFFFFFF, same ? 0.25f : 0.55f));
            std::wstring shown = it.newName;
            if (it.problem == 1) shown += L"  · já existe";
            if (it.problem == 2) shown += L"  · repetido";
            if (it.problem == 3) shown = L"(nome vazio)";
            if (it.problem == 4) shown += L"  · caminho longo demais";
            Text(shown, t.fDetail.Get(), {mid + 14 * s, top, R, bottom},
                 it.problem ? Rgba(0xFF6B5E) : Rgba(0xFFFFFF, same ? 0.45f : 0.95f));
        }
        dc->PopAxisAlignedClip();
        sc.Draw();
        // Rodapé.
        cancel.text = renamed ? L"Desfazer" : L"Cancelar";
        apply.text = renamed ? L"Fechar" : L"Renomear";
        LayoutFooter({&cancel, &apply});
        apply.enabled = renamed ? !job : changed > 0 && problems == 0 && (mode.sel != 2 || dates->done) && !job;
        cancel.enabled = !job;
        DrawButton(cancel, hotBtn == 1);
        DrawButton(apply, hotBtn == 2);
        std::wstring summary;
        UINT32 color = 0xFFFFFF;
        float alpha = 0.6f;
        if (job) {
            DrawSpinner({t.card.left + 28 * s, (apply.r.top + apply.r.bottom) / 2}, 7 * s);
            summary = undoing ? L"      Voltando os nomes…" : L"      Renomeando…";
        } else if (renamed) {
            size_t n = 0;
            for (auto& it : items) n += !it.before.empty();
            summary = Count(n, L"renomeado", L"renomeados") + L" · Desfazer volta os nomes";
        } else if (t.now - noticeT0 < 2600) {
            summary = notice;
        } else if (problems) {
            summary = Count(problems, L"nome com problema", L"nomes com problema");
            color = 0xFF6B5E;
            alpha = 1;
        } else if (changed) {
            summary = Thousands(changed) + L" de " + Thousands(items.size()) + L" mudam · Ctrl+Z na pasta desfaz";
        } else {
            summary = L"Nada muda ainda";
        }
        Text(summary, t.fDetail.Get(), {t.card.left + 20 * s, apply.r.top, cancel.r.left - 8 * s, apply.r.bottom},
             Rgba(color, alpha));
    }

    TextBox* BoxAt(POINT p) {
        for (TextBox* b : Boxes())
            if (InRect(p, b->r)) return b;
        return nullptr;
    }

    void Move(POINT p) override {
        hotBtn = 0;
        hotTab = mode.HitTest(p);
        hotSort = mode.sel == 0 ? sortBy.HitTest(p) : -1;
        hotLetters = mode.sel == 3 ? letters.HitTest(p) : -1;
        hotSep = mode.sel == 3 ? separator.HitTest(p) : -1;
        hotBox = BoxAt(p);
        sc.hot = sc.OnBar(p);
        if (sc.dragging) sc.Drag(p);
        if (g_focus && g_focus->selecting) BoxDrag(*g_focus, p);
        if (cancel.Hit(p)) hotBtn = 1;
        if (apply.Hit(p)) hotBtn = 2;
    }
    void Leave() override {
        hotBtn = 0;
        hotTab = hotSort = hotLetters = hotSep = -1;
        hotBox = nullptr;
        sc.hot = false;
    }

    void SetMode(int m) {
        if (m == mode.sel) return;
        mode.Select(m);
        auto boxes = Boxes();
        g_focus = boxes.empty() ? nullptr : boxes[0];
        if (g_focus) g_focus->SelectAll();
        Recompute();
    }

    void Down(POINT p) override {
        if (job || renamed) return;
        if (sc.Down(p)) return;
        if (int m = mode.HitTest(p); m >= 0) {
            SetMode(m);
            return;
        }
        if (mode.sel == 0) {
            if (int o = sortBy.HitTest(p); o >= 0) {
                sortBy.Select(o);
                Recompute();
                return;
            }
        }
        if (mode.sel == 3) {
            if (int o = letters.HitTest(p); o >= 0) {
                letters.Select(o);
                Recompute();
                return;
            }
            if (int o = separator.HitTest(p); o >= 0) {
                separator.Select(o);
                Recompute();
                return;
            }
        }
        if (TextBox* b = BoxAt(p)) BoxDown(*b, p);
    }

    void Up(POINT p) override {
        if (g_focus) g_focus->selecting = false;
        if (sc.dragging) {
            sc.dragging = false;
            return;
        }
        if (renamed) {
            if (cancel.Hit(p)) Undo();
            else if (apply.Hit(p)) ToolClose();
            return;
        }
        if (cancel.Hit(p)) ToolClose();
        else if (apply.Hit(p)) Apply();
    }

    void Wheel(POINT p, int delta) override {
        if (InRect(p, sc.view)) sc.Wheel(delta, 3 * kRowH * t.s);
    }

    bool Key(WPARAM vk) override {
        if (job) return vk == VK_ESCAPE;
        if (renamed) {
            if (vk == VK_RETURN) ToolClose();
            return vk == VK_RETURN;
        }
        const bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
        if (vk == VK_TAB && ctrl) {
            SetMode((mode.sel + (shift ? 3 : 1)) % 4);
            return true;
        }
        if (vk == VK_TAB && !Boxes().empty()) {
            auto boxes = Boxes();
            auto it = std::find(boxes.begin(), boxes.end(), g_focus);
            size_t i = it == boxes.end() ? 0 : size_t(it - boxes.begin());
            i = (i + (shift ? boxes.size() - 1 : 1)) % boxes.size();
            g_focus = boxes[i];
            g_focus->SelectAll();
            g_focus->blinkT0 = t.now;
            return true;
        }
        if (vk == VK_RETURN) {
            if (apply.enabled) Apply();
            return true;
        }
        if (g_focus && BoxKey(*g_focus, vk)) return true;
        return false;
    }

    void Char(wchar_t c) override {
        if (!job && !renamed && g_focus && c >= 32) BoxInsert(*g_focus, std::wstring(1, c));
    }

    HCURSOR Cursor(POINT p) override {
        return BoxAt(p) ? LoadCursorW(nullptr, IDC_IBEAM) : nullptr;
    }
    bool Interactive(POINT p) override { return mode.HitTest(p) >= 0; }

    void Apply() {
        if (!apply.enabled || job) return;
        Recompute();
        if (problems || !changed) return;
        std::vector<RenameStep> steps;
        bool twoPhase = false;
        NameCount leaving;  // Nomes que outro item ainda usa e vai largar.
        for (auto& it : items)
            if (it.newName != it.name) leaving[it.dir + L"\\" + it.name]++;
        for (auto& it : items) {
            if (it.newName == it.name) continue;
            steps.push_back({it.path, it.newName});
            twoPhase |= !SameText(it.newName, it.name) && leaving.count(it.dir + L"\\" + it.newName);
        }
        std::vector<std::wstring> results;
        for (auto& it : items) results.push_back(it.dir + L"\\" + it.newName);
        Log(L"renomear: %zu itens, duas fases %d", steps.size(), twoPhase);
        RunSteps(steps, twoPhase, results);
    }

    // Desfazer: cada um volta ao nome de antes (provisório no meio se um nome de antes é o de outro agora).
    void Undo() {
        if (job || !renamed) return;
        std::vector<RenameStep> steps;
        bool twoPhase = false;
        std::vector<std::wstring> results;
        NameCount leaving;
        for (auto& it : items)
            if (!it.before.empty()) leaving[it.dir + L"\\" + it.name]++;
        for (auto& it : items) {
            results.push_back(it.dir + L"\\" + (it.before.empty() ? it.name : it.before));
            if (it.before.empty()) continue;
            steps.push_back({it.path, it.before});
            twoPhase |= !SameText(it.before, it.name) && leaving.count(it.dir + L"\\" + it.before);
        }
        Log(L"renomear: desfazendo %zu itens, duas fases %d", steps.size(), twoPhase);
        undoing = true;
        RunSteps(steps, twoPhase, results);
    }

    void RunSteps(const std::vector<RenameStep>& steps, bool twoPhase, const std::vector<std::wstring>& results) {
        using Step = RenameStep;
        job = std::make_shared<FileOpJob>();
        auto j = job;
        const HWND owner = t.hwnd;
        Detached([j, steps, twoPhase, results, owner] {
            CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            bool ok = true;
            auto run = [&](const std::vector<Step>& list) {
                ComPtr<IFileOperation> op;
                if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op)))) return false;
                op->SetOperationFlags(FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR);
                op->SetOwnerWindow(owner);
                for (const auto& st : list)
                    if (auto item = ItemOf(st.from)) op->RenameItem(item.Get(), st.to.c_str(), nullptr);
                BOOL aborted = FALSE;
                const HRESULT hr = op->PerformOperations();
                op->GetAnyOperationsAborted(&aborted);
                if (FAILED(hr)) Log(L"renomear: %ls", HrText(hr).c_str());
                return SUCCEEDED(hr) && !aborted;
            };
            if (twoPhase) {
                // Primeiro tudo para um nome provisório, depois para o final.
                std::vector<Step> first, second;
                const std::wstring stamp = std::to_wstring(GetTickCount64());
                for (size_t i = 0; i < steps.size(); i++) {
                    const std::wstring temp = L"~lv-" + stamp + L"-" + std::to_wstring(i);
                    first.push_back({steps[i].from, temp});
                    second.push_back({DirOf(steps[i].from) + L"\\" + temp, steps[i].to});
                }
                ok = run(first) && run(second);
                // Um arquivo em uso ou um Cancelar no meio: ninguém fica com o nome provisório.
                size_t back = 0;
                for (size_t i = 0; !ok && i < steps.size(); i++) {
                    const std::wstring& temp = second[i].from;
                    if (GetFileAttributesW(temp.c_str()) == INVALID_FILE_ATTRIBUTES) continue;
                    back += MoveFileW(temp.c_str(), steps[i].from.c_str()) ||
                            MoveFileW(temp.c_str(), (DirOf(steps[i].from) + L"\\" + steps[i].to).c_str());
                }
                if (!ok) Log(L"renomear: não terminou; %zu voltaram do nome provisório", back);
            } else {
                ok = run(steps);
            }
            if (ok) SelectInOpenWindows(results);
            j->ok = ok;
            CoUninitialize();
            j->done = true;
        });
    }
};

int RunRename(HINSTANCE inst, const std::vector<std::wstring>& files) {
    RenameUi ui;
    for (const auto& f : files) {
        RenameItem it;
        it.path = f;
        while (it.path.size() > 3 && (it.path.back() == L'\\' || it.path.back() == L'/')) it.path.pop_back();
        it.dir = DirOf(it.path);
        it.name = NameOf(it.path);
        const DWORD a = GetFileAttributesW(it.path.c_str());
        if (a == INVALID_FILE_ATTRIBUTES || it.name.empty()) continue;
        it.folder = (a & FILE_ATTRIBUTE_DIRECTORY) != 0;
        it.ext = it.folder ? L"" : PathFindExtensionW(it.name.c_str());
        it.stem = it.name.substr(0, it.name.size() - it.ext.size());
        it.newName = it.name;
        ui.items.push_back(std::move(it));
    }
    if (ui.items.empty()) return 2;
    std::stable_sort(ui.items.begin(), ui.items.end(),
                     [](const RenameItem& a, const RenameItem& b) { return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0; });
    // Nome sugerido: o do primeiro item sem o número do fim ("IMG_2034" → "IMG"), ou o da pasta.
    std::wstring base = ui.items[0].stem;
    while (!base.empty() && (iswdigit(base.back()) || wcschr(L" _-()[].", base.back()))) base.pop_back();
    if (base.empty()) base = NameOf(ui.items[0].dir);
    ui.name.fileName = ui.find.fileName = ui.repl.fileName = ui.suffix.fileName = true;
    ui.name.SetText(base);
    ui.start.numeric = true;
    ui.start.maxLen = 6;
    ui.start.SetText(L"1");
    ui.find.placeholder = L"Trecho do nome";
    ui.repl.placeholder = L"Nada (apaga o trecho)";
    ui.suffix.placeholder = L"Ex.: Viagem";
    ui.title = L"Renomear " + Count(ui.items.size(), L"item", L"itens");
    ui.subtitle = NameOf(ui.items[0].dir);
    ui.width = 600;
    ui.maxHeight = RenameUi::kListTop + RenameUi::kMaxRows * RenameUi::kRowH + 12 + 72;
    Log(L"renomear: %zu itens em %ls", ui.items.size(), ui.items[0].dir.c_str());
    return RunToolWindow(inst, ui);
}
