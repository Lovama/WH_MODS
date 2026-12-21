////////////////////////////////////////////////////////////////////////////////
// Os efeitos de tela inteira do cartão Desligar (power.inc). O dono, 21/12: "todo meu monitor, como se fosse um
// organismo vivo... a tela faz animação ficando preta". Uma janela própria cobre o monitor (a do cartão só tem o
// tamanho dele), embaixo do cartão, e um pixel shader deforma a captura ao vivo da tela (a mesma do vidro):
//   Desligar:  no anel, a tela pulsa a partir do botão, como um coração, e as bordas escurecem vivas; depois se
//              contrai como uma pupila para dentro do botão, até uma gota roxa que apaga.
//   Reiniciar: o mesmo corpo, girando em redemoinho.
//   Suspender: pálpebras: a tela pisca de sono, embaça e fecha.
//   Bloquear:  vidro fosco que se espalha do botão até as bordas, como uma respiração.
// Só GPU (D3D11 na superfície do DirectComposition), no relógio do laço do cartão. Nada clareia a tela: a borda e a
// gota na cor de destaque são finas, sem brilho espalhado.

const char kPowerShader[] = R"(
cbuffer C : register(b0) {
    float4 res;     // largura, altura, proporção, tempo (s)
    float4 state;   // efeito, vida (0-1, o anel), progresso (0-1), opacidade
    float4 accent;  // rgb, escala do monitor
    float4 focus;   // centro (uv), _, _
};
Texture2D tex : register(t0);
SamplerState smp : register(s0);

float hash(float2 p) { p = frac(p * float2(123.34, 456.21)); p += dot(p, p + 45.32); return frac(p.x * p.y); }
float noise(float2 p) {
    float2 i = floor(p), f = frac(p);
    f = f * f * f * (f * (f * 6 - 15) + 10);
    return lerp(lerp(hash(i), hash(i + float2(1, 0)), f.x), lerp(hash(i + float2(0, 1)), hash(i + 1), f.x), f.y) * 2 - 1;
}
float fbm(float2 p) { return noise(p) * 0.6 + noise(p * 2.03 + 7.1) * 0.28 + noise(p * 4.1 + 3.7) * 0.12; }
float ease(float x) { x = saturate(x); return x < 0.5 ? 4 * x * x * x : 1 - pow(abs(2 - 2 * x), 3) / 2; }

float3 screenAt(float2 uv, float px) {  // px: raio do desfoque
    if (px < 0.75) return tex.SampleLevel(smp, uv, 0).rgb;
    float lod = max(0, log2(px / 2.5));
    float3 sum = 0;
    [loop] for (int i = 0; i < 16; i++) {
        float a = i * 2.39996, r = sqrt((i + 0.5) / 16) * px;
        sum += tex.SampleLevel(smp, uv + float2(cos(a), sin(a)) * r / res.xy, lod).rgb;
    }
    return sum / 16;
}

float3 body(float2 uv, float spin) {
    float time = res.w, life = state.y, p = state.z;
    float2 asp = float2(res.z, 1), d = (uv - focus.xy) * asp;
    float r = max(length(d), 1e-4);
    float2 dir = d / r;
    float e = ease(p / 0.88);
    float open = lerp(lerp(1.75, 0.98, life), -0.02, e);         // a pupila
    float wob = 0.20 * saturate(open * 1.3);
    float n = noise(dir * 1.3 + float2(time * 0.35, -time * 0.28)) * 0.8 + noise(dir * 2.6 + 9 - time * 0.4) * 0.22;
    float edge = open - r - n * wob;                              // > 0: dentro do corpo
    // O coração: duas ondas que saem do botão e empurram a imagem.
    float push = 0;
    [loop] for (int i = 0; i < 4; i++) {
        float age = time - (i / 2) * 0.62 - (i % 2) * 0.17;
        if (age > 0) { float x = (r - age * 1.5) / 0.10; push += exp(-x * x) * exp(-age * 1.6) * (i % 2 ? 0.55 : 1); }
    }
    float2 flow = float2(fbm(d * 2.2 + time * 0.3), fbm(d * 2.2 + 31 - time * 0.26));
    float squeeze = 1 / max(0.10, pow(saturate(open / 0.98), 0.75));
    float lens = exp(-max(edge, 0) / 0.10) * (0.35 * life + e);
    float2 q = d * lerp(1, squeeze, saturate(e * 4)) - dir * push * 0.030 * life + flow * 0.010 * life + dir * lens * 0.09;
    float turn = spin * (0.10 * life + 5.0 * e) * exp(-r * 1.1), s, c;
    sincos(turn, s, c);
    q = float2(q.x * c - q.y * s, q.x * s + q.y * c);
    float3 col = screenAt(focus.xy + q / asp, (life * 1.5 + e * 16 + lens * 12) * accent.w);
    col = lerp(col, dot(col, float3(0.3, 0.59, 0.11)).xxx, 0.35 * life + 0.35 * e);
    col *= (1 - 0.22 * life) * (1 - 0.45 * e) * (1 - 0.35 * saturate(push) * life);
    float soft = lerp(0.42, 0.05, saturate(e * 1.6));
    col *= smoothstep(0, soft, edge);
    // A membrana: um fio na cor de destaque na borda, que só aparece quando a tela já se contrai.
    float w = 0.0035 + 0.004 * saturate(open);
    float line1 = exp(-pow((edge - w) / w, 2)) * smoothstep(0.12, 0.5, p) * (1 - smoothstep(0.72, 0.86, p));
    col = lerp(col, accent.rgb, line1 * 0.8);
    // A última gota.
    float drop = 0.011 * smoothstep(0.55, 0.78, p) * (1 - ease((p - 0.84) / 0.16));
    col = lerp(col, accent.rgb, smoothstep(drop, drop - 0.003, r) * step(0.0005, drop));
    return col;
}

float3 sleep(float2 uv) {
    float p = state.z, time = res.w;
    float open = p < 0.36 ? lerp(1.75, 0.26, ease(p / 0.36))
               : p < 0.56 ? lerp(0.26, 0.50, ease((p - 0.36) / 0.20)) : lerp(0.50, -0.16, ease((p - 0.56) / 0.40));
    float2 d = (uv - 0.5) * float2(res.z, 1);
    float x = d.x / (res.z * 0.62);
    float lid = open * (1 - x * x) + 0.018 * fbm(float2(d.x * 2.5, time * 0.4)) - abs(d.y);
    float shut = saturate(1 - open / 1.75);
    float2 q = uv + float2(0.004 * fbm(d * 2 + time * 0.3), -0.022 * ease(p));
    float3 col = screenAt(q, 24 * shut * shut * accent.w);
    col = lerp(col, dot(col, float3(0.3, 0.59, 0.11)).xxx, 0.4 * shut) * (1 - 0.55 * shut);
    return col * smoothstep(0, 0.05 + 0.13 * shut, lid);
}

float3 lock(float2 uv) {
    float p = state.z, time = res.w;
    float2 asp = float2(res.z, 1), d = (uv - focus.xy) * asp;
    float r = max(length(d), 1e-4);
    float n = fbm(d * 2.4 + time * 0.25);
    float k = ease((p * 1.75 - r * 0.72 - 0.16 * n) / 0.55);       // o fosco nasce no botão e se espalha
    float front = 4 * k * (1 - k);                                 // a frente da onda refrata mais
    float2 flow = float2(fbm(d * 3.2 + 5 + time * 0.2), fbm(d * 3.2 + 43 - time * 0.2));
    float3 col = screenAt(uv + (flow * 0.016 * k - d / r * 0.014 * front) / asp, 20 * k * accent.w);
    col = lerp(col, dot(col, float3(0.3, 0.59, 0.11)).xxx, 0.25 * k);
    return col * (1 - 0.40 * k) * (1 - 0.18 * front);
}

float4 vs(uint id : SV_VertexID) : SV_Position { return float4(id == 1 ? 3 : -1, id == 2 ? -3 : 1, 0, 1); }

float4 ps(float4 pos : SV_Position) : SV_Target {
    float2 uv = (pos.xy - focus.zw) / res.xy;
    int fx = (int)state.x;
    float3 col = fx == 3 ? sleep(uv) : fx == 4 ? lock(uv) : body(uv, fx == 2 ? 1.0 : 0.0);
    col = max(0, col + (hash(pos.xy) - 0.5) / 255 * step(0.004, dot(col, 1)));  // sem faixas nos degradês
    return float4(col, 1) * state.w;
}
)";

LRESULT CALLBACK PowerScreenProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:  // Só recebe o mouse depois da escolha: a seta some com a tela.
            SetCursor(nullptr);
            return TRUE;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

struct PowerScreen {
    struct Shaders {  // Compilados fora do laço (~100 ms), enquanto o cartão abre.
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
        ~Shaders() { CloseHandle(ready); }
    };
    struct Constants {
        float res[4], state[4], accent[4], focus[4];
    };
    HWND hwnd = nullptr;
    int w = 0, h = 0;
    bool shown = false, blocking = false;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> visual;
    ComPtr<IDCompositionSurface> surf;
    ComPtr<ID3D11Texture2D> mips;
    ComPtr<ID3D11ShaderResourceView> srv;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11Buffer> cb;
    std::shared_ptr<Shaders> shaders;

    void Open(HINSTANCE inst) {
        w = t.monRect.right - t.monRect.left;
        h = t.monRect.bottom - t.monRect.top;
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = PowerScreenProc;
        wc.hInstance = inst;
        wc.lpszClassName = L"LvPowerScreen";
        RegisterClassExW(&wc);
        hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                   WS_EX_NOREDIRECTIONBITMAP,
                               wc.lpszClassName, L"", WS_POPUP, t.monRect.left, t.monRect.top, w, h, nullptr, nullptr,
                               inst, nullptr);
        if (!hwnd) return;
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);  // A captura continua vendo a tela de verdade.
        SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
        SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
        BOOL off = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));

        D3D11_TEXTURE2D_DESC d{};
        d.Width = w;
        d.Height = h;
        d.ArraySize = 1;
        d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        d.SampleDesc.Count = 1;
        d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.ScissorEnable = TRUE;
        D3D11_BUFFER_DESC bd{sizeof(Constants), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER};
        if (FAILED(t.dcomp->CreateTargetForHwnd(hwnd, TRUE, &target)) || FAILED(t.dcomp->CreateVisual(&visual)) ||
            FAILED(t.dcomp->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &surf)) ||
            FAILED(visual->SetContent(surf.Get())) || FAILED(target->SetRoot(visual.Get())) ||
            FAILED(t.d3d->CreateTexture2D(&d, nullptr, &mips)) ||
            FAILED(t.d3d->CreateShaderResourceView(mips.Get(), nullptr, &srv)) ||
            FAILED(t.d3d->CreateSamplerState(&sd, &sampler)) || FAILED(t.d3d->CreateRasterizerState(&rd, &raster)) ||
            FAILED(t.d3d->CreateBuffer(&bd, nullptr, &cb))) {
            Log(L"tela: sem superfície, sem efeito");
            Close();
            return;
        }
        shaders = std::make_shared<Shaders>();
        Detached([job = shaders, device = t.d3d] {
            const double t0 = NowMs();
            using CompileFn = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*, LPCSTR,
                                               LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
            HMODULE dll = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            auto compile = dll ? reinterpret_cast<CompileFn>(GetProcAddress(dll, "D3DCompile")) : nullptr;
            auto build = [&](const char* entry, const char* profile) {
                ComPtr<ID3DBlob> code, errors;
                if (compile && FAILED(compile(kPowerShader, sizeof(kPowerShader) - 1, nullptr, nullptr, nullptr, entry,
                                              profile, 1u << 15 /* OPTIMIZATION_LEVEL3 */, 0, &code, &errors)))
                    Log(L"tela: shader falhou: %hs", errors ? static_cast<const char*>(errors->GetBufferPointer()) : "?");
                return code;
            };
            if (auto v = build("vs", "vs_5_0"))
                device->CreateVertexShader(v->GetBufferPointer(), v->GetBufferSize(), nullptr, &job->vs);
            if (auto p = build("ps", "ps_5_0"))
                device->CreatePixelShader(p->GetBufferPointer(), p->GetBufferSize(), nullptr, &job->ps);
            Log(L"tela: shader pronto em %.0f ms", NowMs() - t0);
            SetEvent(job->ready);
        });
    }

    bool Ready(DWORD wait = 0) const {
        return hwnd && shaders && t.capValid && t.last && WaitForSingleObject(shaders->ready, wait) == WAIT_OBJECT_0 &&
               shaders->vs && shaders->ps;
    }

    // Depois da escolha a tela não recebe mais cliques (nem mostra a seta).
    void Block() {
        if (!hwnd || blocking) return;
        blocking = true;
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & ~LONG_PTR(WS_EX_TRANSPARENT));
        SetCursor(nullptr);
    }

    // Um quadro. Sempre antes do BeginFrame do cartão, que faz o Commit dos dois.
    void Draw(int fx, float life, float progress, float alpha, double timeMs, D2D1_POINT_2F centre) {
        if (alpha <= 0.002f || !Ready()) {
            if (shown) ShowWindow(hwnd, SW_HIDE), shown = false;
            return;
        }
        t.alive = true;
        auto& c = t.ctx;
        c->CopySubresourceRegion(mips.Get(), 0, 0, 0, 0, t.last.Get(), 0, nullptr);
        c->GenerateMips(srv.Get());
        ComPtr<ID3D11Texture2D> out;
        POINT off{};
        if (FAILED(surf->BeginDraw(nullptr, IID_PPV_ARGS(&out), &off))) return;
        ComPtr<ID3D11RenderTargetView> rtv;
        if (SUCCEEDED(t.d3d->CreateRenderTargetView(out.Get(), nullptr, &rtv))) {
            // O roxo do tema (#5E0074) some no preto: clareado 25%, como o anel.
            const D2D1_COLOR_F a = Rgba(t.accent);
            auto up = [](float v) { return v + (1 - v) * 0.25f; };
            const Constants k{{float(w), float(h), float(w) / h, float(timeMs / 1000)},
                              {float(fx), life, progress, alpha},
                              {up(a.r), up(a.g), up(a.b), t.s},
                              {centre.x / w, centre.y / h, float(off.x), float(off.y)}};
            c->UpdateSubresource(cb.Get(), 0, nullptr, &k, 0, 0);
            const D3D11_VIEWPORT vp{float(off.x), float(off.y), float(w), float(h), 0, 1};
            const D3D11_RECT clip{off.x, off.y, off.x + w, off.y + h};
            c->OMSetRenderTargets(1, rtv.GetAddressOf(), nullptr);
            c->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
            c->RSSetState(raster.Get());
            c->RSSetViewports(1, &vp);
            c->RSSetScissorRects(1, &clip);
            c->IASetInputLayout(nullptr);
            c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            c->VSSetShader(shaders->vs.Get(), nullptr, 0);
            c->PSSetShader(shaders->ps.Get(), nullptr, 0);
            c->PSSetConstantBuffers(0, 1, cb.GetAddressOf());
            c->PSSetShaderResources(0, 1, srv.GetAddressOf());
            c->PSSetSamplers(0, 1, sampler.GetAddressOf());
            c->Draw(3, 0);
            ID3D11ShaderResourceView* none = nullptr;
            c->PSSetShaderResources(0, 1, &none);
            c->OMSetRenderTargets(0, nullptr, nullptr);
            if (!g_snaps.empty() && t.now - g_snapT0 >= g_snaps.front()) {  // Testes: a foto do monitor inteiro.
                wchar_t temp[MAX_PATH];
                GetTempPathW(MAX_PATH, temp);
                SaveTexture(std::wstring(temp) + L"lv-tela-" + std::to_wstring(int(g_snaps.front())) + L".png", out.Get(),
                            off, w, h);
            }
        }
        surf->EndDraw();
        if (!shown) {
            shown = true;
            SetWindowPos(hwnd, t.hwnd, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
    }

    void Close() {
        if (hwnd) DestroyWindow(hwnd);
        *this = PowerScreen{};
    }
};
