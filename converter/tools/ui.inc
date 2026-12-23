////////////////////////////////////////////////////////////////////////////////
// Ferramentas do menu: a base comum. Incluído pelo lv-convert.cpp antes do Main.
//
// Cada ferramenta é um cartão de vidro no meio da tela, o mesmo do "Mais opções…", desenhado pela GPU a
// cada batida do compositor (180 Hz) numa linha de execução dentro do Explorer (lv-stage.dll). Botões,
// campos de texto, caixas de marcar e listas com rolagem ficam aqui; cada ferramenta só desenha o seu
// conteúdo e responde ao mouse e ao teclado. Hover instantâneo; movimentos devagar-rápido-devagar.

constexpr wchar_t kToolClass[] = L"LvConvertTool";  // Começa com "LvConvert": o Translucent Windows não mexe.
constexpr double kRowFadeMs = 120;
constexpr UINT32 kDanger = 0xC42B1C;

float TextWidth(const std::wstring& s, IDWriteTextFormat* f) {
    ComPtr<IDWriteTextLayout> l;
    if (s.empty() || !f || FAILED(t.dw->CreateTextLayout(s.c_str(), UINT32(s.size()), f, 10000, 100, &l))) return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

// 1.234 (separador de milhar do português).
std::wstring Thousands(size_t n) {
    std::wstring s = std::to_wstring(n);
    for (int i = int(s.size()) - 3; i > 0; i -= 3) s.insert(size_t(i), L".");
    return s;
}

std::wstring Count(size_t n, const wchar_t* one, const wchar_t* many) {
    return Thousands(n) + L" " + (n == 1 ? one : many);
}

std::wstring DateText(const FILETIME& utc, bool withTime = true) {
    SYSTEMTIME u{}, l{};
    if (!FileTimeToSystemTime(&utc, &u) || !SystemTimeToTzSpecificLocalTime(nullptr, &u, &l)) return L"";
    wchar_t b[64];
    if (withTime) swprintf_s(b, L"%02u/%02u/%04u %02u:%02u", l.wDay, l.wMonth, l.wYear, l.wHour, l.wMinute);
    else swprintf_s(b, L"%02u/%02u/%04u", l.wDay, l.wMonth, l.wYear);
    return b;
}

// Outro programa pode estar com ela por um instante (quem guarda o histórico lê a cada cópia).
bool ClipboardOpen(HWND owner) {
    for (int i = 0; i < 30; i++) {
        if (OpenClipboard(owner)) return true;
        Sleep(10);
    }
    return false;
}

std::wstring ClipboardText(HWND owner) {
    std::wstring out;
    if (!ClipboardOpen(owner)) return out;
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
        if (auto* p = static_cast<const wchar_t*>(GlobalLock(h))) {
            out.assign(p, wcsnlen(p, GlobalSize(h) / sizeof(wchar_t)));
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    return out;
}

void SetClipboard(HWND owner, const std::wstring& text) {
    if (!ClipboardOpen(owner)) return;
    EmptyClipboard();
    if (HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t))) {
        memcpy(GlobalLock(h), text.c_str(), (text.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(h);
        if (!SetClipboardData(CF_UNICODETEXT, h)) GlobalFree(h);
    }
    CloseClipboard();
}

// Mostra itens numa pasta (abre a pasta se preciso) e os seleciona.
void ShowInFolder(const std::vector<std::wstring>& items) {
    if (items.empty()) return;
    PIDLIST_ABSOLUTE folder = ILCreateFromPathW(DirOf(items[0]).c_str());
    std::vector<PIDLIST_ABSOLUTE> full;
    std::vector<PCUITEMID_CHILD> children;
    for (const auto& i : items)
        if (PIDLIST_ABSOLUTE p = ILCreateFromPathW(i.c_str())) {
            full.push_back(p);
            children.push_back(ILFindLastID(p));
        }
    if (folder) SHOpenFolderAndSelectItems(folder, UINT(children.size()), children.data(), 0);
    for (auto p : full) ILFree(p);
    if (folder) ILFree(folder);
}

////////////////////////////////////////////////////////////////////////////////
// Botões, caixas de marcar, giro de espera.

struct Button {
    D2D1_RECT_F r{};
    std::wstring text;
    int style = 0;  // 0 comum, 1 principal (cor de destaque), 2 perigo (vermelho).
    bool enabled = true, visible = true;
    bool Hit(POINT p) const { return visible && enabled && InRect(p, r); }
};

void DrawButton(const Button& b, bool hot) {
    if (!b.visible) return;
    const float r4 = 4 * t.s;
    auto& dc = t.dc;
    if (b.style) {
        t.brush->SetColor(Rgba(b.style == 1 ? t.accent : kDanger, b.enabled ? 1.0f : 0.35f));
        dc->FillRoundedRectangle({b.r, r4, r4}, t.brush.Get());
        if (hot && b.enabled) {
            t.brush->SetColor(Rgba(0xFFFFFF, 0.10f));
            dc->FillRoundedRectangle({b.r, r4, r4}, t.brush.Get());
        }
        Text(b.text, t.fBold.Get(), b.r, Rgba(0xFFFFFF, b.enabled ? 1.0f : 0.55f));
    } else {
        t.brush->SetColor(Rgba(0xFFFFFF, !b.enabled ? 0.04f : hot ? 0.12f : 0.07f));
        dc->FillRoundedRectangle({b.r, r4, r4}, t.brush.Get());
        Text(b.text, t.fBodyCenter.Get(), b.r, Rgba(0xFFFFFF, b.enabled ? 0.92f : 0.4f));
    }
}

// Botões no rodapé, da direita para a esquerda (o último da lista fica mais à direita).
void LayoutFooter(std::initializer_list<Button*> buttons) {
    const float s = t.s, bottom = t.card.bottom - 20 * s, top = bottom - 32 * s;
    float right = t.card.right - 20 * s;
    std::vector<Button*> list(buttons);
    for (auto it = list.rbegin(); it != list.rend(); ++it) {
        Button* b = *it;
        if (!b->visible) continue;
        const float w = std::max(100 * s, std::ceil(TextWidth(b->text, t.fBold.Get())) + 32 * s);
        b->r = {right - w, top, right, bottom};
        right -= w + 8 * s;
    }
}

void DrawCheck(D2D1_RECT_F box, bool on, bool hot, float alpha = 1) {
    const float r = 3 * t.s;
    if (on) {
        t.brush->SetColor(Rgba(t.accent, alpha));
        t.dc->FillRoundedRectangle({box, r, r}, t.brush.Get());
        if (hot) {
            t.brush->SetColor(Rgba(0xFFFFFF, 0.12f * alpha));
            t.dc->FillRoundedRectangle({box, r, r}, t.brush.Get());
        }
        Text(std::wstring(1, wchar_t(0xE73E)), t.fChevron.Get(), box, Rgba(0xFFFFFF, alpha));
    } else {
        t.brush->SetColor(Rgba(0xFFFFFF, (hot ? 0.08f : 0.03f) * alpha));
        t.dc->FillRoundedRectangle({box, r, r}, t.brush.Get());
        t.brush->SetColor(Rgba(0xFFFFFF, (hot ? 0.75f : 0.5f) * alpha));
        t.dc->DrawRoundedRectangle({{box.left + 0.5f, box.top + 0.5f, box.right - 0.5f, box.bottom - 0.5f}, r, r},
                                   t.brush.Get(), 1.0f);
    }
}

void DrawSpinner(D2D1_POINT_2F c, float r, float alpha = 1) {
    const float turn = float(std::fmod(t.now / 1100.0, 1.0)) * 360;
    DrawRing(c, r, 2.5f * t.s, turn, 100, Rgba(t.accent), alpha);
}

// Um controle de abas (segmentado), como o do Windows 11.
struct Segmented {
    std::vector<std::wstring> items;
    std::vector<D2D1_RECT_F> rects;
    D2D1_RECT_F r{};
    int sel = 0, hot = -1;
    double moveT0 = -1e9;
    float fromX = 0, fromW = 0;
    void Layout(float left, float top, float height, IDWriteTextFormat* f) {
        const float s = t.s;
        rects.clear();
        float x = left + 3 * s;
        for (const auto& it : items) {
            const float w = std::ceil(TextWidth(it, f)) + 28 * s;
            rects.push_back({x, top + 3 * s, x + w, top + height - 3 * s});
            x += w;
        }
        r = {left, top, x + 3 * s, top + height};
    }
    int HitTest(POINT p) const {
        for (size_t i = 0; i < rects.size(); i++)
            if (InRect(p, rects[i])) return int(i);
        return -1;
    }
    void Select(int i) {
        if (i == sel || i < 0) return;
        fromX = CurrentX();
        fromW = CurrentW();
        sel = i;
        moveT0 = t.now;
    }
    float K() const { return float(EaseInOut((t.now - moveT0) / 50.0)); }  // Escolher é do mouse: na hora (regra do dono).
    float CurrentX() const {
        const float k = K();
        return k >= 1 ? rects[sel].left : fromX + (rects[sel].left - fromX) * k;
    }
    float CurrentW() const {
        const float k = K(), w = rects[sel].right - rects[sel].left;
        return k >= 1 ? w : fromW + (w - fromW) * k;
    }
    void Draw() {
        const float s = t.s, r4 = 4 * s;
        t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
        t.dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
        const float x = CurrentX(), w = CurrentW();
        const D2D1_RECT_F pill{x, rects[sel].top, x + w, rects[sel].bottom};
        t.brush->SetColor(Rgba(0xFFFFFF, 0.13f));
        t.dc->FillRoundedRectangle({pill, r4, r4}, t.brush.Get());
        for (size_t i = 0; i < items.size(); i++) {
            if (int(i) == hot && int(i) != sel) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
                t.dc->FillRoundedRectangle({rects[i], r4, r4}, t.brush.Get());
            }
            Text(items[i], t.fBodyCenter.Get(), rects[i], Rgba(0xFFFFFF, int(i) == sel ? 0.96f : 0.7f));
        }
        // A linha de destaque embaixo da aba escolhida.
        const float cx = x + w / 2;
        t.brush->SetColor(Rgba(t.accent));
        t.dc->FillRoundedRectangle({{cx - 8 * s, pill.bottom - 3 * s, cx + 8 * s, pill.bottom - 1 * s}, s, s},
                                   t.brush.Get());
    }
};

////////////////////////////////////////////////////////////////////////////////
// Campo de texto de uma linha: cursor piscando no ritmo do Windows, seleção pelo mouse e pelo teclado,
// Ctrl+C/X/V/A, Ctrl+setas por palavra. Nomes de arquivo recusam \ / : * ? " < > |.

struct TextBox {
    std::wstring text, placeholder;
    D2D1_RECT_F r{};
    int caret = 0, anchor = 0;
    float scroll = 0;
    bool numeric = false, fileName = false, selecting = false;
    size_t maxLen = 120;
    double blinkT0 = 0, lastDown = -1e9, refuseT0 = -1e9;
    bool changed = false;  // A ferramenta zera depois de ler.
    int Lo() const { return std::min(caret, anchor); }
    int Hi() const { return std::max(caret, anchor); }
    void SetText(const std::wstring& s) {
        text = s.substr(0, maxLen);
        caret = anchor = int(text.size());
        changed = true;
    }
    void SelectAll() {
        anchor = 0;
        caret = int(text.size());
    }
};
TextBox* g_focus = nullptr;

ComPtr<IDWriteTextLayout> BoxLayout(const TextBox& b) {
    ComPtr<IDWriteTextLayout> l;
    t.dw->CreateTextLayout(b.text.c_str(), UINT32(b.text.size()), t.fBody.Get(), 100000, b.r.bottom - b.r.top, &l);
    return l;
}

float BoxPad() { return 10 * t.s; }

float CaretX(IDWriteTextLayout* l, int pos) {
    if (!l) return 0;
    float x = 0, y = 0;
    DWRITE_HIT_TEST_METRICS m{};
    l->HitTestTextPosition(UINT32(pos), FALSE, &x, &y, &m);
    return x;
}

int BoxHit(const TextBox& b, POINT p) {
    auto l = BoxLayout(b);
    if (!l) return 0;
    BOOL trailing = FALSE, inside = FALSE;
    DWRITE_HIT_TEST_METRICS m{};
    l->HitTestPoint(p.x - b.r.left - BoxPad() + b.scroll, (b.r.bottom - b.r.top) / 2, &trailing, &inside, &m);
    return std::clamp(int(m.textPosition + (trailing ? m.length : 0)), 0, int(b.text.size()));
}

bool WordChar(wchar_t c) { return iswalnum(c) || c == L'_'; }
int WordLeft(const std::wstring& s, int i) {
    while (i > 0 && !WordChar(s[size_t(i) - 1])) i--;
    while (i > 0 && WordChar(s[size_t(i) - 1])) i--;
    return i;
}
int WordRight(const std::wstring& s, int i) {
    const int n = int(s.size());
    while (i < n && WordChar(s[size_t(i)])) i++;
    while (i < n && !WordChar(s[size_t(i)])) i++;
    return i;
}

void BoxErase(TextBox& b, int from, int to) {
    if (from >= to) return;
    b.text.erase(size_t(from), size_t(to - from));
    b.caret = b.anchor = from;
    b.changed = true;
}

void BoxInsert(TextBox& b, const std::wstring& in) {
    std::wstring s;
    bool refused = false;
    for (wchar_t c : in) {
        if (c == L'\r' || c == L'\n') break;  // Só a primeira linha.
        const bool ok = c >= 32 && c != 127 && (!b.numeric || (c >= L'0' && c <= L'9')) &&
                        (!b.fileName || !wcschr(L"\\/:*?\"<>|", c));
        if (ok) s += c;
        else refused = true;
    }
    if (refused) b.refuseT0 = t.now;
    BoxErase(b, b.Lo(), b.Hi());
    s = s.substr(0, b.maxLen > b.text.size() ? b.maxLen - b.text.size() : 0);
    if (s.empty()) return;
    b.text.insert(size_t(b.caret), s);
    b.caret += int(s.size());
    b.anchor = b.caret;
    b.changed = true;
}

// Teclas de edição; devolve false para as que a ferramenta trata (Tab, Enter, Esc…).
bool BoxKey(TextBox& b, WPARAM vk) {
    const bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
    const int n = int(b.text.size());
    b.blinkT0 = t.now;
    auto move = [&](int to) {
        b.caret = std::clamp(to, 0, n);
        if (!shift) b.anchor = b.caret;
    };
    switch (vk) {
        case VK_LEFT:
            if (!shift && b.Lo() != b.Hi()) move(b.Lo());
            else move(ctrl ? WordLeft(b.text, b.caret) : b.caret - 1);
            return true;
        case VK_RIGHT:
            if (!shift && b.Lo() != b.Hi()) move(b.Hi());
            else move(ctrl ? WordRight(b.text, b.caret) : b.caret + 1);
            return true;
        case VK_HOME: move(0); return true;
        case VK_END: move(n); return true;
        case VK_BACK:
            if (b.Lo() != b.Hi()) BoxErase(b, b.Lo(), b.Hi());
            else BoxErase(b, ctrl ? WordLeft(b.text, b.caret) : std::max(0, b.caret - 1), b.caret);
            return true;
        case VK_DELETE:
            if (b.Lo() != b.Hi()) BoxErase(b, b.Lo(), b.Hi());
            else BoxErase(b, b.caret, ctrl ? WordRight(b.text, b.caret) : std::min(n, b.caret + 1));
            return true;
    }
    if (ctrl && vk == 'A') {
        b.SelectAll();
        return true;
    }
    if (ctrl && (vk == 'C' || vk == 'X')) {
        if (b.Lo() != b.Hi()) {
            SetClipboard(t.hwnd, b.text.substr(size_t(b.Lo()), size_t(b.Hi() - b.Lo())));
            if (vk == 'X') BoxErase(b, b.Lo(), b.Hi());
        }
        return true;
    }
    if (ctrl && vk == 'V') {
        BoxInsert(b, ClipboardText(t.hwnd));
        return true;
    }
    return false;
}

void BoxDown(TextBox& b, POINT p) {
    g_focus = &b;
    const int at = BoxHit(b, p);
    if (t.now - b.lastDown < GetDoubleClickTime()) {
        // Duplo clique: a palavra.
        int lo = at, hi = at;
        while (lo > 0 && WordChar(b.text[size_t(lo) - 1])) lo--;
        while (hi < int(b.text.size()) && WordChar(b.text[size_t(hi)])) hi++;
        b.anchor = lo;
        b.caret = hi;
        b.lastDown = -1e9;
        b.blinkT0 = t.now;
        return;
    }
    b.lastDown = t.now;
    b.caret = at;
    if (GetKeyState(VK_SHIFT) >= 0) b.anchor = at;
    b.selecting = true;
    b.blinkT0 = t.now;
}

void BoxDrag(TextBox& b, POINT p) {
    if (b.selecting) b.caret = BoxHit(b, p);
}

void DrawTextBox(TextBox& b, bool hot) {
    auto& dc = t.dc;
    const float s = t.s, r4 = 4 * s, pad = BoxPad();
    const bool focused = g_focus == &b;
    t.brush->SetColor(Rgba(0xFFFFFF, focused ? 0.10f : hot ? 0.085f : 0.06f));
    dc->FillRoundedRectangle({b.r, r4, r4}, t.brush.Get());
    // Recusou um caractere: a borda pisca em vermelho por um instante.
    const bool refused = t.now - b.refuseT0 < 400;
    t.brush->SetColor(refused ? Rgba(kDanger, 0.9f) : Rgba(0xFFFFFF, focused ? 0.14f : 0.09f));
    dc->DrawRoundedRectangle({{b.r.left + 0.5f, b.r.top + 0.5f, b.r.right - 0.5f, b.r.bottom - 0.5f}, r4, r4},
                             t.brush.Get());
    const D2D1_RECT_F inner{b.r.left + pad, b.r.top, b.r.right - pad, b.r.bottom};
    auto l = BoxLayout(b);
    // O cursor sempre à vista.
    const float cx = CaretX(l.Get(), b.caret), w = inner.right - inner.left;
    if (cx - b.scroll > w - 1) b.scroll = cx - w + 1;
    if (cx - b.scroll < 0) b.scroll = cx;
    if (l) {
        DWRITE_TEXT_METRICS m{};
        l->GetMetrics(&m);
        b.scroll = std::clamp(b.scroll, 0.0f, std::max(0.0f, m.widthIncludingTrailingWhitespace - w + 1));
    }
    dc->PushAxisAlignedClip(inner, D2D1_ANTIALIAS_MODE_ALIASED);
    const D2D1_POINT_2F origin{inner.left - b.scroll, b.r.top};
    if (b.text.empty() && !b.placeholder.empty())
        Text(b.placeholder, t.fBody.Get(), inner, Rgba(0xFFFFFF, 0.38f));
    if (l && focused && b.Lo() != b.Hi()) {
        UINT32 count = 0;
        l->HitTestTextRange(UINT32(b.Lo()), UINT32(b.Hi() - b.Lo()), 0, 0, nullptr, 0, &count);
        std::vector<DWRITE_HIT_TEST_METRICS> ms(count);
        if (count && SUCCEEDED(l->HitTestTextRange(UINT32(b.Lo()), UINT32(b.Hi() - b.Lo()), 0, 0, ms.data(), count,
                                                    &count))) {
            t.brush->SetColor(Rgba(t.accent, 0.6f));
            for (const auto& m : ms)
                dc->FillRectangle({origin.x + m.left, b.r.top + 6 * s, origin.x + m.left + m.width, b.r.bottom - 6 * s},
                                  t.brush.Get());
        }
    }
    if (l) {
        t.brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawTextLayout(origin, l.Get(), t.brush.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
    }
    const UINT blink = GetCaretBlinkTime();
    const bool on = blink == INFINITE || blink == 0 || std::fmod(t.now - b.blinkT0, 2.0 * blink) < blink;
    if (focused && on) {
        const float x = std::round(origin.x + cx) + 0.5f;
        t.brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawLine({x, b.r.top + 7 * s}, {x, b.r.bottom - 7 * s}, t.brush.Get(), 1.0f);
    }
    dc->PopAxisAlignedClip();
    // Em foco: a linha de destaque embaixo, como no Windows 11.
    if (focused) {
        t.brush->SetColor(Rgba(t.accent));
        dc->PushAxisAlignedClip({b.r.left, b.r.bottom - 2 * s, b.r.right, b.r.bottom}, D2D1_ANTIALIAS_MODE_ALIASED);
        dc->FillRoundedRectangle({b.r, r4, r4}, t.brush.Get());
        dc->PopAxisAlignedClip();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Lista com rolagem: a roda move o alvo e a posição chega até ele sem passar (aproximação exponencial,
// sem mola); a barra fina à direita arrasta na hora.

struct Scroller {
    float pos = 0, to = 0, max = 0;
    D2D1_RECT_F view{};
    bool dragging = false, hot = false;
    float grab = 0;
    void SetContent(float content) {
        max = std::max(0.0f, content - (view.bottom - view.top));
        to = std::clamp(to, 0.0f, max);
        pos = std::clamp(pos, 0.0f, max);
    }
    void Wheel(int delta, float step) { to = std::clamp(to - delta / 120.0f * step, 0.0f, max); }
    void Reveal(float top, float bottom) {  // Garante que a faixa [top, bottom] (do conteúdo) apareça.
        const float h = view.bottom - view.top;
        if (top < to) to = top;
        if (bottom > to + h) to = bottom - h;
        to = std::clamp(to, 0.0f, max);
    }
    void Update(double dt) {
        if (dragging) return;
        pos += (to - pos) * float(1 - std::exp(-dt / 45.0));
        if (std::abs(to - pos) < 0.3f) pos = to;
    }
    D2D1_RECT_F Thumb() const {
        const float s = t.s, h = view.bottom - view.top, th = std::max(28 * s, h * h / (h + max));
        const float y = view.top + (max > 0 ? (h - th) * pos / max : 0);
        return {view.right - 8 * s, y, view.right - 2 * s, y + th};
    }
    bool OnBar(POINT p) const { return max > 0 && p.x >= view.right - 12 * t.s && p.y >= view.top && p.y < view.bottom; }
    bool Down(POINT p) {
        if (!OnBar(p)) return false;
        const D2D1_RECT_F th = Thumb();
        grab = InRect(p, {th.left - 6 * t.s, th.top, th.right + 2 * t.s, th.bottom}) ? p.y - th.top : (th.bottom - th.top) / 2;
        dragging = true;
        Drag(p);
        return true;
    }
    void Drag(POINT p) {
        if (!dragging) return;
        const D2D1_RECT_F th = Thumb();
        const float track = (view.bottom - view.top) - (th.bottom - th.top);
        pos = to = std::clamp((p.y - grab - view.top) / std::max(1.0f, track), 0.0f, 1.0f) * max;
    }
    void Draw() {
        if (max <= 0) return;
        const D2D1_RECT_F th = Thumb();
        const float w = (hot || dragging) ? 6 * t.s : 3 * t.s;
        const D2D1_RECT_F bar{th.right - w, th.top, th.right, th.bottom};
        t.brush->SetColor(Rgba(0xFFFFFF, hot || dragging ? 0.42f : 0.22f));
        t.dc->FillRoundedRectangle({bar, w / 2, w / 2}, t.brush.Get());
    }
};

////////////////////////////////////////////////////////////////////////////////
// A janela de uma ferramenta.

struct ToolUi {
    std::wstring title, subtitle;
    float width = 460, maxHeight = 600;  // DIPs.
    bool popup = false;  // Painel passageiro (Win+V): sem botão na barra, por cima das janelas.
    bool fixed = false;  // Sem o X e sem arrastar (Desligar: o dono, 21/12); Esc ainda fecha.
    float veil = -1;     // Véu do vidro só deste cartão (0–1); -1: o do Tema (lv).
    virtual ~ToolUi() = default;
    virtual float WantHeight() = 0;      // DIPs.
    virtual void Layout() {}             // Depois que a escala do monitor é conhecida.
    virtual void Opened() {}
    virtual void Draw(double dt) = 0;    // Dentro do cartão, depois do cabeçalho.
    virtual void Move(POINT) {}
    virtual void Down(POINT) {}
    virtual void Up(POINT) {}
    virtual void Wheel(POINT, int) {}
    virtual bool Key(WPARAM) { return false; }  // false: Esc fecha.
    virtual void Char(wchar_t) {}
    virtual void Leave() {}
    virtual HCURSOR Cursor(POINT) { return nullptr; }
    virtual bool Interactive(POINT) { return false; }  // Algo clicável no cabeçalho (não arrasta).
    virtual void Closing() {}
    virtual void Before() {}   // Antes de cada quadro do cartão: outra superfície (a tela inteira do `power`).
};

struct ToolWin {
    ToolUi* ui = nullptr;
    float fromH = 0, toH = 0, cardH = 0;
    double resizeT0 = -1e9;
    bool down = false;
} tw;

void ToolClose() { StartClose(); }

LRESULT CALLBACK ToolProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    ToolUi* ui = tw.ui;
    if (!ui) return DefWindowProcW(hwnd, msg, wp, lp);
    if (DragCard(hwnd, msg, wp)) return 0;
    switch (msg) {
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &p);
            if (!InCard(p)) return HTTRANSPARENT;
            if (!ui->fixed && !tw.down && p.y < t.card.top + 62 * t.s && !InRect(p, t.CloseRect()) &&
                !ui->Interactive(p))
                return HTCAPTION;
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            t.hoverX = !ui->fixed && InRect(p, t.CloseRect());
            ui->Move(p);
            if (!t.tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                t.tracking = TrackMouseEvent(&tme);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            t.hoverX = t.tracking = false;
            if (!tw.down) ui->Leave();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            SetCapture(hwnd);
            SetFocus(hwnd);
            tw.down = true;
            ui->Down(p);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            const bool was = tw.down;
            tw.down = false;
            ReleaseCapture();
            if (!was) return 0;
            if (!ui->fixed && InRect(p, t.CloseRect())) ToolClose();
            else ui->Up(p);
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (tw.down) {
                tw.down = false;
                ui->Up({-10000, -10000});
            }
            return 0;
        case WM_MOUSEWHEEL: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &p);
            ui->Wheel(p, GET_WHEEL_DELTA_WPARAM(wp));
            return 0;
        }
        case WM_KEYDOWN:
            if (!ui->Key(wp) && wp == VK_ESCAPE) ToolClose();
            return 0;
        case WM_CHAR:
            ui->Char(wchar_t(wp));
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                POINT p;
                GetCursorPos(&p);
                ScreenToClient(hwnd, &p);
                HCURSOR c = ui->Cursor(p);
                SetCursor(c ? c : LoadCursorW(nullptr, IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_CLOSE:
            ToolClose();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool ToolStep(double dt) {
    ToolUi& ui = *tw.ui;
    const float s = t.s;
    // A altura do cartão acompanha o conteúdo, devagar-rápido-devagar.
    const float want = std::round(std::min(ui.WantHeight(), ui.maxHeight) * s);
    if (want != tw.toH) {
        tw.fromH = tw.cardH;
        tw.toH = want;
        tw.resizeT0 = t.now;
    }
    const double k = EaseInOut((t.now - tw.resizeT0) / kResizeMs);
    const float h = k >= 1 ? tw.toH : tw.fromH + float(k) * (tw.toH - tw.fromH);
    if (std::abs(h - tw.cardH) > 0.25f) {
        tw.cardH = h;
        SetCardHeight(h);
    }
    ui.Before();
    BeginCard();
    Text(ui.title, t.fHead.Get(), {t.card.left + 20 * s, t.card.top + 18 * s, t.card.right - 48 * s, t.card.top + 42 * s},
         Rgba(0xFFFFFF, 0.95f));
    Text(ui.subtitle, t.fDetail.Get(), {t.card.left + 20 * s, t.card.top + 42 * s, t.card.right - 20 * s, t.card.top + 60 * s},
         Rgba(0xFFFFFF, 0.62f));
    if (!ui.fixed) DrawCloseButton();
    t.dc->PushAxisAlignedClip(t.card, D2D1_ANTIALIAS_MODE_ALIASED);
    ui.Draw(dt);
    t.dc->PopAxisAlignedClip();
    EndCard();
    return true;
}

// Um cartão aberto por um atalho (Win+V) não tem direito ao primeiro plano: a última tecla foi para outra
// janela. Uma entrada vazia deste processo resolve quase sempre (o mesmo que o PowerToys faz); senão, a fila
// de entrada da janela da frente empresta o direito por um instante.
void GrabForeground(HWND h) {
    INPUT none{};
    none.type = INPUT_MOUSE;
    SendInput(1, &none, sizeof(none));
    SetForegroundWindow(h);
    if (GetForegroundWindow() == h) return;
    const HWND fg = GetForegroundWindow();
    const DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0, me = GetCurrentThreadId();
    if (fgThread && fgThread != me && AttachThreadInput(me, fgThread, TRUE)) {
        SetForegroundWindow(h);
        BringWindowToTop(h);
        AttachThreadInput(me, fgThread, FALSE);
    }
    Log(L"cartão: primeiro plano %ls", GetForegroundWindow() == h ? L"ok" : L"recusado");
}

int RunToolWindow(HINSTANCE inst, ToolUi& ui) {
    tw = ToolWin{};
    tw.ui = &ui;
    g_focus = nullptr;
    const float h0 = std::min(ui.WantHeight(), ui.maxHeight);
    if (!InitWin(inst, ui.width, ui.maxHeight, h0, true, ToolProc, kToolClass)) {
        Log(L"ferramenta: a janela não abriu");
        ReleaseWin();
        tw = ToolWin{};
        return 1;
    }
    if (ui.veil >= 0) t.glassVeil = ui.veil;
    tw.cardH = tw.toH = t.card.bottom - t.card.top;
    // Uma janela comum: na barra de tarefas e no Alt+Tab, sem ficar por cima de tudo (dá para olhar a
    // pasta enquanto ela está aberta).
    if (!ui.popup) {
        LONG_PTR ex = GetWindowLongPtrW(t.hwnd, GWL_EXSTYLE);
        SetWindowLongPtrW(t.hwnd, GWL_EXSTYLE, (ex & ~LONG_PTR(WS_EX_TOOLWINDOW | WS_EX_TOPMOST)) | WS_EX_APPWINDOW);
        SetWindowPos(t.hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    SetWindowTextW(t.hwnd, ui.title.c_str());
    // O cartão já anima a abertura e o fechamento: o Window Motion não anima de novo (docs/CONEXOES.md).
    SetPropW(t.hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    ui.Layout();
    t.now = NowMs();
    t.openT0 = g_snapT0 = t.now;
    ShowWindow(t.hwnd, SW_SHOW);
    if (ui.popup) GrabForeground(t.hwnd);
    else SetForegroundWindow(t.hwnd);
    SetFocus(t.hwnd);
    ui.Opened();
    RunLoop(ToolStep);
    ui.Closing();
    // Já transparente: some com a propriedade ainda posta (o Window Motion não anima o fechamento) e só
    // então a propriedade sai, antes de a janela ser destruída.
    ShowWindow(t.hwnd, SW_HIDE);
    RemovePropW(t.hwnd, L"LvMotionSkip");
    ReleaseWin();
    tw = ToolWin{};
    g_focus = nullptr;
    return 0;
}

// Uma operação do Explorer (renomear, mover, Lixeira) numa linha de execução à parte, para o cartão
// continuar animando. Com FOF_ALLOWUNDO, Ctrl+Z na pasta desfaz (dentro do Explorer).
struct FileOpJob {
    std::atomic<bool> done{false};
    std::atomic<bool> ok{false};
    std::atomic<bool> aborted{false};
};

template <class F>
std::shared_ptr<FileOpJob> RunFileOp(DWORD flags, F fill) {
    auto job = std::make_shared<FileOpJob>();
    const HWND owner = t.hwnd;
    Detached([job, flags, fill, owner] {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        {
            ComPtr<IFileOperation> op;
            HRESULT hr = CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op));
            if (SUCCEEDED(hr)) hr = op->SetOperationFlags(flags);
            if (SUCCEEDED(hr)) op->SetOwnerWindow(owner);
            if (SUCCEEDED(hr)) hr = fill(op.Get());
            if (SUCCEEDED(hr)) hr = op->PerformOperations();
            BOOL aborted = FALSE;
            if (op) op->GetAnyOperationsAborted(&aborted);
            job->aborted = aborted != FALSE;
            job->ok = SUCCEEDED(hr) && !aborted;
            if (FAILED(hr)) Log(L"ferramenta: operação falhou: %ls", HrText(hr).c_str());
        }
        CoUninitialize();
        job->done = true;
    });
    return job;
}

ComPtr<IShellItem> ItemOf(const std::wstring& path) {
    ComPtr<IShellItem> item;
    SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item));
    return item;
}
