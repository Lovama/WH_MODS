// lv: a foto certa de um monitor em HDR. A captura do Windows em 8 bits corta tudo o que passa do branco comum: um jogo com
// Auto HDR ou um vídeo HDR sai estourado e esbranquiçado (P-045). Aqui a tela é pedida em ponto flutuante (scRGB) e convertida
// na GPU: o que cabe no SDR sai idêntico, bit a bit; o que passa é comprimido pelo canal mais forte, que segura a cor.
//   LvHdrMonitor(monitor, &white)   o monitor está em HDR? `white`: o branco comum em scRGB (1 = 80 nits)
//   LvHdrMap::Run(...)              um quadro em ponto flutuante → uma textura BGRA8 (com `ease`, o pico anda devagar: gravação)
//   LvHdrShot(...)                  uma foto só do monitor, já convertida (~30 ms); falso: use a de 8 bits
// Precisa de: lv-vidro (interfaces da captura) antes, e -ld3dcompiler nas opções do mod.
#include <d3dcompiler.h>
#include <dxgi1_6.h>

inline bool LvHdrMonitor(HMONITOR monitor, float* white) {
    *white = 1;
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return false;
    ComPtr<IDXGIFactory1> factory;  // Uma nova a cada vez: ela guarda o que viu ao nascer.
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) return false;
    bool hdr = false;
    ComPtr<IDXGIAdapter1> adapter;
    for (UINT i = 0; !hdr && factory->EnumAdapters1(i, adapter.ReleaseAndGetAddressOf()) == S_OK; i++) {
        ComPtr<IDXGIOutput> output;
        for (UINT j = 0; adapter->EnumOutputs(j, output.ReleaseAndGetAddressOf()) == S_OK; j++) {
            ComPtr<IDXGIOutput6> output6;
            DXGI_OUTPUT_DESC1 desc{};
            if (FAILED(output.As(&output6)) || FAILED(output6->GetDesc1(&desc)) || desc.Monitor != monitor) continue;
            hdr = desc.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020;
        }
    }
    if (!hdr) return false;
    UINT32 paths = 0, modes = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &paths, &modes) != ERROR_SUCCESS) return false;
    std::vector<DISPLAYCONFIG_PATH_INFO> path(paths);
    std::vector<DISPLAYCONFIG_MODE_INFO> mode(modes);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &paths, path.data(), &modes, mode.data(), nullptr) != ERROR_SUCCESS) return false;
    for (UINT32 i = 0; i < paths; i++) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME, sizeof(source), path[i].sourceInfo.adapterId, path[i].sourceInfo.id};
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS || wcscmp(source.viewGdiDeviceName, info.szDevice)) continue;
        DISPLAYCONFIG_SDR_WHITE_LEVEL level{};
        level.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL, sizeof(level), path[i].targetInfo.adapterId, path[i].targetInfo.id};
        if (DisplayConfigGetDeviceInfo(&level.header) != ERROR_SUCCESS || !level.SDRWhiteLevel) return false;
        *white = level.SDRWhiteLevel / 1000.0f;
        return true;
    }
    return false;
}

struct LvHdrMap {
    ComPtr<ID3D11ComputeShader> peak, settle;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> pixel;
    ComPtr<ID3D11Buffer> constants, state;
    ComPtr<ID3D11UnorderedAccessView> stateWrite;
    ComPtr<ID3D11ShaderResourceView> stateRead;
    bool first = true;

    bool Make(ID3D11Device* device) {
        static const char kCode[] = R"(
cbuffer C : register(b0) { uint2 at; uint2 size; float scale; float ease; uint2 from; };
Texture2D<float4> shot : register(t0);
ByteAddressBuffer seen : register(t1);
RWByteAddressBuffer state : register(u0);
groupshared uint strongest;
[numthreads(16, 16, 1)] void peak(uint3 id : SV_DispatchThreadID, uint index : SV_GroupIndex) {
    if (index == 0) strongest = 0;
    GroupMemoryBarrierWithGroupSync();
    if (all(id.xy < size)) {
        float3 c = shot.Load(int3(at + id.xy, 0)).rgb;
        InterlockedMax(strongest, asuint(min(max(max(c.r, max(c.g, c.b)) * scale, 0), 100)));
    }
    GroupMemoryBarrierWithGroupSync();
    if (index == 0) state.InterlockedMax(0, strongest);
}
[numthreads(1, 1, 1)] void settle() {
    float now = max(asfloat(state.Load(0)), 1), before = max(asfloat(state.Load(4)), 1);
    state.Store(4, asuint(lerp(before, now, ease)));
    state.Store(0, 0);
}
float4 vertex(uint id : SV_VertexID) : SV_Position { return float4(id == 2 ? 3 : -1, id == 1 ? 3 : -1, 0, 1); }
float4 pixel(float4 p : SV_Position) : SV_Target {
    float3 c = max(shot.Load(int3(from + uint2(p.xy), 0)).rgb * scale, 0);
    float top = max(asfloat(seen.Load(4)), 1), strong = max(c.r, max(c.g, c.b));
    const float knee = 0.6;
    if (top > 1.004 && strong > knee) {  // 1,004: o arredondamento de uma tela comum não conta.
        float a = min((strong - knee) / (1 - knee), (top - knee) / (1 - knee)), whole = (top - knee) / (1 - knee);
        c *= (knee + (1 - knee) * a * (1 + a / (whole * whole)) / (1 + a)) / strong;
    }
    c = saturate(c);
    return float4(c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1 / 2.4) - 0.055, 1);
})";
        auto compile = [&](const char* entry, const char* target, ComPtr<ID3DBlob>& out) {
            return SUCCEEDED(D3DCompile(kCode, sizeof(kCode) - 1, nullptr, nullptr, nullptr, entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &out,
                                        nullptr));
        };
        // Compilados uma vez por processo (~50 ms).
        [[clang::no_destroy]] static ComPtr<ID3DBlob> a, b, c, d;
        static std::mutex once;
        {
            std::lock_guard lock(once);
            if (!d && (!compile("peak", "cs_5_0", a) || !compile("settle", "cs_5_0", b) || !compile("vertex", "vs_5_0", c) ||
                       !compile("pixel", "ps_5_0", d))) {
                return false;
            }
        }
        D3D11_BUFFER_DESC cb{32, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_BUFFER_DESC raw{16, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE, 0,
                              D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0};
        const UINT zeros[4]{};
        D3D11_SUBRESOURCE_DATA zero{zeros, 0, 0};
        D3D11_UNORDERED_ACCESS_VIEW_DESC write{};
        write.Format = DXGI_FORMAT_R32_TYPELESS;
        write.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        write.Buffer = {0, 4, D3D11_BUFFER_UAV_FLAG_RAW};
        D3D11_SHADER_RESOURCE_VIEW_DESC read{};
        read.Format = DXGI_FORMAT_R32_TYPELESS;
        read.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
        read.BufferEx = {0, 4, D3D11_BUFFEREX_SRV_FLAG_RAW};
        first = true;
        return SUCCEEDED(device->CreateComputeShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &peak)) &&
               SUCCEEDED(device->CreateComputeShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &settle)) &&
               SUCCEEDED(device->CreateVertexShader(c->GetBufferPointer(), c->GetBufferSize(), nullptr, &vertex)) &&
               SUCCEEDED(device->CreatePixelShader(d->GetBufferPointer(), d->GetBufferSize(), nullptr, &pixel)) &&
               SUCCEEDED(device->CreateBuffer(&cb, nullptr, &constants)) && SUCCEEDED(device->CreateBuffer(&raw, &zero, &state)) &&
               SUCCEEDED(device->CreateUnorderedAccessView(state.Get(), &write, &stateWrite)) &&
               SUCCEEDED(device->CreateShaderResourceView(state.Get(), &read, &stateRead));
    }

    // `area`: o pedaço de `source` (ponto flutuante) que enche `out` (BGRA8, alvo de desenho, do tamanho da área). `focus`: de onde
    // sai o pico.
    bool Run(ID3D11Device* device, ID3D11DeviceContext* ctx, ID3D11Texture2D* source, RECT area, RECT focus, ID3D11Texture2D* out,
             float white, float ease = 1) {
        ComPtr<ID3D11ShaderResourceView> view;
        ComPtr<ID3D11RenderTargetView> target;
        if (!pixel || FAILED(device->CreateShaderResourceView(source, nullptr, &view)) ||
            FAILED(device->CreateRenderTargetView(out, nullptr, &target))) {
            return false;
        }
        const UINT w = area.right - area.left, h = area.bottom - area.top;
        struct {
            UINT at[2], size[2];
            float scale, ease;
            UINT from[2];
        } c{{UINT(focus.left), UINT(focus.top)}, {UINT(focus.right - focus.left), UINT(focus.bottom - focus.top)}, 1 / white,
            first ? 1 : ease, {UINT(area.left), UINT(area.top)}};
        first = false;
        ctx->UpdateSubresource(constants.Get(), 0, nullptr, &c, 0, 0);
        ID3D11ShaderResourceView* views[] = {view.Get(), nullptr};
        ID3D11UnorderedAccessView* noWrite = nullptr;
        ctx->CSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->CSSetShaderResources(0, 2, views);
        ctx->CSSetUnorderedAccessViews(0, 1, stateWrite.GetAddressOf(), nullptr);
        ctx->CSSetShader(peak.Get(), nullptr, 0);
        ctx->Dispatch((c.size[0] + 15) / 16, (c.size[1] + 15) / 16, 1);
        ctx->CSSetShader(settle.Get(), nullptr, 0);
        ctx->Dispatch(1, 1, 1);
        ctx->CSSetUnorderedAccessViews(0, 1, &noWrite, nullptr);
        ID3D11ShaderResourceView* none[2]{};
        ctx->CSSetShaderResources(0, 2, none);
        views[1] = stateRead.Get();
        const D3D11_VIEWPORT port{0, 0, float(w), float(h), 0, 1};
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->RSSetState(nullptr);
        ctx->RSSetViewports(1, &port);
        ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ctx->OMSetDepthStencilState(nullptr, 0);
        ctx->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        ctx->VSSetShader(vertex.Get(), nullptr, 0);
        ctx->GSSetShader(nullptr, nullptr, 0);
        ctx->PSSetShader(pixel.Get(), nullptr, 0);
        ctx->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->PSSetShaderResources(0, 2, views);
        ctx->Draw(3, 0);
        ctx->PSSetShaderResources(0, 2, none);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
        return true;
    }
};

// Uma foto do pedaço `area` do monitor (em pixels dele), convertida: BGRA, de cima para baixo. Num aparelho D3D só dela, para nunca
// esperar pelo vidro. O pico é o de `focus`, o que interessa: um vídeo HDR no canto não escurece o recorte de um texto.
inline bool LvHdrShot(HMONITOR monitor, float white, RECT area, RECT focus, std::vector<BYTE>& pixels) {
    try {
        ComPtr<ID3D11Device> device;
        ComPtr<ID3D11DeviceContext> ctx;
        const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, &level, 1,
                                               D3D11_SDK_VERSION, &device, nullptr, &ctx));
        LvHdrMap map;
        if (!map.Make(device.Get())) return false;
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(device.As(&dxgi));
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        auto pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            inspectable.as<direct3d11::IDirect3DDevice>(), directx::DirectXPixelFormat::R16G16B16A16Float, 1, item.Size());
        auto session = pool.CreateCaptureSession(item);
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        winrt::handle arrived{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
        const HANDLE wake = arrived.get();
        auto token = pool.FrameArrived([wake](auto&&, auto&&) { SetEvent(wake); });
        session.StartCapture();
        bool ok = false;
        if (WaitForSingleObject(wake, 400) == WAIT_OBJECT_0) {
            if (auto frame = pool.TryGetNextFrame()) {
                winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
                winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(frame.Surface()))
                                         ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void()));
                ComPtr<ID3D11Texture2D> source, out, staging;
                winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(source.GetAddressOf())));
                D3D11_TEXTURE2D_DESC desc{};
                source->GetDesc(&desc);
                const UINT w = area.right - area.left, h = area.bottom - area.top;
                D3D11_TEXTURE2D_DESC to{};
                to.Width = w;
                to.Height = h;
                to.MipLevels = to.ArraySize = 1;
                to.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                to.SampleDesc.Count = 1;
                to.BindFlags = D3D11_BIND_RENDER_TARGET;
                if (area.left >= 0 && area.top >= 0 && area.right <= LONG(desc.Width) && area.bottom <= LONG(desc.Height)) {
                    winrt::check_hresult(device->CreateTexture2D(&to, nullptr, &out));
                    to.BindFlags = 0;
                    to.Usage = D3D11_USAGE_STAGING;
                    to.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                    winrt::check_hresult(device->CreateTexture2D(&to, nullptr, &staging));
                    D3D11_MAPPED_SUBRESOURCE m{};
                    if (map.Run(device.Get(), ctx.Get(), source.Get(), area, focus, out.Get(), white)) {
                        ctx->CopyResource(staging.Get(), out.Get());
                        if (SUCCEEDED(ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &m))) {
                            pixels.resize(size_t(w) * h * 4);
                            for (UINT y = 0; y < h; y++) {
                                memcpy(pixels.data() + size_t(y) * w * 4, static_cast<BYTE*>(m.pData) + size_t(y) * m.RowPitch, size_t(w) * 4);
                            }
                            ctx->Unmap(staging.Get(), 0);
                            ok = true;
                        }
                    }
                }
                frame.Close();
            }
        }
        try { pool.FrameArrived(token); } catch (...) {}
        try { session.Close(); } catch (...) {}
        try { pool.Close(); } catch (...) {}
        return ok;
    } catch (...) {
        return false;
    }
}
