// Um cartão de vidro pronto, para um mod que só quer mostrar um: janela sem foco, sombra, borda, vidro ao vivo
// (peça lv-vidro, que vem antes), entrar e sair (devagar-rápido-devagar e 8 px), uma faixa animada pelo relógio do DWM,
// textos. O mod preenche os campos, chama Create na linha dele, e o laço de mensagens dela cuida do resto:
//   g_card.width = 320; g_card.height = 64; g_card.place = ...; g_card.draw = ...; g_card.mouse = ...;
//   if (g_card.Create(L"LvMeuCartao")) { g_card.Open(); ... g_card.Redraw(); ... g_card.Close(); ... g_card.Destroy(); }
// Fechado há 5 s ele solta a captura e a GPU. Medidas em dip; `s` é a escala do monitor. Precisa de <functional>,
// <map>, <windowsx.h>, <dwmapi.h> e <dwrite.h>.
struct LvCard {
    float width = 320, height = 64, radius = 8;
    std::function<POINT(const MONITORINFO& monitor, SIZE card, float s)> place;  // O canto do cartão, na tela.
    std::function<void(LvCard& card)> draw;                                      // O conteúdo (dentro de BeginDraw).
    std::function<void(UINT msg, WPARAM wParam, D2D1_POINT_2F at)> mouse;         // `at` em dip, a partir do cartão.
    std::function<LRESULT(UINT msg, WPARAM wParam, LPARAM lParam)> other;         // As mensagens do mod (WM_APP em diante, WM_TIMER).

    HWND hwnd = nullptr;
    float s = 1;
    bool open = false;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1SolidColorBrush> brush;

    static constexpr float kMargin = 28;
    static constexpr double kInMs = 200, kOutMs = 240;
    static constexpr UINT_PTR kEndTimer = 0x4C01, kFreeTimer = 0x4C02, kAskTimer = 0x4C03;

    bool Create(const wchar_t* className) {
        cls = className;
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = Proc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = cls;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassExW(&wc);
        hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                   WS_EX_NOREDIRECTIONBITMAP,
                               cls, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, this);
        if (!hwnd) return false;
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
        SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
        BOOL off = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));
        g_osdWnd = hwnd;
        return true;
    }

    void Destroy() {
        if (!hwnd) return;
        g_osdWnd = nullptr;
        LetGo();
        DestroyWindow(hwnd);
        hwnd = nullptr;
        UnregisterClassW(cls, GetModuleHandleW(nullptr));
    }

    bool Open(HMONITOR monitor) {
        if (!hwnd || !EnsureGfx()) return false;
        if (LvGfxNew()) Free();
        RequestBorderless();
        KillTimer(hwnd, kEndTimer);
        KillTimer(hwnd, kFreeTimer);
        RefreshTheme();
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(monitor, &mi) || !Build(monitor)) return false;
        const SIZE size{LONG(card.right - card.left), LONG(card.bottom - card.top)};
        const POINT at = place ? place(mi, size, s) : POINT{mi.rcWork.left, mi.rcWork.top};
        const bool visible = opTo > 0 || IsWindowVisible(hwnd);
        if (!visible) {
            backShown = false;
            backFx->SetOpacity(0.0f);
            blurTarget.Reset();
        }
        open = true;
        Chrome();
        SetWindowPos(hwnd, HWND_TOPMOST, at.x - int(card.left), at.y - int(card.top), w, h,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
        StartCapture(monitor);
        Back();
        Fade(1, kInMs);
        g_gfx.dcomp->Commit();
        // A permissão da captura (só a primeira vez no processo) ainda não chegou: o vidro entra quando chegar.
        if (g_borderless < 2) SetTimer(hwnd, kAskTimer, 30, nullptr);
        return true;
    }

    void Close() {
        if (!open) return;
        open = false;
        if (GetCapture() == hwnd) ReleaseCapture();
        Fade(0, kOutMs);
        g_gfx.dcomp->Commit();
        SetTimer(hwnd, kEndTimer, UINT(opMs) + 20, nullptr);
    }

    void Redraw() {
        if (!open || !root) return;
        Chrome();
        g_gfx.dcomp->Commit();
    }

    // A faixa: um retângulo (dip, no cartão) de uma cor só, preenchido de `from` a `to` (0 a 1) em `ms`, sem acordar
    // ninguém. ms 0: agora.
    void Strip(D2D1_RECT_F r, UINT32 rgb, double from, double to, double ms) {
        if (!root) return;
        const int sw = std::max(1, int(std::round((r.right - r.left) * s))), sh = std::max(1, int(std::round((r.bottom - r.top) * s)));
        if (sw != stripW || sh != stripH || rgb != stripRgb) {
            strip.Reset();
            if (FAILED(g_gfx.dcomp->CreateSurface(sw, sh, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &strip))) return;
            stripW = sw;
            stripH = sh;
            stripRgb = rgb;
            auto bmp = TargetBitmap(sw, sh);
            if (!bmp) return;
            auto& c = g_gfx.res;
            c->SetTarget(bmp.Get());
            c->BeginDraw();
            c->SetTransform(D2D1::Matrix3x2F::Identity());
            c->Clear(Rgba(rgb));
            c->EndDraw();
            c->SetTarget(nullptr);
            Present(strip.Get(), bmp.Get());
            stripVisual->SetContent(strip.Get());
            stripVisual->SetClip(stripClip.Get());
            stripClip->SetLeft(0.0f);
            stripClip->SetTop(0.0f);
            stripClip->SetBottom(float(sh));
            Round(stripClip.Get(), sh / 2.0f);
        }
        stripVisual->SetOffsetX(std::round(card.left + r.left * s));
        stripVisual->SetOffsetY(std::round(card.top + r.top * s));
        ComPtr<IDCompositionAnimation> a;
        if (ms > 0 && SUCCEEDED(g_gfx.dcomp->CreateAnimation(&a))) {
            a->AddCubic(0, float(from * sw), float((to - from) * sw * 1000 / ms), 0, 0);
            a->End(ms / 1000, float(to * sw));
            stripClip->SetRight(a.Get());
        } else {
            stripClip->SetRight(float(to * sw));
        }
        g_gfx.dcomp->Commit();
    }
    void NoStrip() {
        if (!root || !strip) return;
        stripClip->SetRight(0.0f);
        g_gfx.dcomp->Commit();
    }

    // Só dentro de `draw`. Medidas em dip, a partir do canto do cartão.
    D2D1_RECT_F At(D2D1_RECT_F r) const {
        return {card.left + r.left * s, card.top + r.top * s, card.left + r.right * s, card.top + r.bottom * s};
    }
    enum { Left, Center, Right };
    void Text(const std::wstring& text, D2D1_RECT_F r, float size, D2D1_COLOR_F color, bool bold = false, int align = Left,
              bool icon = false) {
        auto& f = formats[int(size * 10) * 16 + int(bold) + align * 2 + int(icon) * 8];
        if (!f) {
            if (FAILED(g_gfx.dwrite->CreateTextFormat((icon ? g_gfx.iconFamily : g_gfx.textFamily).c_str(), nullptr,
                                                      bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                                                      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size * s, L"", &f)))
                return;
            f->SetTextAlignment(align == Center ? DWRITE_TEXT_ALIGNMENT_CENTER
                                : align == Right ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        r = At(r);
        ComPtr<IDWriteTextLayout> layout;
        if (text.empty() || FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), UINT32(text.size()), f.Get(), r.right - r.left,
                                                                  r.bottom - r.top, &layout)))
            return;
        if (!icon) {
            ComPtr<IDWriteTypography> digits;  // Algarismos da mesma largura: a contagem não treme.
            if (SUCCEEDED(g_gfx.dwrite->CreateTypography(&digits))) {
                digits->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
                layout->SetTypography(digits.Get(), {0, UINT32(text.size())});
            }
            DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            ComPtr<IDWriteInlineObject> dots;
            g_gfx.dwrite->CreateEllipsisTrimmingSign(f.Get(), &dots);
            layout->SetTrimming(&trim, dots.Get());
        }
        brush->SetColor(color);
        dc->DrawTextLayout({r.left, r.top}, layout.Get(), brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void Box(D2D1_RECT_F r, float round, D2D1_COLOR_F color) {
        brush->SetColor(color);
        dc->FillRoundedRectangle({At(r), round * s, round * s}, brush.Get());
    }

private:
    const wchar_t* cls = nullptr;
    int w = 0, h = 0, stripW = 0, stripH = 0;
    UINT32 stripRgb = 0;
    float builtW = 0, builtH = 0, builtR = 0;
    D2D1_RECT_F card{};
    HMONITOR monitor = nullptr;
    bool backShown = false;
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, chrome, stripVisual;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip, stripClip;
    ComPtr<IDCompositionSurface> backSurface, chromeSurface, strip;
    ComPtr<ID2D1Bitmap1> blurTarget, frame;
    std::map<int, ComPtr<IDWriteTextFormat>> formats;

    static void Round(IDCompositionRectangleClip* c, float r) {
        c->SetTopLeftRadiusX(r); c->SetTopLeftRadiusY(r); c->SetTopRightRadiusX(r); c->SetTopRightRadiusY(r);
        c->SetBottomLeftRadiusX(r); c->SetBottomLeftRadiusY(r); c->SetBottomRightRadiusX(r); c->SetBottomRightRadiusY(r);
    }

    static bool Glass() { return g_borderless == 2 && g_gfx.blur; }

    void Free() {
        dc.Reset(); brush.Reset();
        target.Reset(); root.Reset(); back.Reset(); chrome.Reset(); stripVisual.Reset();
        rootFx.Reset(); backFx.Reset(); slide.Reset(); backClip.Reset(); stripClip.Reset();
        backSurface.Reset(); chromeSurface.Reset(); strip.Reset(); blurTarget.Reset(); frame.Reset();
        formats.clear();
        stripW = stripH = 0;
        monitor = nullptr;
        opFrom = opTo = 0;
        opMs = 1;
    }

    // Solta a captura e a GPU. Sem o Commit o compositor guarda as remoções pendentes e nada morre: cada abertura
    // deixava uma placa inteira viva (medido em 22/12: 209 referências e 20 a 42 linhas do driver por vez).
    void LetGo() {
        StopCapture();
        Free();
        if (g_gfx.dcomp) g_gfx.dcomp->Commit();
        g_gfx = Gfx{};
    }

    bool Build(HMONITOR wanted) {
        UINT dx = 96, dy = 96;
        using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
        static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
            GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
        if (getDpi) getDpi(wanted, 0, &dx, &dy);
        const float scale = dx / 96.0f;
        if (root && monitor == wanted && scale == s && builtW == width && builtH == height && builtR == radius) return true;
        Free();
        s = scale;
        monitor = wanted;
        builtW = width;
        builtH = height;
        builtR = radius;
        const float m = std::round(kMargin * s), cw = std::round(width * s), ch = std::round(height * s);
        w = int(cw + 2 * m);
        h = int(ch + 2 * m);
        card = {m, m, m + cw, m + ch};
        auto& d = g_gfx.dcomp;
        const auto surface = [&](int sw, int sh, ComPtr<IDCompositionSurface>& out) {
            return SUCCEEDED(d->CreateSurface(sw, sh, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &out));
        };
        if (FAILED(d->CreateTargetForHwnd(hwnd, TRUE, &target)) || FAILED(d->CreateVisual(&root)) ||
            FAILED(d->CreateVisual(&back)) || FAILED(d->CreateVisual(&chrome)) || FAILED(d->CreateVisual(&stripVisual)) ||
            FAILED(d->CreateEffectGroup(&rootFx)) || FAILED(d->CreateEffectGroup(&backFx)) ||
            FAILED(d->CreateTranslateTransform(&slide)) || FAILED(d->CreateRectangleClip(&backClip)) ||
            FAILED(d->CreateRectangleClip(&stripClip)) || !surface(w, h, chromeSurface) || !surface(int(cw), int(ch), backSurface)) {
            Free();
            return false;
        }
        const float r = radius * s;
        auto* c = backClip.Get();
        c->SetLeft(0.0f); c->SetTop(0.0f); c->SetRight(cw); c->SetBottom(ch);
        Round(c, r);
        back->SetOffsetX(card.left);
        back->SetOffsetY(card.top);
        back->SetContent(backSurface.Get());
        back->SetClip(c);
        backFx->SetOpacity(0.0f);
        back->SetEffect(backFx.Get());
        backShown = false;
        chrome->SetContent(chromeSurface.Get());
        rootFx->SetOpacity(0.0f);
        root->SetEffect(rootFx.Get());
        root->SetTransform(slide.Get());
        root->AddVisual(back.Get(), FALSE, nullptr);
        root->AddVisual(chrome.Get(), TRUE, back.Get());
        root->AddVisual(stripVisual.Get(), TRUE, chrome.Get());
        target->SetRoot(root.Get());
        return true;
    }

    // Sombra, véu e bordas uma vez por tamanho; o conteúdo por cima, a cada mudança.
    void Chrome() {
        auto& c = g_gfx.res;
        const D2D1_ROUNDED_RECT shape{card, radius * s, radius * s};
        if (!frame) {
            auto shapeBmp = TargetBitmap(w, h);
            frame = TargetBitmap(w, h);
            if (!shapeBmp || !frame) return;
            ComPtr<ID2D1SolidColorBrush> b;
            c->CreateSolidColorBrush(Rgba(0), &b);
            c->SetTarget(shapeBmp.Get());
            c->BeginDraw();
            c->SetTransform(D2D1::Matrix3x2F::Identity());
            c->Clear(D2D1::ColorF(0, 0, 0, 0));
            c->FillRoundedRectangle(shape, b.Get());
            c->EndDraw();
            ComPtr<ID2D1RectangleGeometry> whole;
            ComPtr<ID2D1RoundedRectangleGeometry> inner;
            ComPtr<ID2D1PathGeometry> outside;
            ComPtr<ID2D1GeometrySink> sink;
            g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(w), float(h)}, &whole);
            g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &inner);
            g_gfx.d2dFactory->CreatePathGeometry(&outside);
            if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
                whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
                sink->Close();
            }
            c->SetTarget(frame.Get());
            c->BeginDraw();
            c->Clear(D2D1::ColorF(0, 0, 0, 0));
            if (outside && g_gfx.shadowWide && g_gfx.shadowNear) {
                c->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), outside.Get()), nullptr);
                const auto shadow = [&](ID2D1Effect* fx, float sigma, float dark, float down) {
                    fx->SetInput(0, shapeBmp.Get());
                    fx->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, sigma * s);
                    fx->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, dark));
                    c->DrawImage(fx, D2D1::Point2F(0, down * s));
                    fx->SetInput(0, nullptr);
                };
                shadow(g_gfx.shadowWide.Get(), 9.0f, 0.46f, 6);
                shadow(g_gfx.shadowNear.Get(), 1.5f, 0.30f, 1);
                c->PopLayer();
            }
            c->EndDraw();
            c->SetTarget(nullptr);
        }
        auto bmp = TargetBitmap(w, h);
        if (!bmp) return;
        c->SetTarget(bmp.Get());
        c->BeginDraw();
        c->SetTransform(D2D1::Matrix3x2F::Identity());
        c->Clear(D2D1::ColorF(0, 0, 0, 0));
        c->DrawBitmap(frame.Get());
        brush.Reset();
        c->CreateSolidColorBrush(Glass() ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f), &brush);
        c->FillRoundedRectangle(shape, brush.Get());
        const auto line = [&](float in, ID2D1Brush* b) {
            c->DrawRoundedRectangle({{card.left + in, card.top + in, card.right - in, card.bottom - in}, radius * s - in + 0.5f,
                                     radius * s - in + 0.5f}, b, 1.0f);
        };
        brush->SetColor(Rgba(0, 0.55f));
        line(0.5f, brush.Get());
        const D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)}, {1.0f, Rgba(0xFFFFFF, 0.045f)}};
        ComPtr<ID2D1GradientStopCollection> all;
        ComPtr<ID2D1LinearGradientBrush> edge;
        c->CreateGradientStopCollection(stops, 3, &all);
        if (all) c->CreateLinearGradientBrush({{0, card.top}, {0, card.bottom}}, all.Get(), &edge);
        if (edge) line(1.5f, edge.Get());
        dc = c;
        if (draw) draw(*this);
        c->EndDraw();
        c->SetTarget(nullptr);
        Present(chromeSurface.Get(), bmp.Get());
    }

    void Back() {
        if (!Glass() || !backSurface || !g_cap.valid || !g_cap.lastBitmap) return;
        const int cw = int(card.right - card.left), ch = int(card.bottom - card.top);
        if (!blurTarget) blurTarget = TargetBitmap(cw, ch);
        if (!blurTarget) return;
        RECT wr{};
        GetWindowRect(hwnd, &wr);
        const RECT& mon = g_cap.monRect;
        const float sigma = g_glass.blur * s, pad = 3 * sigma;
        const float left = wr.left + card.left - mon.left, top = wr.top + card.top - mon.top;
        const D2D1_RECT_F crop{std::max(0.0f, left - pad), std::max(0.0f, top - pad),
                               std::min(float(mon.right - mon.left), left + cw + pad), std::min(float(mon.bottom - mon.top), top + ch + pad)};
        auto& c = g_gfx.res;
        g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
        g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
        LvGlassUse(hwnd, crop);
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
        c->SetTarget(blurTarget.Get());
        c->BeginDraw();
        c->SetTransform(D2D1::Matrix3x2F::Identity());
        c->Clear(D2D1::ColorF(0x121212));
        c->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
        c->EndDraw();
        c->SetTarget(nullptr);
        g_gfx.crop->SetInput(0, nullptr);
        Present(backSurface.Get(), blurTarget.Get());
        if (!backShown) {
            backShown = true;
            if (auto a = Ease(0, 1, 160)) backFx->SetOpacity(a.Get());
        }
    }

    void Fade(double to, double ms) {
        const double from = opFrom + (opTo - opFrom) * EaseInOut(SinceMs(opStart) / opMs), rise = 8.0 * s;
        opFrom = from;
        opTo = to;
        opMs = ms * std::max(0.25, std::abs(to - from));
        QueryPerformanceCounter(&opStart);
        if (auto a = Ease(from, to, opMs)) rootFx->SetOpacity(a.Get());
        if (auto a = Ease(rise * (1 - from), rise * (1 - to), opMs)) slide->SetOffsetY(a.Get());
    }

    LRESULT On(UINT msg, WPARAM wParam, LPARAM lParam) {
        POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        switch (msg) {
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, IsWindowVisible(hwnd)) || !root) return 0;
                Back();
                g_gfx.dcomp->Commit();
                return 0;
            case WM_NCHITTEST:
                ScreenToClient(hwnd, &pt);
                return open && pt.x >= card.left && pt.x < card.right && pt.y >= card.top && pt.y < card.bottom ? HTCLIENT
                                                                                                              : HTTRANSPARENT;
            case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
            case WM_MOUSEWHEEL: ScreenToClient(hwnd, &pt); [[fallthrough]];
            case WM_MOUSEMOVE: case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP: {
                if (msg == WM_MOUSEMOVE) {
                    TRACKMOUSEEVENT leave{sizeof(leave), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&leave);
                }
                if (open && mouse) mouse(msg, wParam, {(pt.x - card.left) / s, (pt.y - card.top) / s});
                return 0;
            }
            case WM_MOUSELEAVE:
                if (open && mouse) mouse(msg, wParam, {-1, -1});
                return 0;
            case WM_TIMER:
                if (wParam == kEndTimer) {
                    KillTimer(hwnd, kEndTimer);
                    if (open) return 0;
                    ShowWindow(hwnd, SW_HIDE);
                    SetTimer(hwnd, kFreeTimer, 5000, nullptr);
                    return 0;
                }
                if (wParam == kAskTimer) {
                    if (g_borderless < 2 && open) return 0;
                    KillTimer(hwnd, kAskTimer);
                    if (open && StartCapture(monitor)) Redraw();
                    return 0;
                }
                if (wParam == kFreeTimer) {
                    KillTimer(hwnd, kFreeTimer);
                    if (open) return 0;
                    LetGo();
                    SetProcessWorkingSetSize(GetCurrentProcess(), SIZE_T(-1), SIZE_T(-1));
                    return 0;
                }
                break;
            case WM_DISPLAYCHANGE: case WM_DPICHANGED:
                if (!root) return 0;
                StopCapture();
                open = false;
                ShowWindow(hwnd, SW_HIDE);
                Free();
                SetTimer(hwnd, kFreeTimer, 5000, nullptr);
                return 0;
        }
        return other ? other(msg, wParam, lParam) : DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
        if (msg == WM_NCCREATE) {
            SetWindowLongPtrW(h, GWLP_USERDATA, LONG_PTR(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams));
            return DefWindowProcW(h, msg, wParam, lParam);
        }
        auto* me = reinterpret_cast<LvCard*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (!me || me->hwnd != h) return DefWindowProcW(h, msg, wParam, lParam);
        try {
            return me->On(msg, wParam, lParam);
        } catch (...) {
            LvHandlerFailed(L"cartão", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        return DefWindowProcW(h, msg, wParam, lParam);
    }
};
