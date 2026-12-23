// lv-fundo: papel de parede animado atrás dos ícones da área de trabalho, num processo à parte do Explorer.
// Uma foto (a Via Láctea do dono) quase parada: as estrelas cintilam e o núcleo respira, devagar e só
// tirando luz (nada fica mais claro que a foto; o preto fica 0). (O prisma de vidro da primeira versão está em fundo/prisma/.)
//
//   lv-fundo.exe                      roda (uma cópia só; o mod "Fundo animado (lv)" liga e desliga)
//   lv-fundo.exe --sair               fecha a cópia que está rodando
//   lv-fundo.exe --foto <png> [--tempo s] [--tamanho LxA]         um quadro num PNG, sem janela
//                                                                 (--tempo negativo: a foto sem efeitos)
//   lv-fundo.exe --preparar           só compila os shaders para o cache (o build-fundo.sh chama)
//   lv-fundo.exe --medir [--tamanho LxA]                          tempo de GPU por quadro, sem janela
//   lv-fundo.exe --visivel            diz quais janelas cobrem a área de trabalho agora
//
// Ritmo (fundo/MEDIDAS.md): num processo sem o primeiro plano, tudo que passa pelo driver da NVIDIA fica em
// 30 quadros/s, e o WARP não. Então o quadro é desenhado na NVIDIA, copiado pela memória
// (3 texturas de leitura, 2 quadros de atraso) e entregue pela swap chain do WARP, presa ao vsync (180 Hz).
// Movimento pelo tempo do quadro. Sem primeiro plano nunca; sem SetTimer; o laço sempre espera.
//
// Janela: filha do Progman, logo abaixo do SHELLDLL_DefView (Windows 11 24H2+, em que o WorkerW do papel de
// parede é filho do Progman). No arranjo antigo, filha do WorkerW do papel de parede.
// Pausa quando a área de trabalho não aparece (janelas cobrindo quase tudo, tela apagada, sessão travada).
// Configurações: HKCU\Software\Lovama\Fundo (o mod grava) + a mensagem registrada "LvFundoChanged".
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <dwmapi.h>
#include <dxgi1_3.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <wtsapi32.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace {

// ---------------------------------------------------------------------------------------------- log

wchar_t g_logPath[MAX_PATH];

void Log(const wchar_t* fmt, ...) {
    wchar_t text[1024];
    va_list a;
    va_start(a, fmt);
    int n = vswprintf(text, 1000, fmt, a);
    va_end(a);
    if (n < 0) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t line[1100];
    n = swprintf(line, 1100, L"%04u-%02u-%02u %02u:%02u:%02u.%03u %ls\r\n", t.wYear, t.wMonth, t.wDay, t.wHour,
                 t.wMinute, t.wSecond, t.wMilliseconds, text);
    if (GetConsoleWindow()) fwprintf(stdout, L"%ls", line);
    if (!g_logPath[0]) return;
    HANDLE f = CreateFileW(g_logPath, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0,
                           nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    char utf8[3300];
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, line, n, utf8, sizeof(utf8), nullptr, nullptr);
    DWORD w;
    if (bytes > 0) WriteFile(f, utf8, bytes, &w, nullptr);
    CloseHandle(f);
}

// Uma falha que para o fundo também vai para o lv-erros.log (o tools/saude.py mostra).
void Fail(const wchar_t* what, int line, HRESULT hr) {
    Log(L"ERRO: %ls (linha %d): 0x%08lX", what, line, static_cast<unsigned long>(hr));
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-erros.log", path, MAX_PATH)) return;
    HANDLE f = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0,
                           nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t text[400];
    const int n = swprintf(text, 400, L"%04u-%02u-%02u %02u:%02u:%02u lv-fundo %ls linha %d 0x%08lX\r\n", t.wYear,
                           t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, what, line,
                           static_cast<unsigned long>(hr));
    char utf8[1200];
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr);
    DWORD w;
    if (bytes > 0) WriteFile(f, utf8, bytes, &w, nullptr);
    CloseHandle(f);
}

double NowMs() {
    static const LARGE_INTEGER f = [] {
        LARGE_INTEGER x;
        QueryPerformanceFrequency(&x);
        return x;
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return c.QuadPart * 1000.0 / f.QuadPart;
}

}  // namespace

// O medidor padrão dos mods (shared/lv-quadros.h) grava no %LOCALAPPDATA%\lv-quadros.log.
#define WH_MOD_ID L"lv-fundo"
#define Wh_Log(...) Log(__VA_ARGS__)
#include "../shared/lv-quadros.h"

namespace {

constexpr double kPi = 3.14159265358979323846;

// --------------------------------------------------------------------------------------- configurações

// Em %/100 (100 = 1), menos breathSeconds (segundos de uma respiração do núcleo).
struct Params {
    float twinkle, breath, breathSeconds, drift, waves, speed;
    bool marker;  // "Marcador" = 1: o número do quadro embaixo no meio (só o tools/test/fundo.py liga)
};

Params ReadParams(std::wstring* image) {
    DWORD twinkle = 100, breath = 100, breathSeconds = 12, drift = 100, waves = 100, speed = 100, marker = 0;
    if (image) image->clear();
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Lovama\\Fundo", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        auto get = [&](const wchar_t* name, DWORD& v) {
            DWORD x, size = sizeof(x), type = 0;
            if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&x), &size) == ERROR_SUCCESS &&
                type == REG_DWORD)
                v = x;
        };
        get(L"Twinkle", twinkle);
        get(L"Breath", breath);
        get(L"BreathSeconds", breathSeconds);
        get(L"Drift", drift);
        get(L"Waves", waves);
        get(L"Speed", speed);
        get(L"Marcador", marker);
        wchar_t path[MAX_PATH * 2] = {};
        DWORD size = sizeof(path) - sizeof(wchar_t), type = 0;
        if (image && RegQueryValueExW(key, L"Image", nullptr, &type, reinterpret_cast<BYTE*>(path), &size) ==
                         ERROR_SUCCESS &&
            (type == REG_SZ || type == REG_EXPAND_SZ)) {
            wchar_t full[MAX_PATH * 2];
            if (ExpandEnvironmentStringsW(path, full, MAX_PATH * 2)) *image = full;
        }
        RegCloseKey(key);
    }
    auto pct = [](DWORD v, DWORD most = 300) { return std::min<DWORD>(v, most) / 100.0f; };
    return {pct(twinkle), pct(breath), float(std::clamp<DWORD>(breathSeconds, 2, 600)), pct(drift), pct(waves),
            pct(speed, 1000), marker != 0};
}

constexpr double kWrapSeconds = 20000;

// Devagar-rápido-devagar (cúbico), sem passar do ponto.
float EaseInOutCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t < 0.5f ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3.0f) / 2;
}

Params Mix(const Params& a, const Params& b, float k) {
    auto m = [k](float x, float y) { return x + (y - x) * k; };
    return {m(a.twinkle, b.twinkle), m(a.breath, b.breath), m(a.breathSeconds, b.breathSeconds), m(a.drift, b.drift),
            m(a.waves, b.waves), m(a.speed, b.speed), b.marker};
}

// Uma mudança nas configurações chega em 600 ms, devagar-rápido-devagar. A imagem troca na hora.
struct Settings {
    Params from{}, to{};
    std::wstring image;
    double t0 = -1e9;
    static constexpr double kMs = 600;
    void Load(double now, bool animate) {
        const Params next = ReadParams(&image);
        from = animate ? At(now) : next;
        to = next;
        t0 = animate ? now : -1e9;
    }
    Params At(double now) const {
        return Mix(from, to, EaseInOutCubic(static_cast<float>((now - t0) / kMs)));
    }
};


// ---------------------------------------------------------------------------------------- shaders

const char kHlsl[] = R"HLSL(
cbuffer Frame : register(b0) {
    float2 sceneOrigin; float2 sceneSize;
    float2 fullSize; float time; float frameNo;
    float4 fit;                         // uv da foto = px * fit.xy + fit.zw (cobre a tela, centrada)
    float imgLod; float twinkle; float breath; float marker;
    float fadeIn; float breathK; float waves; float breathPhase;
};
cbuffer PassParams : register(b2) { float2 srcTexel; float2 dstSize; float karis; float3 pad2; };
Texture2D T0 : register(t0);
SamplerState Lin : register(s0);

float4 vs(uint id : SV_VertexID) : SV_Position {
    float2 p = float2((id << 1) & 2, id & 2);
    return float4(p * float2(2, -2) + float2(-1, 1), 0, 1);
}

float Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float Hash3(float3 p) {
    p = frac(p * 0.3183099 + 0.1);
    p *= 17.0;
    return frac(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float Noise(float3 x) {
    float3 i = floor(x), f = frac(x);
    f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(lerp(Hash3(i), Hash3(i + float3(1, 0, 0)), f.x),
                     lerp(Hash3(i + float3(0, 1, 0)), Hash3(i + float3(1, 1, 0)), f.x), f.y),
                lerp(lerp(Hash3(i + float3(0, 0, 1)), Hash3(i + float3(1, 0, 1)), f.x),
                     lerp(Hash3(i + float3(0, 1, 1)), Hash3(i + float3(1, 1, 1)), f.x), f.y), f.z);
}
float2 PhotoUV(float2 px) { return px * fit.xy + fit.zw; }

float3 ToSrgb(float3 c) { return c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1.0 / 2.4) - 0.055; }

// Um passo só por quadro, direto da foto (com os mipmaps feitos uma vez ao abrir): a deriva não custa
// nada a mais. Sem tonemap, sem brilho em volta, sem pontilhado (o preto fica 0, como no OLED).
float4 psScene(float4 pos : SV_Position) : SV_Target {
    float2 px = pos.xy, uv = PhotoUV(px);
    // A foto no tamanho da tela: 4 amostras num mip abaixo (4K numa tela 1080p: o mip 0 inteiro, filtrado).
    float lod = max(imgLod - 1.0, 0.0);
    float3 c = 0;
    [unroll] for (int i = 0; i < 4; i++) {
        float2 o = float2((i & 1) ? 0.25 : -0.25, (i & 2) ? 0.25 : -0.25);
        c += T0.SampleLevel(Lin, PhotoUV(px + o), lod).rgb;
    }
    c *= 0.25;
    float3 local = T0.SampleLevel(Lin, uv, imgLod + 3.0).rgb;  // a vizinhança (para achar as estrelas)
    float L = Luma(T0.SampleLevel(Lin, uv, imgLod + 6.0).rgb);  // onde a galáxia é clara
    float3 photo = c;
    float2 q = (px - sceneOrigin) / sceneSize.y;
    float2 mid = sceneSize / sceneSize.y * 0.5;
    // O núcleo respira (o único que clareia, a pedido do dono): até +15% onde a galáxia é clara, num ciclo
    // de "segundos da respiração". A luz sai do centro e corre pela faixa até as pontas (meia volta de atraso
    // na borda), devagar-rápido-devagar. O preto fica 0.
    float core = smoothstep(0.015, 0.09, L);
    float wave = 0.5 - 0.5 * cos(6.2831853 * (breathPhase - abs(q.x - mid.x) * 0.55));
    c *= 1.0 + breathK * wave * core;
    // A galáxia se mexe: só escurece, e só onde ela está. A foto fica parada (nada de balançar a tela).
    float galaxy = saturate(L * 12.0) * waves * fadeIn;
    // 1. Nuvens de sombra: manchas grandes, tortas por outro ruído, passando pela faixa.
    float bend = Noise(float3(q * 2.2 + 11.0, time * 0.05)) - 0.5;
    float w = Noise(float3(q.x * 2.0 - time * 0.036 + bend * 1.1, q.y * 4.0 + bend * 1.6, time * 0.045)) * 0.65 +
              Noise(float3(q.x * 4.2 - time * 0.065, q.y * 8.0 + bend * 2.4, time * 0.07 + 5.0)) * 0.35;
    c *= 1.0 - min(galaxy * 0.60, 0.80) * smoothstep(0.38, 0.66, w);
    // 2. O gás ondula: a claridade da vizinhança, lida uns pixels ao lado num campo que muda devagar, faz as
    // faixas de poeira avançarem e recuarem. As estrelas não saem do lugar.
    float2 flow = float2(Noise(float3(q * 5.0, time * 0.13)), Noise(float3(q * 5.0 + 31.0, time * 0.13 + 7.0))) - 0.5;
    float moved = Luma(T0.SampleLevel(Lin, PhotoUV(px + flow * sceneSize.y * 0.075), imgLod + 3.0).rgb);
    c *= 1.0 - min(galaxy, 1.0) * (1.0 - clamp((moved + 0.004) / (Luma(local) + 0.004), 0.45, 1.0));
    // Estrelas cintilando: a parte que passa da vizinhança perde até 75% e volta, com um ruído lento
    // (cada estrela no seu ritmo; nunca pisca). Só escurece.
    float star = saturate((Luma(photo) - Luma(local) * 1.1 - 0.004) * 14.0);
    float3 starPart = min(max(photo - local, 0) * star, c);
    float n = smoothstep(0.30, 0.72, Noise(float3(px * 0.11, time * 0.26)));
    c -= starPart * n * min(twinkle * 0.75, 1.0) * fadeIn;
    // Só para medir (marcador): o número do quadro (mod 256) em 8 quadrados de 10 px, preto ou branco,
    // embaixo no meio. Binário: não depende da curva de cor entre o quadro e a gravação.
    float2 mq = px - (sceneOrigin + float2(sceneSize.x * 0.5 - 40.0, sceneSize.y - 95.0));
    if (marker > 0.5 && mq.x >= 0 && mq.x < 80.0 && mq.y >= 0 && mq.y < 10.0) {
        float bit = fmod(floor(fmod(frameNo, 256.0) / exp2(7.0 - floor(mq.x / 10.0))), 2.0);
        return float4(bit.xxx, 1);
    }
    return float4(ToSrgb(saturate(c)), 1);
}
)HLSL";

struct FrameCb {
    float sceneOrigin[2], sceneSize[2];
    float fullSize[2], time, frameNo;
    float fit[4];
    float imgLod, twinkle, breath, marker;
    float fadeIn, breathK, waves, breathPhase;
};
struct PassCb {
    float srcTexel[2], dstSize[2];
    float karis, pad[3];
};
static_assert(sizeof(FrameCb) % 16 == 0 && sizeof(PassCb) % 16 == 0);


// ------------------------------------------------------------------------------------------- a GPU

struct Tex {
    ComPtr<ID3D11Texture2D> tex;
    ComPtr<ID3D11RenderTargetView> rtv;
    ComPtr<ID3D11ShaderResourceView> srv;
    int w = 0, h = 0;
};

struct Gpu {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> psScene;
    ComPtr<ID3D11Buffer> cbFrame, cbPass;
    ComPtr<ID3D11SamplerState> lin;
    ComPtr<ID3D11BlendState> add;
    Tex photo;  // a imagem como veio (sRGB, com mipmaps feitos uma vez)
    Tex out;
    ComPtr<ID3D11Texture2D> staging[3];
    ComPtr<ID3D11Query> stamp[8];  // só no --medir: o tempo de cada passo
    int w = 0, h = 0;
    UINT64 frame = 0;
};

HRESULT MakeTex(Gpu& g, Tex& t, int w, int h, DXGI_FORMAT fmt, UINT mips = 1) {
    t = Tex{};
    D3D11_TEXTURE2D_DESC d{};
    d.Width = std::max(1, w);
    d.Height = std::max(1, h);
    d.MipLevels = mips;
    d.ArraySize = 1;
    if (mips != 1) d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    d.Format = fmt;
    d.SampleDesc.Count = 1;
    d.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    HRESULT hr = g.dev->CreateTexture2D(&d, nullptr, &t.tex);
    if (SUCCEEDED(hr)) hr = g.dev->CreateRenderTargetView(t.tex.Get(), nullptr, &t.rtv);
    if (SUCCEEDED(hr)) hr = g.dev->CreateShaderResourceView(t.tex.Get(), nullptr, &t.srv);
    t.w = int(d.Width);
    t.h = int(d.Height);
    return hr;
}

HRESULT GpuInit(Gpu& g) {
    g = Gpu{};
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, levels, 2, D3D11_SDK_VERSION,
                                   &g.dev, nullptr, &g.ctx);
    if (FAILED(hr)) return hr;
    using CompileFn = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*, LPCSTR,
                                       LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
    HMODULE dc = LoadLibraryW(L"d3dcompiler_47.dll");
    auto compile = dc ? reinterpret_cast<CompileFn>(GetProcAddress(dc, "D3DCompile")) : nullptr;
    if (!compile) return HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
    // Os shaders compilados ficam em cache\<entrada>-<hash do código>.cso, ao lado do exe: o programa liga
    // sem esperar o compilador. Código novo, hash novo: compila uma vez (o build-fundo.sh já faz isso com
    // --preparar).
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring dir(exe);
    dir = dir.substr(0, dir.find_last_of(L'\\')) + L"\\cache";
    CreateDirectoryW(dir.c_str(), nullptr);
    auto build = [&](const char* entry, const char* target, std::vector<char>& code) -> HRESULT {
        UINT64 h = 1469598103934665603ull;
        auto mix = [&h](const char* p, size_t n) {
            for (size_t i = 0; i < n; i++) h = (h ^ static_cast<unsigned char>(p[i])) * 1099511628211ull;
        };
        mix(kHlsl, sizeof(kHlsl) - 1);
        mix(entry, strlen(entry));
        mix(target, strlen(target));
        wchar_t name[64];
        swprintf(name, 64, L"\\%hs-%016llx.cso", entry, static_cast<unsigned long long>(h));
        const std::wstring path = dir + name;
        code.clear();
        HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            LARGE_INTEGER size{};
            DWORD got = 0;
            if (GetFileSizeEx(f, &size) && size.QuadPart > 0 && size.QuadPart < (16 << 20)) {
                code.resize(size_t(size.QuadPart));
                if (!ReadFile(f, code.data(), DWORD(code.size()), &got, nullptr) || got != code.size()) code.clear();
            }
            CloseHandle(f);
            if (!code.empty()) return S_OK;
        }
        ComPtr<ID3DBlob> blob, err;
        HRESULT r = compile(kHlsl, sizeof(kHlsl) - 1, "lv-fundo", nullptr, nullptr, entry, target,
                            D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &blob, &err);
        if (FAILED(r)) {
            if (err) {
                std::string msg(static_cast<const char*>(err->GetBufferPointer()), err->GetBufferSize());
                Log(L"shader %hs: %hs", entry, msg.c_str());
            }
            return r;
        }
        const char* p = static_cast<const char*>(blob->GetBufferPointer());
        code.assign(p, p + blob->GetBufferSize());
        // Grava numa cópia temporária e troca: outra cópia do programa nunca lê um arquivo pela metade.
        const std::wstring tmp = path + L".tmp" + std::to_wstring(GetCurrentProcessId());
        f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            DWORD put = 0;
            const bool ok = WriteFile(f, code.data(), DWORD(code.size()), &put, nullptr) && put == code.size();
            CloseHandle(f);
            if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) DeleteFileW(tmp.c_str());
        }
        return S_OK;
    };
    std::vector<char> blob;
    if (FAILED(hr = build("vs", "vs_5_0", blob))) return hr;
    if (FAILED(hr = g.dev->CreateVertexShader(blob.data(), blob.size(), nullptr, &g.vs))) return hr;
    struct {
        const char* name;
        ComPtr<ID3D11PixelShader>* ps;
    } list[] = {{"psScene", &g.psScene}};
    for (auto& e : list) {
        if (FAILED(hr = build(e.name, "ps_5_0", blob))) return hr;
        if (FAILED(hr = g.dev->CreatePixelShader(blob.data(), blob.size(), nullptr, &*e.ps))) return hr;
    }
    auto cb = [&](UINT size, ComPtr<ID3D11Buffer>& b) {
        D3D11_BUFFER_DESC d{size, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER};
        return g.dev->CreateBuffer(&d, nullptr, &b);
    };
    if (FAILED(hr = cb(sizeof(FrameCb), g.cbFrame)) || FAILED(hr = cb(sizeof(PassCb), g.cbPass))) return hr;
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_ANISOTROPIC;
    sd.MaxAnisotropy = 16;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(hr = g.dev->CreateSamplerState(&sd, &g.lin))) return hr;
    D3D11_BLEND_DESC bd{};
    bd.RenderTarget[0].BlendEnable = TRUE;
    bd.RenderTarget[0].SrcBlend = bd.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    bd.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    bd.RenderTarget[0].SrcBlendAlpha = bd.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
    bd.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    return g.dev->CreateBlendState(&bd, &g.add);
}

// A imagem (JPG, PNG, …) pelo WIC, para uma textura sRGB com todos os mipmaps (feitos na GPU). Sem caminho, ou
// se ela não abrir: o papel de parede do Windows.
HRESULT LoadPhoto(Gpu& g, const std::wstring& wanted) {
    std::wstring path = wanted;
    if (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        if (!path.empty()) Log(L"imagem não encontrada: %ls (uso o papel de parede do Windows)", path.c_str());
        wchar_t wall[MAX_PATH] = {};
        SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, wall, 0);
        path = wall;
    }
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICBitmapDecoder> dec;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> conv;
    ComPtr<IWICBitmapScaler> scaler;
    UINT w = 0, h = 0;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
    if (SUCCEEDED(hr)) hr = path.empty() ? E_INVALIDARG : wic->CreateDecoderFromFilename(path.c_str(), nullptr,
                                                            GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec);
    if (SUCCEEDED(hr)) hr = dec->GetFrame(0, &frame);
    if (SUCCEEDED(hr)) hr = wic->CreateFormatConverter(&conv);
    if (SUCCEEDED(hr)) hr = conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone,
                                             nullptr, 0, WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) hr = conv->GetSize(&w, &h);
    IWICBitmapSource* src = conv.Get();
    if (SUCCEEDED(hr) && (w > 8192 || h > 8192)) {  // maior que isso não ganha nada numa tela
        const double k = 8192.0 / std::max(w, h);
        w = std::max(1u, UINT(w * k));
        h = std::max(1u, UINT(h * k));
        hr = wic->CreateBitmapScaler(&scaler);
        if (SUCCEEDED(hr)) hr = scaler->Initialize(conv.Get(), w, h, WICBitmapInterpolationModeFant);
        src = scaler.Get();
    }
    std::vector<BYTE> px;
    if (SUCCEEDED(hr) && w && h) {
        px.resize(size_t(w) * h * 4);
        hr = src->CopyPixels(nullptr, w * 4, UINT(px.size()), px.data());
    }
    if (FAILED(hr) || px.empty()) {
        Log(L"não abri a imagem %ls: 0x%08lX (fica preto)", path.c_str(), static_cast<unsigned long>(hr));
        w = h = 1;
        px.assign(4, 0);
        px[3] = 255;
    }
    Tex t;
    if (FAILED(hr = MakeTex(g, t, int(w), int(h), DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 0))) return hr;
    g.ctx->UpdateSubresource(t.tex.Get(), 0, nullptr, px.data(), w * 4, 0);
    g.ctx->GenerateMips(t.srv.Get());
    g.photo = t;
    if (w > 1) Log(L"imagem: %ls (%ux%u)", path.c_str(), w, h);
    return S_OK;
}

HRESULT GpuResize(Gpu& g, int w, int h) {
    if (g.w == w && g.h == h && g.out.tex) return S_OK;
    g.w = w;
    g.h = h;
    HRESULT hr;
    if (FAILED(hr = MakeTex(g, g.out, w, h, DXGI_FORMAT_B8G8R8A8_UNORM))) return hr;
    D3D11_TEXTURE2D_DESC d{};
    g.out.tex->GetDesc(&d);
    d.BindFlags = 0;
    d.Usage = D3D11_USAGE_STAGING;
    d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    for (auto& s : g.staging) {
        s.Reset();
        if (FAILED(hr = g.dev->CreateTexture2D(&d, nullptr, &s))) return hr;
    }
    return S_OK;
}

struct View {
    float originX = 0, originY = 0, w = 0, h = 0;  // o monitor principal dentro da textura
};

void Pass(Gpu& g, ID3D11PixelShader* ps, Tex& dst, ID3D11ShaderResourceView* a, ID3D11ShaderResourceView* b,
          const Tex* src, float karis, bool additive) {
    PassCb pc{};
    if (src) {
        pc.srcTexel[0] = 1.0f / src->w;
        pc.srcTexel[1] = 1.0f / src->h;
    }
    pc.dstSize[0] = float(dst.w);
    pc.dstSize[1] = float(dst.h);
    pc.karis = karis;
    g.ctx->UpdateSubresource(g.cbPass.Get(), 0, nullptr, &pc, 0, 0);
    g.ctx->OMSetRenderTargets(1, dst.rtv.GetAddressOf(), nullptr);
    g.ctx->OMSetBlendState(additive ? g.add.Get() : nullptr, nullptr, 0xFFFFFFFF);
    const D3D11_VIEWPORT vp{0, 0, float(dst.w), float(dst.h), 0, 1};
    g.ctx->RSSetViewports(1, &vp);
    ID3D11ShaderResourceView* srvs[2] = {a, b};
    g.ctx->PSSetShaderResources(0, 2, srvs);
    g.ctx->PSSetShader(ps, nullptr, 0);
    g.ctx->Draw(3, 0);
    ID3D11ShaderResourceView* none[2] = {};
    g.ctx->PSSetShaderResources(0, 2, none);
}

// O tempo de cada efeito (contado na CPU, em double, pelo tempo do quadro).
struct Anim {
    double seconds = 0;  // cintilar e ondas (volta a 0 a cada kWrapSeconds, com o fade)
    float fade = 0;      // 0 = a foto parada, 1 = cintilar e ondas inteiros
    double breath = 0;   // fase da respiração, em voltas (não volta a 0)
    double drift = 0;    // tempo da deriva, em s (não volta a 0)
};

void Render(Gpu& g, const Params& p, const View& view, const Anim& a) {
    const double seconds = a.seconds;
    const float fade = a.fade;
    FrameCb f{};
    f.sceneOrigin[0] = view.originX;
    f.sceneOrigin[1] = view.originY;
    f.sceneSize[0] = view.w;
    f.sceneSize[1] = view.h;
    f.fullSize[0] = float(g.w);
    f.fullSize[1] = float(g.h);
    f.time = float(seconds);
    f.frameNo = float(g.frame % 100000);
    // A imagem cobre o monitor principal (sem faixas), centrada; o que sobra fica para fora.
    const float iw = float(g.photo.w), ih = float(g.photo.h);
    // Deriva: um zoom pequeno (1,5% de folga de cada lado por 100%) e a foto passeia dentro da folga em dois
    // senos lentos (310 s e 237 s): menos de 1 px/s, sem tranco.
    const float m = 0.015f * std::min(p.drift, 3.0f);
    const float scale = std::max(view.w / iw, view.h / ih) * (1.0f + 2.0f * m);  // pixels da tela por pixel
    const float panX = float(std::sin(a.drift * 2 * kPi / 310.0)) * 0.9f * m * view.w;
    const float panY = float(std::sin(a.drift * 2 * kPi / 237.0 + 1.0)) * 0.9f * m * view.h;
    f.fit[0] = 1.0f / (iw * scale);
    f.fit[1] = 1.0f / (ih * scale);
    f.fit[2] = -(view.originX + (view.w - iw * scale) * 0.5f + panX) * f.fit[0];
    f.fit[3] = -(view.originY + (view.h - ih * scale) * 0.5f + panY) * f.fit[1];
    f.breathK = 0.15f * p.breath;
    f.breathPhase = float(a.breath);
    f.waves = p.waves;
    f.imgLod = std::max(0.0f, std::log2(1.0f / scale));
    f.twinkle = p.twinkle;
    f.breath = p.breath;
    static const bool marker = GetEnvironmentVariableW(L"LVFUNDO_MARCADOR", nullptr, 0) > 0;
    f.marker = marker || p.marker ? 1.0f : 0.0f;
    f.fadeIn = fade;
    g.ctx->UpdateSubresource(g.cbFrame.Get(), 0, nullptr, &f, 0, 0);

    g.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    g.ctx->IASetInputLayout(nullptr);
    g.ctx->VSSetShader(g.vs.Get(), nullptr, 0);
    ID3D11Buffer* cbs[3] = {g.cbFrame.Get(), nullptr, g.cbPass.Get()};
    g.ctx->PSSetConstantBuffers(0, 3, cbs);
    g.ctx->PSSetSamplers(0, 1, g.lin.GetAddressOf());

    auto mark = [&](int i) {
        if (g.stamp[i]) g.ctx->End(g.stamp[i].Get());
    };
    mark(0);
    Pass(g, g.psScene.Get(), g.out, g.photo.srv.Get(), nullptr, nullptr, 0, false);
    mark(1);
    g.frame++;
}


// ---------------------------------------------------------------------- entrega pelo WARP (180 Hz)

struct Presenter {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain2> sc;
    ComPtr<ID3D11Texture2D> back;
    HANDLE waitable = nullptr;
    int w = 0, h = 0;
    void Reset() {
        if (waitable) CloseHandle(waitable);
        waitable = nullptr;
        back.Reset();
        sc.Reset();
        if (ctx) {
            ctx->ClearState();
            ctx->Flush();
        }
    }
};

HRESULT PresenterInit(Presenter& pr, HWND hwnd, int w, int h) {
    pr.Reset();
    HRESULT hr = S_OK;
    if (!pr.dev) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, &pr.dev, nullptr, &pr.ctx);
        if (FAILED(hr)) return hr;
    }
    ComPtr<IDXGIDevice> dd;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;
    if (FAILED(hr = pr.dev.As(&dd)) || FAILED(hr = dd->GetAdapter(&adapter)) ||
        FAILED(hr = adapter->GetParent(IID_PPV_ARGS(&factory))))
        return hr;
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Width = w;
    sd.Height = h;
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
    ComPtr<IDXGISwapChain1> sc1;
    if (FAILED(hr = factory->CreateSwapChainForHwnd(pr.dev.Get(), hwnd, &sd, nullptr, nullptr, &sc1))) return hr;
    factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    if (FAILED(hr = sc1.As(&pr.sc))) return hr;
    pr.sc->SetMaximumFrameLatency(1);
    pr.waitable = pr.sc->GetFrameLatencyWaitableObject();
    if (FAILED(hr = pr.sc->GetBuffer(0, IID_PPV_ARGS(&pr.back)))) return hr;
    pr.w = w;
    pr.h = h;
    return S_OK;
}

// O quadro de 2 voltas atrás (a GPU já terminou) vai para a swap chain do WARP.
HRESULT CopyAndPresent(Gpu& g, Presenter& pr) {
    const int slot = int((g.frame - 1) % 3);
    g.ctx->CopyResource(g.staging[slot].Get(), g.out.tex.Get());
    g.ctx->Flush();
    // Nos 2 primeiros quadros, o próprio quadro (espera a GPU uma vez; nada de tela preta na entrada).
    // Note: g.frame já foi incrementado pelo Render, então o quadro atual é g.frame - 1.
    const int ready = g.frame >= 3 ? int((g.frame - 3) % 3) : slot;
    D3D11_MAPPED_SUBRESOURCE m{};
    HRESULT hr = g.ctx->Map(g.staging[ready].Get(), 0, D3D11_MAP_READ, 0, &m);
    if (FAILED(hr)) return hr;
    pr.ctx->UpdateSubresource(pr.back.Get(), 0, nullptr, m.pData, m.RowPitch, 0);
    g.ctx->Unmap(g.staging[ready].Get(), 0);
    return pr.sc->Present(1, 0);
}

// --------------------------------------------------------------------------- a área de trabalho

struct Desk {
    HWND progman = nullptr, parent = nullptr, after = nullptr;
    RECT rc{};
};

bool FindDesk(Desk& d) {
    d = Desk{};
    d.progman = FindWindowW(L"Progman", nullptr);
    if (!d.progman) return false;
    // Pede o WorkerW do papel de parede (no 24H2+ ele já existe; a mensagem não faz mal).
    DWORD_PTR r = 0;
    SendMessageTimeoutW(d.progman, 0x052C, 0xD, 0x1, SMTO_NORMAL, 1000, &r);
    if (HWND defView = FindWindowExW(d.progman, nullptr, L"SHELLDLL_DefView", nullptr)) {
        d.parent = d.progman;  // 24H2+: logo abaixo dos ícones, acima do WorkerW
        d.after = defView;
    } else {
        // Arranjo antigo: os ícones num WorkerW de topo; o papel de parede é o WorkerW logo depois dele.
        HWND w = nullptr;
        while ((w = FindWindowExW(nullptr, w, L"WorkerW", nullptr))) {
            if (FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) {
                d.parent = FindWindowExW(nullptr, w, L"WorkerW", nullptr);
                break;
            }
        }
        d.after = HWND_TOP;
    }
    if (!d.parent) return false;
    GetClientRect(d.parent, &d.rc);
    return d.rc.right > d.rc.left && d.rc.bottom > d.rc.top;
}

// GUID_CONSOLE_DISPLAY_STATE (a tela acesa ou apagada), aqui para não depender da biblioteca.
constexpr GUID kDisplayState{0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

HWND g_child, g_msgWnd;
Desk g_desk;
bool g_childGone, g_reattach, g_quit, g_locked, g_displayOff, g_settingsChanged, g_wallChanged;
bool g_visDirty = true;
UINT g_msgTaskbarCreated, g_msgChanged;

LRESULT CALLBACK ChildProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return 1;
        case WM_DESTROY:
            // O Progman sumiu (o Explorer reiniciou) ou nós mesmos fechamos: refazer quando der.
            if (h == g_child) g_childGone = true;
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

LRESULT CALLBACK MsgProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_msgTaskbarCreated && m) {
        g_reattach = true;
        return 0;
    }
    if (m == g_msgChanged && m) {
        g_settingsChanged = true;
        return 0;
    }
    switch (m) {
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            g_reattach = true;
            return 0;
        case WM_SETTINGCHANGE:
            if (w == SPI_SETWORKAREA) g_visDirty = true;
            if (w == SPI_SETDESKWALLPAPER) g_wallChanged = true;
            break;
        case WM_WTSSESSION_CHANGE:
            if (w == WTS_SESSION_LOCK || w == WTS_CONSOLE_DISCONNECT || w == WTS_REMOTE_DISCONNECT) g_locked = true;
            if (w == WTS_SESSION_UNLOCK || w == WTS_CONSOLE_CONNECT || w == WTS_REMOTE_CONNECT) g_locked = false;
            g_visDirty = true;
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_POWERSETTINGCHANGE) {
                auto* s = reinterpret_cast<POWERBROADCAST_SETTING*>(l);
                if (s && IsEqualGUID(s->PowerSetting, kDisplayState) && s->DataLength >= 1)
                    g_displayOff = s->Data[0] == 0;  // 0 apagada, 1 acesa, 2 escurecida
            }
            return TRUE;
        case WM_CLOSE:
            g_quit = true;
            return 0;
        case WM_ENDSESSION:
            if (w) g_quit = true;  // 0: um programa segurou o desligamento e a pessoa desistiu; o fundo continua.
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

void CALLBACK WinEvent(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && (!hwnd || GetAncestor(hwnd, GA_ROOT) == hwnd))
        g_visDirty = true;
}

double RegionArea(HRGN rgn) {
    const DWORD size = GetRegionData(rgn, 0, nullptr);
    if (!size) return 0;
    std::vector<BYTE> buf(size);
    auto* data = reinterpret_cast<RGNDATA*>(buf.data());
    if (!GetRegionData(rgn, size, data)) return 0;
    const RECT* r = reinterpret_cast<const RECT*>(data->Buffer);
    double a = 0;
    for (DWORD i = 0; i < data->rdh.nCount; i++) a += double(r[i].right - r[i].left) * (r[i].bottom - r[i].top);
    return a;
}

// A área de trabalho aparece? Tira do retângulo dela cada janela de topo opaca que está por cima.
// Menos de 6% à mostra (a faixa atrás da barra, uma fresta) conta como coberta.
bool DesktopVisible(bool verbose) {
    RECT area;
    if (g_child && IsWindow(g_child)) GetWindowRect(g_child, &area);
    else GetWindowRect(GetDesktopWindow(), &area);
    HRGN rgn = CreateRectRgnIndirect(&area);
    const double total = double(area.right - area.left) * (area.bottom - area.top);
    for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if (h == g_desk.progman || h == g_desk.parent) break;
        if (h == g_msgWnd || !IsWindowVisible(h) || IsIconic(h)) continue;
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) continue;
        const LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
        if (ex & WS_EX_TRANSPARENT) continue;
        if (ex & WS_EX_LAYERED) {
            // Camada com alfa por pixel (sem atributos) ou meio transparente: deixa ver o que está atrás.
            BYTE alpha = 255;
            DWORD flags = 0;
            COLORREF key;
            if (!GetLayeredWindowAttributes(h, &key, &alpha, &flags) || (flags & LWA_COLORKEY) ||
                ((flags & LWA_ALPHA) && alpha < 255))
                continue;
        }
        wchar_t cls[64] = L"";
        GetClassNameW(h, cls, 64);
        if (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") || !wcscmp(cls, L"WorkerW") ||
            !wcscmp(cls, L"Progman"))
            continue;
        RECT r;
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r)))) GetWindowRect(h, &r);
        if (r.right <= r.left || r.bottom <= r.top) continue;
        HRGN w = CreateRectRgnIndirect(&r);
        CombineRgn(rgn, rgn, w, RGN_DIFF);
        DeleteObject(w);
        if (verbose) {
            wchar_t title[80] = L"";
            GetWindowTextW(h, title, 80);
            Log(L"  cobre: %ls \"%ls\" %ld,%ld,%ld,%ld", cls, title, r.left, r.top, r.right, r.bottom);
        }
    }
    const double left = RegionArea(rgn);
    DeleteObject(rgn);
    if (verbose) Log(L"à mostra: %.1f%% da área de trabalho", total > 0 ? 100.0 * left / total : 0.0);
    return left >= 0.06 * total;
}

View PrimaryView(int w, int h) {
    View v{0, 0, float(w), float(h)};
    if (!g_child) return v;
    RECT wr;
    GetWindowRect(g_child, &wr);
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi)) {
        v.originX = float(mi.rcMonitor.left - wr.left);
        v.originY = float(mi.rcMonitor.top - wr.top);
        v.w = float(mi.rcMonitor.right - mi.rcMonitor.left);
        v.h = float(mi.rcMonitor.bottom - mi.rcMonitor.top);
    }
    return v;
}

bool Attach(Presenter& pr, Gpu& g) {
    if (g_child && IsWindow(g_child)) {
        HWND old = g_child;
        g_child = nullptr;
        DestroyWindow(old);
    }
    g_child = nullptr;
    pr.Reset();
    if (!FindDesk(g_desk)) return false;
    const int w = g_desk.rc.right - g_desk.rc.left, h = g_desk.rc.bottom - g_desk.rc.top;
    HWND hwnd = CreateWindowExW(WS_EX_NOACTIVATE, L"LvFundo", L"lv-fundo", WS_POPUP, 0, 0, w, h, nullptr, nullptr,
                                GetModuleHandleW(nullptr), nullptr);
    if (!hwnd) {
        Fail(L"CreateWindowEx", __LINE__, HRESULT_FROM_WIN32(GetLastError()));
        return false;
    }
    SetWindowLongPtrW(hwnd, GWL_STYLE, WS_CHILD | WS_CLIPSIBLINGS | WS_DISABLED);
    if (!SetParent(hwnd, g_desk.parent)) {
        Fail(L"SetParent", __LINE__, HRESULT_FROM_WIN32(GetLastError()));
        DestroyWindow(hwnd);
        return false;
    }
    SetWindowPos(hwnd, g_desk.after, 0, 0, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    g_child = hwnd;
    g_childGone = false;
    HRESULT hr = PresenterInit(pr, hwnd, w, h);
    if (SUCCEEDED(hr)) hr = GpuResize(g, w, h);
    if (FAILED(hr)) {
        Fail(L"swap chain do WARP / texturas", __LINE__, hr);
        return false;
    }
    g.frame = 0;
    g_visDirty = true;
    Log(L"na área de trabalho: %dx%d, %ls", w, h,
        g_desk.parent == g_desk.progman ? L"filha do Progman (24H2+)" : L"filha do WorkerW (arranjo antigo)");
    return true;
}

// --------------------------------------------------------------------------- foto e medida (sem janela)

bool SavePng(Gpu& g, const wchar_t* path) {
    g.ctx->CopyResource(g.staging[0].Get(), g.out.tex.Get());
    D3D11_MAPPED_SUBRESOURCE m{};
    if (FAILED(g.ctx->Map(g.staging[0].Get(), 0, D3D11_MAP_READ, 0, &m))) return false;
    bool ok = false;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> frame;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) &&
        SUCCEEDED(wic->CreateStream(&stream)) && SUCCEEDED(stream->InitializeFromFilename(path, GENERIC_WRITE)) &&
        SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) &&
        SUCCEEDED(enc->Initialize(stream.Get(), WICBitmapEncoderNoCache)) &&
        SUCCEEDED(enc->CreateNewFrame(&frame, nullptr)) && SUCCEEDED(frame->Initialize(nullptr)) &&
        SUCCEEDED(frame->SetSize(g.w, g.h))) {
        WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
        frame->SetPixelFormat(&fmt);
        ok = SUCCEEDED(frame->WritePixels(g.h, m.RowPitch, m.RowPitch * g.h, static_cast<BYTE*>(m.pData))) &&
             SUCCEEDED(frame->Commit()) && SUCCEEDED(enc->Commit());
    }
    g.ctx->Unmap(g.staging[0].Get(), 0);
    return ok;
}


int Headless(const wchar_t* png, double at, int w, int h, bool bench) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Gpu g;
    std::wstring image;
    const Params p = ReadParams(&image);
    HRESULT hr = GpuInit(g);
    if (SUCCEEDED(hr)) hr = GpuResize(g, w, h);
    if (SUCCEEDED(hr)) hr = LoadPhoto(g, image);
    if (FAILED(hr)) {
        Log(L"GPU: 0x%08lX", static_cast<unsigned long>(hr));
        return 1;
    }
    const View view{0, 0, float(w), float(h)};
    if (png) {
        // Segundos de verdade: a Velocidade conta como na tela.
        Anim a{at * p.speed, at < 0 ? 0.0f : 1.0f, at < 0 ? 0.0 : at / p.breathSeconds, at < 0 ? 0.0 : at * p.speed};
        Params q = p;
        if (at < 0) q.drift = q.breath = q.waves = 0;  // --tempo negativo: a foto sem os efeitos
        Render(g, q, view, a);
        if (!SavePng(g, png)) {
            Log(L"não gravei %ls", png);
            return 1;
        }
        Log(L"foto: %ls (%dx%d, %.1f s)", png, w, h, at);
    }
    if (bench) {
        // Tempo de GPU por quadro (consultas de tempo).
        D3D11_QUERY_DESC qd{D3D11_QUERY_TIMESTAMP_DISJOINT};
        ComPtr<ID3D11Query> disjoint, t0, t1;
        g.dev->CreateQuery(&qd, &disjoint);
        qd.Query = D3D11_QUERY_TIMESTAMP;
        g.dev->CreateQuery(&qd, &t0);
        g.dev->CreateQuery(&qd, &t1);
        std::vector<double> ms;
        double part[2] = {};
        for (auto& q : g.stamp) g.dev->CreateQuery(&qd, &q);
        for (int i = 0; i < 240; i++) {
            g.ctx->Begin(disjoint.Get());
            g.ctx->End(t0.Get());
            Render(g, p, view, Anim{100.0 + i / 180.0, 1.0f, i / 180.0, 100.0 + i / 180.0});
            g.ctx->End(t1.Get());
            g.ctx->End(disjoint.Get());
            D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj{};
            while (g.ctx->GetData(disjoint.Get(), &dj, sizeof(dj), 0) == S_FALSE) SwitchToThread();
            UINT64 a = 0, b = 0;
            g.ctx->GetData(t0.Get(), &a, sizeof(a), 0);
            g.ctx->GetData(t1.Get(), &b, sizeof(b), 0);
            if (!dj.Disjoint && i >= 20) {
                ms.push_back((b - a) * 1000.0 / dj.Frequency);
                UINT64 st[2] = {};
                for (int k = 0; k < 2; k++) g.ctx->GetData(g.stamp[k].Get(), &st[k], sizeof(UINT64), 0);
                for (int k = 0; k < 1; k++) part[k] += (st[k + 1] - st[k]) * 1000.0 / dj.Frequency / 220.0;
            }
        }
        std::sort(ms.begin(), ms.end());
        double sum = 0;
        for (double v : ms) sum += v;
        Log(L"GPU por quadro (%dx%d): média %.2f ms, mediana %.2f, pior %.2f (o quadro tem 5,56 ms)", w, h,
            sum / ms.size(), ms[ms.size() / 2], ms.back());
        Log(L"  passo único: %.2f ms", part[0]);
    }
    return 0;
}

// ------------------------------------------------------------------------------------------ o laço

int Run() {
    // Sem a economia de energia do Windows neste processo: o ritmo tem que ser o do monitor.
    PROCESS_POWER_THROTTLING_STATE pt{PROCESS_POWER_THROTTLING_CURRENT_VERSION,
                                      PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                                          PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION,
                                      0};
    SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &pt, sizeof(pt));

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_msgChanged = RegisterWindowMessageW(L"LvFundoChanged");
    const HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ChildProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"LvFundo";
    RegisterClassExW(&wc);
    wc.lpfnWndProc = MsgProc;
    wc.lpszClassName = L"LvFundoMsg";
    RegisterClassExW(&wc);
    // Janela de topo escondida: recebe TaskbarCreated (o Explorer reiniciou) e as mensagens do mod.
    g_msgWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"LvFundoMsg", L"lv-fundo", WS_POPUP, 0, 0, 0,
                               0, nullptr, nullptr, inst, nullptr);
    ChangeWindowMessageFilterEx(g_msgWnd, g_msgChanged, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(g_msgWnd, g_msgTaskbarCreated, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(g_msgWnd, WM_CLOSE, MSGFLT_ALLOW, nullptr);
    WTSRegisterSessionNotification(g_msgWnd, NOTIFY_FOR_THIS_SESSION);
    HPOWERNOTIFY power = RegisterPowerSettingNotification(g_msgWnd, &kDisplayState,
                                                          DEVICE_NOTIFY_WINDOW_HANDLE);
    const DWORD hookFlags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEvent, 0, 0, hookFlags),
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEvent, 0, 0, hookFlags),
    };

    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Gpu g;
    Settings settings;
    settings.Load(NowMs(), false);
    HRESULT hr = GpuInit(g);
    if (SUCCEEDED(hr)) hr = LoadPhoto(g, settings.image);
    if (FAILED(hr)) {
        Fail(L"GPU (D3D11 + shaders)", __LINE__, hr);
        return 1;
    }
    std::wstring image = settings.image;
    Presenter pr;
    LvFrameMeter meter;
    double last = NowMs(), lastReport = NowMs(), nextAttach = 0;
    Anim anim;
    bool attached = false, running = false, visible = true;
    int failures = 0;
    Log(L"lv-fundo começou (pid %lu)", GetCurrentProcessId());

    auto pump = [] {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) g_quit = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    };
    while (!g_quit) {
        pump();
        if (g_quit) break;
        const double now = NowMs();
        if (g_settingsChanged) {
            g_settingsChanged = false;
            settings.Load(now, true);
            Log(L"configurações novas");
            if (settings.image != image) {
                image = settings.image;
                if (g.dev && FAILED(hr = LoadPhoto(g, image))) Fail(L"imagem nova", __LINE__, hr);
            }
        }
        if (g_reattach || g_childGone || (attached && !IsWindow(g_child))) {
            g_reattach = false;
            g_childGone = false;
            attached = false;
            nextAttach = now + 300;  // o Explorer novo precisa de um instante para criar o Progman
        }
        if (g_wallChanged) {  // Sem foto escolhida, o fundo é o papel de parede do Windows: acompanha a troca.
            g_wallChanged = false;
            if (g.dev && image.empty() && FAILED(hr = LoadPhoto(g, image))) Fail(L"papel de parede novo", __LINE__, hr);
        }
        if (!attached && now >= nextAttach) {
            // A placa pode não voltar na primeira tentativa (um driver sendo trocado): sem ela não há o que desenhar.
            const bool gpu = g.photo.tex || (SUCCEEDED(GpuInit(g)) && SUCCEEDED(LoadPhoto(g, image)));
            attached = gpu && Attach(pr, g);
            if (!attached) {
                nextAttach = now + std::min(5000.0, 500.0 * (1 << std::min(failures, 4)));
                if (++failures == 20) Fail(L"sem área de trabalho para entrar", __LINE__, E_FAIL);
            } else {
                failures = 0;
            }
        }
        if (attached && g_visDirty) {
            g_visDirty = false;
            visible = DesktopVisible(false);
        }
        const bool run = attached && visible && !g_locked && !g_displayOff;
        if (run != running) {
            running = run;
            if (!run) meter.Report(L"fundo");
            Log(running ? L"anima" : L"pausa (%ls)",
                !attached ? L"sem área de trabalho"
                          : g_locked ? L"sessão travada" : g_displayOff ? L"tela apagada" : L"coberta");
        }
        if (!running) {
            // Parado: nada de quadros. Acorda por mensagem/evento, ou em 1 s para conferir de novo.
            const DWORD wait = attached ? 1000 : DWORD(std::clamp(nextAttach - now, 10.0, 1000.0));
            if (MsgWaitForMultipleObjectsEx(0, nullptr, wait, QS_ALLINPUT, MWMO_INPUTAVAILABLE) == WAIT_TIMEOUT)
                g_visDirty = true;
            last = NowMs();
            continue;
        }
        // Espera a swap chain aceitar o próximo quadro (vsync), atendendo mensagens no meio.
        for (;;) {
            const DWORD r = MsgWaitForMultipleObjectsEx(1, &pr.waitable, 100, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (r == WAIT_OBJECT_0 + 1) {
                pump();
                if (g_quit || g_reattach || g_childGone) break;
                continue;
            }
            break;
        }
        if (g_quit || g_reattach || g_childGone) continue;
        const double t = NowMs();
        const double dt = std::min(t - last, 100.0);
        last = t;
        meter.Begin();
        const Params p = settings.At(t);
        // O tempo da animação anda pelo tempo do quadro (vezes a velocidade). Ele volta a 0 a cada ~5,5 h
        // (a precisão do float na GPU): os efeitos somem em 1,5 s antes e voltam em 1,5 s depois,
        // devagar-rápido-devagar, sem salto. Também é assim que entram quando o programa liga.
        const double step = dt / 1000.0 * p.speed;
        anim.seconds += step;
        if (anim.seconds >= kWrapSeconds) anim.seconds = 0;
        anim.fade = EaseInOutCubic(float(anim.seconds / 1.5)) *
                    EaseInOutCubic(float((kWrapSeconds - anim.seconds) / 1.5));
        // Uma volta = uma respiração, em segundos de verdade (a Velocidade não mexe nela).
        anim.breath = std::fmod(anim.breath + dt / 1000.0 / p.breathSeconds, 1.0);
        anim.drift = std::fmod(anim.drift + step, 310.0 * 237.0);  // os dois senos voltam juntos aqui
        Render(g, p, PrimaryView(g.w, g.h), anim);
        hr = CopyAndPresent(g, pr);
        meter.End();
        if (FAILED(hr) || g.dev->GetDeviceRemovedReason() != S_OK) {
            // Driver novo ou a GPU reiniciou: refaz tudo.
            Fail(L"quadro", __LINE__, FAILED(hr) ? hr : g.dev->GetDeviceRemovedReason());
            pr.Reset();
            pr = Presenter{};
            if (FAILED(hr = GpuInit(g)) || FAILED(hr = LoadPhoto(g, image))) {
                Fail(L"GPU de novo", __LINE__, hr);
                g = Gpu{};  // O laço tenta de novo antes de voltar para a área de trabalho.
            }
            attached = false;
            nextAttach = NowMs() + 500;
        }
        if (t - lastReport > 300000) {  // a cada 5 min, a medida no lv-quadros.log
            meter.Report(L"fundo");
            lastReport = t;
        }
    }
    meter.Report(L"fundo");
    for (HWINEVENTHOOK h : hooks)
        if (h) UnhookWinEvent(h);
    if (power) UnregisterPowerSettingNotification(power);
    WTSUnRegisterSessionNotification(g_msgWnd);
    if (g_child && IsWindow(g_child)) {
        HWND c = g_child;
        g_child = nullptr;
        DestroyWindow(c);
    }
    pr.Reset();
    DestroyWindow(g_msgWnd);
    Log(L"lv-fundo terminou");
    return 0;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-fundo.log", g_logPath, MAX_PATH)) {
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (GetFileAttributesExW(g_logPath, GetFileExInfoStandard, &fa) && fa.nFileSizeLow > 512 * 1024)
            DeleteFileW(g_logPath);  // o log não cresce sem fim
    }
    const wchar_t* png = nullptr;
    double at = 120;
    int w = 1920, h = 1080;
    bool bench = false, quit = false, visible = false, prepare = false;
    for (int i = 1; i < argc; i++) {
        if (!wcscmp(argv[i], L"--foto") && i + 1 < argc) png = argv[++i];
        else if (!wcscmp(argv[i], L"--tempo") && i + 1 < argc) at = _wtof(argv[++i]);
        else if (!wcscmp(argv[i], L"--tamanho") && i + 1 < argc) swscanf(argv[++i], L"%dx%d", &w, &h);
        else if (!wcscmp(argv[i], L"--medir")) bench = true;
        else if (!wcscmp(argv[i], L"--sair")) quit = true;
        else if (!wcscmp(argv[i], L"--visivel")) visible = true;
        else if (!wcscmp(argv[i], L"--preparar")) prepare = true;
    }
    if (png || bench) return Headless(png, at, std::clamp(w, 64, 8192), std::clamp(h, 64, 8192), bench);
    if (visible) {
        g_desk.progman = FindWindowW(L"Progman", nullptr);
        g_desk.parent = g_desk.progman;
        return DesktopVisible(true) ? 0 : 3;
    }
    if (prepare) {  // só compila os shaders para o cache (o build-fundo.sh chama)
        Gpu g;
        const HRESULT hr = GpuInit(g);
        Log(L"preparar: 0x%08lX", static_cast<unsigned long>(hr));
        return SUCCEEDED(hr) ? 0 : 1;
    }
    if (quit) {
        HWND other = FindWindowW(L"LvFundoMsg", nullptr);
        if (other) PostMessageW(other, WM_CLOSE, 0, 0);
        return other ? 0 : 1;
    }
    HANDLE single = CreateMutexW(nullptr, TRUE, L"Local\\lv-fundo");
    if (GetLastError() == ERROR_ALREADY_EXISTS) return 0;  // já está rodando
    const int code = Run();
    if (single) CloseHandle(single);
    return code;
}
