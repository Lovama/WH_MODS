// lv-fundo: papel de parede animado (um prisma de vidro girando, raios de luz que entram brancos e saem
// separados em cores) atrás dos ícones da área de trabalho, num processo à parte do Explorer.
//
//   lv-fundo.exe                      roda (uma cópia só; o mod "Fundo animado (lv)" liga e desliga)
//   lv-fundo.exe --sair               fecha a cópia que está rodando
//   lv-fundo.exe --foto <png> [--angulo graus] [--tamanho LxA]    um quadro num PNG, sem janela
//   lv-fundo.exe --medir [--tamanho LxA]                          tempo de GPU por quadro, sem janela
//   lv-fundo.exe --visivel            diz quais janelas cobrem a área de trabalho agora
//
// Ritmo (fundo/MEDIDAS.md): num processo sem o primeiro plano, tudo que passa pelo driver da NVIDIA fica em
// 30 quadros/s, e o WARP não. Então o quadro é desenhado na NVIDIA (HDR, bloom), copiado pela memória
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

struct Params {
    float bg[3], glass[3], light[3];  // lineares
    float speed;                      // radianos por segundo
    float rays, glow, beams;
    bool swing;                       // balanço na faixa onde o leque abre (senão, o giro inteiro)
};

float SrgbToLinear(float c) {
    return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

void SetColor(float out[3], DWORD rgb) {
    out[0] = SrgbToLinear(((rgb >> 16) & 0xFF) / 255.0f);
    out[1] = SrgbToLinear(((rgb >> 8) & 0xFF) / 255.0f);
    out[2] = SrgbToLinear((rgb & 0xFF) / 255.0f);
}

Params ReadParams() {
    DWORD bg = 0x05070C, glass = 0xC8D6FF, light = 0xFFFFFF, turn = 60, rays = 100, glow = 100, beams = 1, swing = 1;
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Lovama\\Fundo", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        auto get = [&](const wchar_t* name, DWORD& v) {
            DWORD x, size = sizeof(x), type = 0;
            if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&x), &size) == ERROR_SUCCESS &&
                type == REG_DWORD)
                v = x;
        };
        get(L"Background", bg);
        get(L"Glass", glass);
        get(L"Light", light);
        get(L"TurnSeconds", turn);
        get(L"Rays", rays);
        get(L"Glow", glow);
        get(L"Beams", beams);
        get(L"Swing", swing);
        RegCloseKey(key);
    }
    Params p{};
    SetColor(p.bg, bg);
    SetColor(p.glass, glass);
    SetColor(p.light, light);
    turn = std::min<DWORD>(turn, 3600);
    p.speed = turn ? static_cast<float>(2 * kPi / turn) : 0.0f;
    p.rays = std::min<DWORD>(rays, 300) / 100.0f;
    p.glow = std::min<DWORD>(glow, 300) / 100.0f;
    p.beams = static_cast<float>(std::clamp<DWORD>(beams, 1, 3));
    p.swing = swing != 0;
    return p;
}

// Devagar-rápido-devagar (cúbico), sem passar do ponto.
float EaseInOutCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t < 0.5f ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3.0f) / 2;
}

Params Mix(const Params& a, const Params& b, float k) {
    Params r;
    auto m = [k](float x, float y) { return x + (y - x) * k; };
    for (int i = 0; i < 3; i++) {
        r.bg[i] = m(a.bg[i], b.bg[i]);
        r.glass[i] = m(a.glass[i], b.glass[i]);
        r.light[i] = m(a.light[i], b.light[i]);
    }
    r.speed = m(a.speed, b.speed);
    r.rays = m(a.rays, b.rays);
    r.glow = m(a.glow, b.glow);
    r.beams = m(a.beams, b.beams);
    r.swing = b.swing;
    return r;
}

// Uma mudança nas configurações chega em 600 ms, devagar-rápido-devagar.
struct Settings {
    Params from{}, to{};
    double t0 = -1e9;
    static constexpr double kMs = 600;
    void Load(double now, bool animate) {
        const Params next = ReadParams();
        from = animate ? At(now) : next;
        to = next;
        t0 = animate ? now : -1e9;
    }
    Params At(double now) const {
        return Mix(from, to, EaseInOutCubic(static_cast<float>((now - t0) / kMs)));
    }
};

// ------------------------------------------------------------------------- a cena: prisma e raios (2D)

// O prisma gira em torno do próprio eixo (vertical): os raios ficam no plano horizontal e a refração é
// calculada aqui, a cada quadro, com um índice por comprimento de onda.
constexpr float kPrismX = -0.55f, kPrismZ = 0.35f;  // centro
constexpr float kPrismR = 0.60f;                    // raio do círculo que passa pelos vértices
constexpr float kPrismH = 0.80f;                    // meia altura (o prisma fica em pé no chão)
constexpr int kSpectral = 24;                       // amostras do espectro
constexpr float kWallZ = 6.5f;                      // a parede do fundo (o leque pinta o arco-íris nela)
constexpr float kBeamH = 0.06f;                     // meia altura da lâmina de luz (luz por uma fenda)
// A luz vem da esquerda (graus no plano do chão, 0 = para a direita, 90 = para o fundo). O giro é medido
// num referencial em que ela viria a 9,09°: kRot leva de um para o outro (tudo gira junto).
constexpr double kBeamDeg = 15.0, kRot = (kBeamDeg - 9.09) * kPi / 180.0;
// O balanço: entre -12,8° e 7,2° (referencial acima) o leque abre 9–16° e desvia para o fundo, onde
// fica a parede. Fora disso a luz reflete por dentro e sai branca.
constexpr double kSwingMid = -2.8, kSwingAmp = 10.0;
constexpr int kMaxSegs = 160;

struct Seg {
    float ax, az, bx, bz;
    float r, g, b, sigma;
    float growth, halo, len, fade;
};

struct V2 {
    double x, z;
};
V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.z + b.z}; }
V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.z - b.z}; }
V2 operator*(V2 a, double k) { return {a.x * k, a.z * k}; }
double Dot(V2 a, V2 b) { return a.x * b.x + a.z * b.z; }
V2 Norm(V2 a) {
    const double l = std::sqrt(Dot(a, a));
    return l > 0 ? a * (1 / l) : a;
}

// Índice de refração (Cauchy), com a dispersão bem exagerada: o leque abre ~8° (num vidro de verdade, ~2°).
double IndexAt(double nm) {
    const double um = nm / 1000.0;
    return 1.45 + 0.028 / (um * um);
}

// Fresnel sem polarização, de n1 para n2.
double Fresnel(double cosi, double n1, double n2) {
    const double sint = n1 / n2 * std::sqrt(std::max(0.0, 1 - cosi * cosi));
    if (sint >= 1) return 1;
    const double cost = std::sqrt(1 - sint * sint);
    const double rs = (n1 * cosi - n2 * cost) / (n1 * cosi + n2 * cost);
    const double rp = (n1 * cost - n2 * cosi) / (n1 * cost + n2 * cosi);
    return (rs * rs + rp * rp) / 2;
}

// d entra pela face de normal n (apontando contra d); eta = n1/n2. false: reflexão interna total.
bool Refract(V2 d, V2 n, double eta, V2& out) {
    const double c = -Dot(d, n);
    const double k = 1 - eta * eta * (1 - c * c);
    if (k < 0) return false;
    out = Norm(d * eta + n * (eta * c - std::sqrt(k)));
    return true;
}

V2 Reflect(V2 d, V2 n) { return d - n * (2 * Dot(d, n)); }

// Cores do espectro (ajuste analítico do CIE 1931, Wyman et al. 2013) em sRGB linear.
void SpectrumRgb(double nm, double rgb[3]) {
    auto g = [nm](double mu, double s1, double s2) {
        const double t = (nm - mu) / (nm < mu ? s1 : s2);
        return std::exp(-0.5 * t * t);
    };
    const double x = 1.056 * g(599.8, 37.9, 31.0) + 0.362 * g(442.0, 16.0, 26.7) - 0.065 * g(501.1, 20.4, 26.2);
    const double y = 0.821 * g(568.8, 46.9, 40.5) + 0.286 * g(530.9, 16.3, 31.1);
    const double z = 1.217 * g(437.0, 11.8, 36.0) + 0.681 * g(459.0, 26.0, 13.8);
    rgb[0] = std::max(0.0, 3.2406 * x - 1.5372 * y - 0.4986 * z);
    rgb[1] = std::max(0.0, -0.9689 * x + 1.8758 * y + 0.0415 * z);
    rgb[2] = std::max(0.0, 0.0557 * x - 0.2040 * y + 1.0570 * z);
}

struct Spectrum {
    double nm[kSpectral], rgb[kSpectral][3];
    Spectrum() {
        double sum[3] = {};
        for (int i = 0; i < kSpectral; i++) {
            nm[i] = 418 + (i + 0.5) * (265.0 / kSpectral);
            SpectrumRgb(nm[i], rgb[i]);
            for (int c = 0; c < 3; c++) sum[c] += rgb[i][c];
        }
        // Somadas, as amostras dão branco: onde o leque ainda está junto, a luz continua branca.
        for (auto& v : rgb)
            for (int c = 0; c < 3; c++) v[c] /= sum[c];
    }
};
const Spectrum& Spec() {
    static const Spectrum s;
    return s;
}

std::vector<Seg> BuildBeams(const Params& p, double angle) {
    std::vector<Seg> segs;
    const V2 center{kPrismX, kPrismZ};
    const double inr = kPrismR / 2;
    V2 normal[3];
    for (int i = 0; i < 3; i++) normal[i] = {std::cos(angle + i * 2 * kPi / 3), std::sin(angle + i * 2 * kPi / 3)};
    const double intensity = 0.42, sigma = 0.011, reach = 16.0;
    const V2 d{std::cos(kBeamDeg * kPi / 180.0), std::sin(kBeamDeg * kPi / 180.0)};
    const V2 start = center - d * reach;
    // Entrada: a maior distância entre as faces que o raio encara.
    double tIn = -1e9;
    int face = -1;
    for (int i = 0; i < 3; i++) {
        const double den = Dot(normal[i], d);
        if (den < -1e-9) {
            const double t = (inr - Dot(normal[i], start - center)) / den;
            if (t > tIn) {
                tIn = t;
                face = i;
            }
        }
    }
    if (face < 0) return segs;
    const V2 entry = start + d * tIn;
    auto toWall = [](V2 a, V2 dir, double limit, bool& wall) {
        wall = dir.z > 1e-6 && (kWallZ - a.z) / dir.z < limit;
        return a + dir * (wall ? (kWallZ - a.z) / dir.z : limit);
    };
    auto add = [&](V2 a, V2 b, const double rgb[3], double k, double growth, double halo, bool wall = false,
                   double fade = 0.0) {
        if (segs.size() >= kMaxSegs) return;
        Seg s{};
        s.ax = float(a.x);
        s.az = float(a.z);
        s.bx = float(b.x);
        s.bz = float(b.z);
        s.r = float(rgb[0] * k * p.light[0]);
        s.g = float(rgb[1] * k * p.light[1]);
        s.b = float(rgb[2] * k * p.light[2]);
        s.sigma = float(sigma);
        s.growth = float(growth);
        s.halo = float(halo);
        // Quanto a luz se perde na névoa por unidade; negativo: o segmento termina na parede.
        s.fade = float(std::max(fade, 1e-4)) * (wall ? -1.0f : 1.0f);
        s.len = float(std::sqrt(Dot(b - a, b - a)));
        segs.push_back(s);
    };
    const double white[3] = {1, 1, 1};
    const double cosIn = -Dot(d, normal[face]);
    const double nMid = IndexAt(550);
    // O raio que chega, e o pedaço refletido pela face de entrada (Fresnel).
    add(start, entry, white, intensity, 0.0, 0.08);
    const double rEntry = Fresnel(cosIn, 1.0, nMid);
    bool wallR;
    const V2 rEnd = toWall(entry, Reflect(d, normal[face]), reach, wallR);
    add(entry, rEnd, white, intensity * rEntry * 0.12, 0.004, 0.08, wallR, 0.05);

    // Cada comprimento de onda dentro do vidro, até sair (com reflexão interna total no caminho).
    const Spectrum& sp = Spec();
    V2 outDir[kSpectral];
    int outSeg[kSpectral];
    for (int s = 0; s < kSpectral; s++) {
        outSeg[s] = -1;
        const double n = IndexAt(sp.nm[s]);
        double k = intensity * (1 - Fresnel(cosIn, 1.0, n));
        V2 dir;
        if (!Refract(d, normal[face], 1.0 / n, dir)) continue;
        V2 pos = entry;
        int at = face;
        for (int hop = 0; hop < 4; hop++) {  // até 3 reflexões internas
            double tOut = 1e9;
            int exitFace = -1;
            for (int i = 0; i < 3; i++) {
                if (i == at) continue;
                const double den = Dot(normal[i], dir);
                if (den > 1e-9) {
                    const double t = (inr - Dot(normal[i], pos - center)) / den;
                    if (t < tOut) {
                        tOut = t;
                        exitFace = i;
                    }
                }
            }
            if (exitFace < 0) break;
            const V2 hit = pos + dir * tOut;
            add(pos, hit, sp.rgb[s], k * 0.7, 0.0, 0.1);
            V2 out;
            const V2 inward = normal[exitFace] * -1.0;
            if (Refract(dir, inward, n, out)) {
                k *= 1 - Fresnel(Dot(dir, normal[exitFace]), n, 1.0);
                outDir[s] = out;
                outSeg[s] = int(segs.size());
                bool wall;
                const V2 end = toWall(hit, out, reach, wall);
                add(hit, end, sp.rgb[s], k * 3.4, 0.0, 0.1, wall, 0.05);
                break;
            }
            dir = Reflect(dir, normal[exitFace]);
            pos = hit;
            at = exitFace;
        }
    }
    // O leque abre: cada raio de saída alarga com a distância, o bastante para encostar no vizinho e as
    // cores virarem uma faixa contínua, sem pente.
    for (int s = 0; s < kSpectral; s++) {
        if (outSeg[s] < 0) continue;
        double gap = 0.02;
        for (int o : {s - 1, s + 1}) {
            if (o < 0 || o >= kSpectral || outSeg[o] < 0) continue;
            gap = std::min(gap, std::acos(std::clamp(Dot(outDir[s], outDir[o]), -1.0, 1.0)));
        }
        segs[outSeg[s]].growth = float(std::clamp(gap * 0.65, 0.002, 0.03));
    }
    return segs;
}

// ---------------------------------------------------------------------------------------- shaders

const char kHlsl[] = R"HLSL(
cbuffer Frame : register(b0) {
    float3 camPos;  float tanHalf;
    float3 camRight; float aspect;
    float3 camUp;   float frameNo;
    float3 camFwd;  float rays;
    float2 sceneOrigin; float2 sceneSize;
    float2 fullSize; float segCount; float glowK;
    float2 prismC; float prismR; float prismH;
    float4 sideN[3];
    float3 bg;    float marker;
    float3 glass; float time;
    float3 light; float floorY;
    float4 beamY;
    float4 beamW;
    float wallZ; float beamH; float2 pad3;
};
cbuffer Segs : register(b1) { float4 seg[480]; };
cbuffer PassParams : register(b2) { float2 srcTexel; float2 dstSize; float karis; float3 pad2; };
Texture2D T0 : register(t0);
Texture2D T1 : register(t1);
Texture2D T2 : register(t2);  // a luz na parede (psWallLight), em coordenadas da parede
SamplerState Lin : register(s0);

float4 vs(uint id : SV_VertexID) : SV_Position {
    float2 p = float2((id << 1) & 2, id & 2);
    return float4(p * float2(2, -2) + float2(-1, 1), 0, 1);
}

float3 PixelRay(float2 px) {
    float2 ndc = (px - sceneOrigin) / sceneSize * 2.0 - 1.0;
    ndc.y = -ndc.y;
    return normalize(camFwd + ndc.x * tanHalf * aspect * camRight + ndc.y * tanHalf * camUp);
}

float2 ToScreen(float3 p, out bool ok) {
    float3 v = p - camPos;
    float z = dot(v, camFwd);
    ok = z > 0.05;
    float2 ndc = float2(dot(v, camRight) / (z * tanHalf * aspect), -dot(v, camUp) / (z * tanHalf));
    return sceneOrigin + (ndc * 0.5 + 0.5) * sceneSize;
}

// ------------------------------------------------------------------------------------ névoa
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
// Densidade do ar: um ruído lento que passa pelos feixes (a luz parece atravessar fumaça).
float Haze(float3 p) {
    float3 q = p * float3(1.3, 2.2, 1.3) + float3(time * 0.05, time * 0.011, time * 0.034);
    float n = 0.55 * Noise(q) + 0.3 * Noise(q * 2.07 + 5.1) + 0.15 * Noise(q * 4.13 + 9.7);
    return 0.55 + 0.9 * n;
}

// ------------------------------------------------------------------------------------ os feixes
// Do raio da câmera ao segmento: o vetor entre os pontos mais perto; s: onde no segmento.
float3 RaySeg(float3 ro, float3 rd, float3 a, float3 b, out float s, out float su) {
    float3 ab = b - a, ao = ro - a;
    float abab = dot(ab, ab), abrd = dot(ab, rd), aoab = dot(ao, ab), aord = dot(ao, rd);
    float den = abab - abrd * abrd;
    su = den > 1e-7 * abab ? (aoab - aord * abrd) / den : 0.5;
    s = saturate(su);
    float3 p = a + s * ab;
    float t = max(dot(p - ro, rd), 0);
    return ro + t * rd - p;
}

// Perfil vertical da lâmina: topo reto, bordas macias.
float VProf(float dv, float h) {
    float u = dv / h;
    return exp(-pow(u * u, 3.0));
}
// No leque a lâmina também abre na vertical com a distância (a luz diverge); a energia se espalha junto.
float BeamHAt(float growth, float along) { return beamH + (growth > 0 ? 0.05 * along : 0.0); }

// A lâmina de luz: fina na horizontal (sig), alta na vertical (beamH). O ponto mais perto é achado num
// espaço achatado em y, onde ela vira um tubo; a distância volta a ser medida em cada eixo.
float3 BeamsAt(float3 ro, float3 rd, float y) {
    float3 acc = 0;
    int n = (int)segCount;
    const float ky = 0.1;
    float3 ros = float3(ro.x, ro.y * ky, ro.z), rds = normalize(float3(rd.x, rd.y * ky, rd.z));
    [loop] for (int i = 0; i < n; i++) {
        float4 g0 = seg[i * 3], g1 = seg[i * 3 + 1], g2 = seg[i * 3 + 2];
        float s, su;
        float3 dv = RaySeg(ros, rds, float3(g0.x, y * ky, g0.y), float3(g0.z, y * ky, g0.w), s, su);
        float d2 = dot(dv.xz, dv.xz);
        float sig = g1.w + g2.x * s * g2.z;
        float sig2 = sig * sig;
        float hh = BeamHAt(g2.x, s * g2.z);
        float vp = VProf(dv.y / ky, hh) * beamH / hh;
        if (d2 > 64.0 * sig2 || vp < 1e-3) continue;
        // Degrau nas pontas (meia altura exatamente na ponta).
        float past = max(-su, su - 1.0) * g2.z;
        float cap = 0.5 - 0.5 * tanh(clamp(past / sig, -8.0, 8.0));  // tanh de número grande dá NaN
        float u = d2 / (2.0 * sig2);
        float core = exp(-u * u * 0.5) * 0.85 + exp(-u) * 0.15;
        float halo = g2.y * exp(-d2 / (12.5 * sig2));
        float fade = exp(-s * g2.z * abs(g2.w));  // g2.w: quanto a luz se perde na névoa por unidade
        acc += g1.rgb * (g1.w / sig) * (core + halo) * cap * fade * vp;
    }
    return acc;
}

float3 Beams(float3 ro, float3 rd) {
    float3 sum = 0;
    [loop] for (int k = 0; k < 3; k++) {
        float w = beamW[k];
        if (w <= 0.002) continue;
        sum += BeamsAt(ro, rd, beamY[k]) * w;
    }
    float t = abs(rd.y) > 1e-4 ? (beamY[0] - ro.y) / rd.y : 5.0;
    t = t > 0 ? min(t, 14.0) : 5.0;
    return sum * rays * Haze(ro + rd * t);
}

float4 psBeams(float4 pos : SV_Position) : SV_Target {
    float2 px = pos.xy * fullSize / dstSize;
    return float4(Beams(camPos, PixelRay(px)), 1);
}

// ------------------------------------------------------------------------------------ o estúdio
float3 PC() { return float3(prismC.x, 0, prismC.y); }
float3 PlaneN(int i) {
    return i < 3 ? float3(sideN[min(i, 2)].x, 0, sideN[min(i, 2)].y) : float3(0, i == 3 ? 1 : -1, 0);
}
float PlaneD(int i) { return i < 3 ? prismR * 0.5 : prismH; }

// O que o vidro reflete e deixa ver: escuro, com duas faixas altas de luz dos lados, uma fina atrás e
// uma luz grande em cima. São elas que desenham as linhas longas nas faces enquanto o prisma gira.
float3 Env(float3 d) {
    float up = saturate(d.y * 0.5 + 0.5);
    float3 c = bg * (0.2 + 0.7 * up);
    float a = atan2(d.x, d.z);
    float tall = smoothstep(-0.3, 0.05, d.y) * smoothstep(0.9, 0.55, d.y);
    c += glass * 2.6 * smoothstep(0.085, 0.04, abs(a - 2.3)) * tall;
    c += glass * 1.2 * smoothstep(0.11, 0.05, abs(a + 2.2)) * tall;
    c += light * 0.8 * smoothstep(0.05, 0.015, abs(a - 0.5)) * tall;
    c += glass * 0.05 * smoothstep(1.2, 0.0, abs(a)) * tall;
    c += (glass * 0.4 + light * 0.1) * pow(saturate(dot(d, normalize(float3(-0.55, 0.3, -0.75)))), 8.0);
    c += glass * 0.12 * pow(saturate(dot(d, normalize(float3(0.7, 0.2, -0.6)))), 3.0);
    float2 q = d.xz / max(d.y, 0.05);
    c += light * 0.0 * smoothstep(0.9, 0.3, abs(q.x - 0.15)) * smoothstep(0.7, 0.2, abs(q.y)) *
         smoothstep(0.25, 0.6, d.y);
    return lerp(c, bg * 0.1, smoothstep(0.0, -0.1, d.y));
}

// O fundo vazio: escuro em cima, uma névoa leve perto do horizonte.
float3 Void(float3 rd) {
    return bg * (0.3 + 1.4 * exp(-max(rd.y, 0.0) * 5.0));
}

// Um canhão de luz em cima do prisma, visto na névoa: um cone bem fraco.
float3 Cone(float3 ro, float3 rd, float tMax) {
    float3 o = ro - PC();
    float2 h = o.xz, v = rd.xz;
    float vv = max(dot(v, v), 1e-6);
    float t = clamp(-dot(h, v) / vv, 0.0, tMax);
    float3 p = o + rd * t;
    float y = p.y;
    float r = 0.35 + (3.2 - y) * 0.28;
    float a = exp(-dot(p.xz, p.xz) / (r * r)) * smoothstep(-prismH, 0.0, y) * smoothstep(3.2, 1.0, y);
    return (light * 0.6 + glass * 0.4) * a * 0.035;
}

float FootDist(float2 xz) {
    float2 o = xz - prismC;
    float m = -1e9;
    [unroll] for (int i = 0; i < 3; i++) m = max(m, dot(sideN[i].xy, o) - prismR * 0.5);
    return m;
}

// O chão: acrílico preto, uma poça de luz de cima e a sombra de contato do prisma.
float3 FloorBase(float3 F) {
    float2 o = F.xz - prismC;
    float pool = exp(-dot(o, o) / 3.2);
    float3 c = bg * 0.4 + (light * 0.03 + glass * 0.025) * pool;
    // Sombra de contato só em volta: embaixo do vidro a luz passa.
    float fd = FootDist(F.xz);
    c *= fd < 0 ? 0.3 : lerp(0.35, 1.0, smoothstep(0.0, 0.45, fd));  // embaixo do vidro: contato, escuro
    return lerp(bg * 0.3, c, smoothstep(0.0, 3.5, wallZ - F.z));
}

// A luz dos feixes que cai no chão embaixo deles (o arco-íris pintado de leve no acrílico).
float3 Spill(float3 F) {
    float3 acc = 0;
    int n = (int)segCount;
    [loop] for (int k = 0; k < 3; k++) {
        float w = beamW[k];
        if (w <= 0.002) continue;
        float h = beamY[k] - floorY;
        [loop] for (int i = 0; i < n; i++) {
            float4 g0 = seg[i * 3], g1 = seg[i * 3 + 1], g2 = seg[i * 3 + 2];
            float2 a = g0.xy, ab = g0.zw - g0.xy;
            float s = saturate(dot(F.xz - a, ab) / max(dot(ab, ab), 1e-6));
            float2 d = F.xz - (a + ab * s);
            float sig = g1.w + g2.x * s * g2.z;
            float spread = sig + 0.42 * h;
            acc += g1.rgb * w * (g1.w / spread) * exp(-dot(d, d) / (2.0 * spread * spread)) * exp(-s * g2.z * abs(g2.w));
        }
    }
    return acc * rays * 0.4;
}

// A parede do fundo: escura, uma luz rasante de cima, e onde o leque chega, o arco-íris pintado (largo,
// macio, com um halo). Os segmentos que terminam nela têm g2.w negativo.
static const float2 kWallX = float2(-8.0, 10.0);  // o trecho da parede guardado na textura
static const float kWallTop = 5.0;
float3 WallLight(float3 W) {
    float3 acc = 0;
    int n = (int)segCount;
    [loop] for (int k = 0; k < 3; k++) {
        float w = beamW[k];
        if (w <= 0.002) continue;
        [loop] for (int i = 0; i < n; i++) {
            float4 g1 = seg[i * 3 + 1], g2 = seg[i * 3 + 2];
            if (g2.w >= 0) continue;
            float4 g0 = seg[i * 3];
            float sig = g1.w + g2.x * g2.z;
            float dx = W.x - g0.z;
            float e = g1.w / sig * exp(-g2.z * abs(g2.w));
            float hh = BeamHAt(g2.x, g2.z);
            float spot = exp(-dx * dx / (2.0 * sig * sig)) * VProf(W.y - beamY[k], hh) * beamH / hh;
            float gs = sig + 0.12;
            float glow = exp(-dx * dx / (2.0 * gs * gs)) * exp(-pow((W.y - beamY[k]) / (hh + 0.15), 2.0));
            acc += g1.rgb * w * e * (spot + glow * 0.05);
        }
    }
    return acc * rays * 3.0;
}

float3 Wall(float3 W) {
    float h = max(W.y - floorY, 0.0);
    float3 c = lerp(bg * 0.3, bg * (0.3 + 0.6 * exp(-h * 0.5)), smoothstep(0.0, 1.2, h));
    float2 uv = float2((W.x - kWallX.x) / (kWallX.y - kWallX.x), 1.0 - h / kWallTop);
    return c + T2.SampleLevel(Lin, saturate(uv), 0).rgb;
}

float4 psWallLight(float4 pos : SV_Position) : SV_Target {
    float2 uv = pos.xy / dstSize;
    float3 W = float3(lerp(kWallX.x, kWallX.y, uv.x), floorY + (1.0 - uv.y) * kWallTop, wallZ);
    return float4(WallLight(W), 1);
}

// ------------------------------------------------------------------------------------ o vidro
bool Prism(float3 ro, float3 rd, out float tN, out int fN) {
    tN = -1e9; fN = 0;
    float tF = 1e9;
    float3 o = ro - PC();
    [loop] for (int i = 0; i < 5; i++) {
        float3 n = PlaneN(i);
        float den = dot(n, rd), dist = dot(n, o) - PlaneD(i);
        if (abs(den) < 1e-7) { if (dist > 0) return false; continue; }
        float t = -dist / den;
        if (den < 0) { if (t > tN) { tN = t; fN = i; } }
        else tF = min(tF, t);
    }
    return tN < tF && tN > 1e-4;
}

float FresnelS(float c) { return 0.04 + 0.96 * pow(1.0 - saturate(c), 5.0); }

// Arestas polidas: perto da aresta a normal gira para a bissetriz das duas faces (um arredondado de
// 1,6 cm), e é aí que a luz do estúdio desenha um fio claro.
float3 BevelNormal(float3 p, int f, out float edge) {
    float3 o = p - PC();
    float3 n1 = PlaneN(f), n2 = n1;
    float m2 = 1e9;
    [loop] for (int i = 0; i < 5; i++) {
        if (i == f) continue;
        float d = PlaneD(i) - dot(PlaneN(i), o);
        if (d < m2) { m2 = d; n2 = PlaneN(i); }
    }
    float k = saturate(1.0 - m2 / 0.024);
    edge = k;
    float a = 1.0 - sqrt(saturate(1.0 - k * k));
    return normalize(lerp(n1, normalize(n1 + n2), a));
}

// O que sai do vidro: o chão (com o reflexo, quando já existe) ou o estúdio.
// Para um raio qualquer: chão ou parede, o que vier primeiro (t), ou -1.
float HitRoom(float3 p, float3 d, out bool isWall) {
    float tf = d.y < -1e-4 ? (floorY - p.y) / d.y : 1e9;
    float tw = d.z > 1e-4 ? (wallZ - p.z) / d.z : 1e9;
    isWall = tw < tf;
    float t = min(tf, tw);
    return t < 1e8 ? t : -1.0;
}

float3 Behind(float3 p, float3 d, bool useTex) {
    bool isWall;
    float th = HitRoom(p, d, isWall);
    if (th > 0 && isWall) return lerp(Wall(p + d * th), Env(d), 0.35);
    if (d.y < -1e-3) {
        float3 F = p + d * ((floorY - p.y) / d.y);
        float3 c = FloorBase(F);
        if (useTex && FootDist(F.xz) > 0) {
            bool ok;
            float2 sp = ToScreen(F, ok);
            if (ok) c += T1.SampleLevel(Lin, sp / fullSize, 0.5).rgb;
        }
        return c;
    }
    // Para cima e para trás (o estúdio atrás da câmera, visto pelo fundo do vidro): bem mais escuro.
    return Env(d) * (th < 0 ? 0.3 : 1.0);
}

// Um comprimento de onda dentro do prisma: a cada face, parte sai (Fresnel) e parte volta para dentro,
// até 4 vezes. O vidro tinge de leve com a distância.
float Inside(float3 p, float3 d, float n, float absorb, int ch, bool useTex) {
    float c = 0, k = 1.0;
    [loop] for (int b = 0; b < 4; b++) {
        float tE = 1e9;
        int fE = 0;
        [loop] for (int i = 0; i < 5; i++) {
            float3 nI = PlaneN(i);
            float den = dot(nI, d);
            if (den > 1e-5) {
                float t = (PlaneD(i) - dot(nI, p - PC())) / den;
                if (t < tE) { tE = t; fE = i; }
            }
        }
        if (tE > 1e8) break;
        p += d * tE;
        k *= exp(-tE * absorb);
        float3 nO = PlaneN(fE);
        float3 r = refract(d, -nO, n);
        if (dot(r, r) > 0.5) {
            float F = FresnelS(dot(r, nO));
            c += k * (1.0 - F) * Behind(p, r, useTex)[ch];
            k *= F;
        }
        d = reflect(d, -nO);
    }
    return c;
}

float3 Glass(float3 ro, float3 rd, float tN, int fN, bool useTex) {
    float3 p = ro + rd * tN;
    float edge;
    float3 n = BevelNormal(p, fN, edge);
    float F = FresnelS(dot(-rd, n));
    float3 col = Env(reflect(rd, n)) * F;
    // Dispersão dentro do vidro: cada canal com o seu índice (franjas de cor nas arestas e na luz refratada).
    const float3 eta = float3(1.508, 1.52, 1.538);
    float3 absorb = (1.0 - glass) * 0.45 + 0.02;
    float3 t = 0;
    [unroll] for (int ch = 0; ch < 3; ch++) {
        float3 d = refract(rd, n, 1.0 / eta[ch]);
        if (dot(d, d) > 0.5) t[ch] = Inside(p, d, eta[ch], absorb[ch], ch, useTex);
    }
    return col + (1.0 - F) * t + glass * 0.22 * edge * edge;
}

// ------------------------------------------------------------------------------------ passos
// O chão, em um quarto da resolução (sai desfocado de qualquer jeito): o reflexo (o prisma e os feixes espelhados) e a luz que cai dos feixes.
// Depois ganha mipmaps: o reflexo sai desfocado como num acrílico de verdade.
float4 psFloor(float4 pos : SV_Position) : SV_Target {
    float2 px = pos.xy * fullSize / dstSize;
    float3 rd = PixelRay(px);
    if (rd.y > -1e-4) return 0;
    float t = (floorY - camPos.y) / rd.y;
    float3 F = camPos + rd * t;
    float3 rm = float3(rd.x, -rd.y, rd.z);
    float tN; int fN;
    float3 refl;
    bool isWall;
    float tw = HitRoom(F, rm, isWall);
    if (Prism(F, rm, tN, fN)) refl = Glass(F, rm, tN, fN, false);
    else refl = tw > 0 && isWall ? Wall(F + rm * tw) : Void(rm);
    refl *= 0.8;
    refl += Beams(F, rm);
    return float4(refl * FresnelS(-rd.y) * 0.45 + Spill(F), 1);
}

float3 Shade(float2 px, float3 floorTex) {
    float3 rd = PixelRay(px);
    float tN; int fN;
    if (Prism(camPos, rd, tN, fN)) return Glass(camPos, rd, tN, fN, true);
    bool isWall;
    float t = HitRoom(camPos, rd, isWall);
    if (t < 0) return Void(rd);
    float3 P = camPos + rd * t;
    // O canto entre chão e parede some numa curva de luz (como um fundo infinito de estúdio).
    // Chão e parede chegam ao mesmo escuro perto do canto: um fundo infinito, sem linha.
    return isWall ? Wall(P) : FloorBase(P) + floorTex * smoothstep(0.0, 2.5, wallZ - P.z);
}

float4 psScene(float4 pos : SV_Position) : SV_Target {
    float2 uv = pos.xy / dstSize;
    float3 beams = T0.SampleLevel(Lin, uv, 0).rgb;
    float3 fl = T1.SampleLevel(Lin, uv, 1.4).rgb;
    // 4 amostras só onde o prisma pode estar (as arestas); o resto, uma.
    float3 rd = PixelRay(pos.xy), o = PC() - camPos;
    float along = dot(o, rd);
    float miss = dot(o, o) - along * along;
    float r = sqrt(prismR * prismR * 0.25 + prismH * prismH) + 0.08;
    float3 c;
    bool cw;
    float tMax = HitRoom(camPos, rd, cw);
    if (tMax < 0) tMax = 30.0;
    float3 cone = Cone(camPos, rd, tMax);
    if (miss < r * r) {
        static const float2 off[4] = { float2(-0.125, -0.375), float2(0.375, -0.125), float2(0.125, 0.375), float2(-0.375, 0.125) };
        c = 0;
        [unroll] for (int i = 0; i < 4; i++) c += Shade(pos.xy + off[i], fl);
        c *= 0.25;
    } else c = Shade(pos.xy, fl);
    return float4(c + beams + cone, 1);
}

float Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }

float4 psDown(float4 pos : SV_Position) : SV_Target {
    float2 uv = pos.xy / dstSize, t = srcTexel;
    float3 a = T0.SampleLevel(Lin, uv + t * float2(-2, -2), 0).rgb;
    float3 b = T0.SampleLevel(Lin, uv + t * float2( 0, -2), 0).rgb;
    float3 c = T0.SampleLevel(Lin, uv + t * float2( 2, -2), 0).rgb;
    float3 d = T0.SampleLevel(Lin, uv + t * float2(-1, -1), 0).rgb;
    float3 e = T0.SampleLevel(Lin, uv + t * float2( 1, -1), 0).rgb;
    float3 f = T0.SampleLevel(Lin, uv + t * float2(-2,  0), 0).rgb;
    float3 g = T0.SampleLevel(Lin, uv, 0).rgb;
    float3 h = T0.SampleLevel(Lin, uv + t * float2( 2,  0), 0).rgb;
    float3 i = T0.SampleLevel(Lin, uv + t * float2(-1,  1), 0).rgb;
    float3 j = T0.SampleLevel(Lin, uv + t * float2( 1,  1), 0).rgb;
    float3 k = T0.SampleLevel(Lin, uv + t * float2(-2,  2), 0).rgb;
    float3 l = T0.SampleLevel(Lin, uv + t * float2( 0,  2), 0).rgb;
    float3 m = T0.SampleLevel(Lin, uv + t * float2( 2,  2), 0).rgb;
    float3 g0 = (d + e + i + j) * 0.25, g1 = (a + b + f + g) * 0.25, g2 = (b + c + g + h) * 0.25;
    float3 g3 = (f + g + k + l) * 0.25, g4 = (g + h + l + m) * 0.25;
    float w0 = 0.5, w1 = 0.125, w2 = 0.125, w3 = 0.125, w4 = 0.125;
    if (karis > 0.5) {
        w0 /= 1 + Luma(g0); w1 /= 1 + Luma(g1); w2 /= 1 + Luma(g2); w3 /= 1 + Luma(g3); w4 /= 1 + Luma(g4);
    }
    float3 r = (g0 * w0 + g1 * w1 + g2 * w2 + g3 * w3 + g4 * w4) / (w0 + w1 + w2 + w3 + w4);
    return float4(r, 1);
}

float4 psUp(float4 pos : SV_Position) : SV_Target {
    float2 uv = pos.xy / dstSize, t = srcTexel;
    float3 r = T0.SampleLevel(Lin, uv, 0).rgb * 4.0;
    r += (T0.SampleLevel(Lin, uv + float2(t.x, 0), 0).rgb + T0.SampleLevel(Lin, uv - float2(t.x, 0), 0).rgb +
          T0.SampleLevel(Lin, uv + float2(0, t.y), 0).rgb + T0.SampleLevel(Lin, uv - float2(0, t.y), 0).rgb) * 2.0;
    r += T0.SampleLevel(Lin, uv + t, 0).rgb + T0.SampleLevel(Lin, uv - t, 0).rgb +
         T0.SampleLevel(Lin, uv + float2(t.x, -t.y), 0).rgb + T0.SampleLevel(Lin, uv + float2(-t.x, t.y), 0).rgb;
    return float4(r / 16.0, 1);
}

// Tonemap neutro da Khronos: o brilho forte vira branco sem torcer a cor do arco-íris.
float3 Neutral(float3 c) {
    const float start = 0.76, desat = 0.15;
    float x = min(c.r, min(c.g, c.b));
    c -= x < 0.08 ? x - 6.25 * x * x : 0.04;
    float peak = max(c.r, max(c.g, c.b));
    if (peak < start) return c;
    const float d = 1.0 - start;
    float np = 1.0 - d * d / (peak + d - start);
    c *= np / peak;
    float g = 1.0 - 1.0 / (desat * (peak - np) + 1.0);
    return lerp(c, np.xxx, g);
}
float3 ToSrgb(float3 c) { return c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1.0 / 2.4) - 0.055; }
float Hash(float2 p) {
    p = frac(p * float2(443.897, 441.423));
    p += dot(p, p.yx + 19.19);
    return frac((p.x + p.y) * p.x);
}

float4 psFinal(float4 pos : SV_Position) : SV_Target {
    float2 uv = pos.xy / dstSize;
    float2 sc = (pos.xy - sceneOrigin) / sceneSize - 0.5;
    // Lente: uma aberração cromática bem leve nas bordas e a vinheta.
    float2 ca = sc * dot(sc, sc) * 5.0 / dstSize;
    float3 hdr = float3(T0.SampleLevel(Lin, uv + ca, 0).r, T0.SampleLevel(Lin, uv, 0).g, T0.SampleLevel(Lin, uv - ca, 0).b);
    hdr += T1.SampleLevel(Lin, uv, 0).rgb * glowK;
    hdr *= 1.0 - 0.5 * smoothstep(0.2, 0.75, length(sc * float2(1.0, 0.8)));
    float3 s = ToSrgb(saturate(Neutral(hdr)));
    // Grão de filme bem fino + pontilhado triangular, novos a cada quadro.
    float2 q = pos.xy + float2(fmod(frameNo, 64.0) * 17.0, fmod(frameNo, 61.0) * 29.0);
    float n = (Hash(q) + Hash(q + 71.3) - 1.0) * (1.0 / 255.0 + 0.010 * Luma(s));
    float2 mq = pos.xy - (sceneOrigin + float2(sceneSize.x * 0.5 - 40.0, sceneSize.y - 95.0));
    if (marker > 0.5 && mq.x >= 0 && mq.x < 80.0 && mq.y >= 0 && mq.y < 10.0) {
        float bit = fmod(floor(fmod(frameNo, 256.0) / exp2(7.0 - floor(mq.x / 10.0))), 2.0);
        return float4(bit.xxx, 1);
    }
    return float4(s + n, 1);
}
)HLSL";

struct FrameCb {
    float camPos[3], tanHalf;
    float camRight[3], aspect;
    float camUp[3], frameNo;
    float camFwd[3], rays;
    float sceneOrigin[2], sceneSize[2];
    float fullSize[2], segCount, glowK;
    float prismC[2], prismR, prismH;
    float sideN[3][4];
    float bg[3], marker;
    float glass[3], time;
    float light[3], floorY;
    float beamY[4];
    float beamW[4];
    float wallZ, beamH, pad3[2];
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

constexpr int kBloomLevels = 6;

struct Gpu {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> psBeams, psFloor, psWall, psScene, psDown, psUp, psFinal;
    ComPtr<ID3D11Buffer> cbFrame, cbSegs, cbPass;
    ComPtr<ID3D11SamplerState> lin;
    ComPtr<ID3D11BlendState> add;
    Tex beams, floor, wall, scene, out, bloom[kBloomLevels];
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
    // Compilar os shaders leva ~5 s: o resultado fica guardado em cache\<entrada>-<hash do código>.cso,
    // ao lado do exe. Código novo, hash novo: compila uma vez (o build-fundo.sh já faz isso com --preparar).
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
        // Grava numa cópia temporária e troca: duas cópias do programa não leem um arquivo pela metade.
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
    g.dev->CreateVertexShader(blob.data(), blob.size(), nullptr, &g.vs);
    struct {
        const char* name;
        ComPtr<ID3D11PixelShader>* ps;
    } list[] = {{"psBeams", &g.psBeams}, {"psFloor", &g.psFloor}, {"psWallLight", &g.psWall}, {"psScene", &g.psScene}, {"psDown", &g.psDown}, {"psUp", &g.psUp},
                {"psFinal", &g.psFinal}};
    for (auto& e : list) {
        if (FAILED(hr = build(e.name, "ps_5_0", blob))) return hr;
        if (FAILED(hr = g.dev->CreatePixelShader(blob.data(), blob.size(), nullptr, &*e.ps)))
            return hr;
    }
    auto cb = [&](UINT size, ComPtr<ID3D11Buffer>& b) {
        D3D11_BUFFER_DESC d{size, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER};
        return g.dev->CreateBuffer(&d, nullptr, &b);
    };
    if (FAILED(hr = cb(sizeof(FrameCb), g.cbFrame)) || FAILED(hr = cb(kMaxSegs * 3 * 16, g.cbSegs)) ||
        FAILED(hr = cb(sizeof(PassCb), g.cbPass)))
        return hr;
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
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

HRESULT GpuResize(Gpu& g, int w, int h) {
    if (g.w == w && g.h == h && g.out.tex) return S_OK;
    g.w = w;
    g.h = h;
    HRESULT hr;
    const DXGI_FORMAT hdr = DXGI_FORMAT_R16G16B16A16_FLOAT;
    if (FAILED(hr = MakeTex(g, g.beams, (w + 1) / 2, (h + 1) / 2, hdr))) return hr;
    if (FAILED(hr = MakeTex(g, g.floor, (w + 3) / 4, (h + 3) / 4, hdr, 4))) return hr;
    if (FAILED(hr = MakeTex(g, g.wall, 768, 224, hdr))) return hr;
    if (FAILED(hr = MakeTex(g, g.scene, w, h, hdr))) return hr;
    if (FAILED(hr = MakeTex(g, g.out, w, h, DXGI_FORMAT_B8G8R8A8_UNORM))) return hr;
    int bw = w, bh = h;
    for (auto& level : g.bloom) {
        bw = std::max(1, (bw + 1) / 2);
        bh = std::max(1, (bh + 1) / 2);
        if (FAILED(hr = MakeTex(g, level, bw, bh, hdr))) return hr;
    }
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
          const Tex* src, float karis, bool additive, ID3D11ShaderResourceView* c = nullptr) {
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
    ID3D11ShaderResourceView* srvs[3] = {a, b, c};
    g.ctx->PSSetShaderResources(0, 3, srvs);
    g.ctx->PSSetShader(ps, nullptr, 0);
    g.ctx->Draw(3, 0);
    ID3D11ShaderResourceView* none[3] = {};
    g.ctx->PSSetShaderResources(0, 3, none);
}

void Render(Gpu& g, const Params& p, double angle, const View& view, double seconds) {
    angle += kRot;
    // Câmera de estúdio: baixa, lente longa, olhando o prisma em pé no chão. Ela passeia devagar (um
    // seno lento pelo tempo do quadro), o bastante para o reflexo no chão e no vidro mudarem.
    const float drift = float(std::sin(seconds * 2 * kPi / 53.0)), lift = float(std::sin(seconds * 2 * kPi / 37.0));
    const float pos[3] = {-0.3f + 0.35f * drift, 2.1f + 0.08f * lift, -6.2f}, target[3] = {0.45f, 0.0f, 1.4f};
    float fwd[3] = {target[0] - pos[0], target[1] - pos[1], target[2] - pos[2]};
    const float fl = std::sqrt(fwd[0] * fwd[0] + fwd[1] * fwd[1] + fwd[2] * fwd[2]);
    for (float& v : fwd) v /= fl;
    float right[3] = {fwd[2], 0, -fwd[0]};
    const float rl = std::sqrt(right[0] * right[0] + right[2] * right[2]);
    right[0] /= rl;
    right[2] /= rl;
    const float up[3] = {fwd[1] * right[2] - fwd[2] * right[1], fwd[2] * right[0] - fwd[0] * right[2],
                         fwd[0] * right[1] - fwd[1] * right[0]};
    FrameCb f{};
    std::copy(pos, pos + 3, f.camPos);
    std::copy(right, right + 3, f.camRight);
    std::copy(up, up + 3, f.camUp);
    std::copy(fwd, fwd + 3, f.camFwd);
    f.tanHalf = std::tan(14.0f * float(kPi) / 180.0f);
    f.aspect = view.w / view.h;
    f.frameNo = float(g.frame % 100000);
    f.rays = p.rays;
    f.sceneOrigin[0] = view.originX;
    f.sceneOrigin[1] = view.originY;
    f.sceneSize[0] = view.w;
    f.sceneSize[1] = view.h;
    f.fullSize[0] = float(g.w);
    f.fullSize[1] = float(g.h);
    f.glowK = 0.06f * p.glow;
    f.prismC[0] = kPrismX;
    f.prismC[1] = kPrismZ;
    f.prismR = kPrismR;
    f.prismH = kPrismH;
    for (int i = 0; i < 3; i++) {
        f.sideN[i][0] = float(std::cos(angle + i * 2 * kPi / 3));
        f.sideN[i][1] = float(std::sin(angle + i * 2 * kPi / 3));
    }
    std::copy(p.bg, p.bg + 3, f.bg);
    static const bool marker = GetEnvironmentVariableW(L"LVFUNDO_MARCADOR", nullptr, 0) > 0;
    f.marker = marker ? 1.0f : 0.0f;
    std::copy(p.glass, p.glass + 3, f.glass);
    std::copy(p.light, p.light + 3, f.light);
    f.time = float(std::fmod(seconds, 10000.0));
    f.floorY = -kPrismH;
    f.wallZ = kWallZ;
    f.beamH = kBeamH;
    // Os feixes: um no meio e, com 2 ou 3, outros acima e abaixo (a mesma trajetória, outra altura).
    f.beamY[0] = 0.0f;
    f.beamY[1] = -0.42f;
    f.beamY[2] = 0.42f;
    f.beamW[0] = 1.0f;
    f.beamW[1] = std::clamp(p.beams - 1.0f, 0.0f, 1.0f) * 0.3f;
    f.beamW[2] = std::clamp(p.beams - 2.0f, 0.0f, 1.0f) * 0.3f;
    const std::vector<Seg> segs = BuildBeams(p, angle);
    f.segCount = float(segs.size());
    g.ctx->UpdateSubresource(g.cbFrame.Get(), 0, nullptr, &f, 0, 0);
    // Buffer de constantes: sempre inteiro (o D3D11 não atualiza só um pedaço).
    static Seg all[kMaxSegs];
    std::fill(std::begin(all), std::end(all), Seg{});
    std::copy(segs.begin(), segs.end(), all);
    g.ctx->UpdateSubresource(g.cbSegs.Get(), 0, nullptr, all, 0, 0);

    g.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    g.ctx->IASetInputLayout(nullptr);
    g.ctx->VSSetShader(g.vs.Get(), nullptr, 0);
    ID3D11Buffer* cbs[3] = {g.cbFrame.Get(), g.cbSegs.Get(), g.cbPass.Get()};
    g.ctx->PSSetConstantBuffers(0, 3, cbs);
    g.ctx->PSSetSamplers(0, 1, g.lin.GetAddressOf());

    auto mark = [&](int i) {
        if (g.stamp[i]) g.ctx->End(g.stamp[i].Get());
    };
    mark(0);
    Pass(g, g.psBeams.Get(), g.beams, nullptr, nullptr, nullptr, 0, false);
    mark(1);
    Pass(g, g.psWall.Get(), g.wall, nullptr, nullptr, nullptr, 0, false);
    mark(2);
    Pass(g, g.psFloor.Get(), g.floor, nullptr, nullptr, nullptr, 0, false, g.wall.srv.Get());
    g.ctx->GenerateMips(g.floor.srv.Get());
    mark(3);
    Pass(g, g.psScene.Get(), g.scene, g.beams.srv.Get(), g.floor.srv.Get(), nullptr, 0, false, g.wall.srv.Get());
    mark(4);
    // Bloom: desce em 6 níveis (o primeiro com a média de Karis, sem vaga-lumes) e sobe somando.
    Pass(g, g.psDown.Get(), g.bloom[0], g.scene.srv.Get(), nullptr, &g.scene, 1, false);
    for (int i = 1; i < kBloomLevels; i++)
        Pass(g, g.psDown.Get(), g.bloom[i], g.bloom[i - 1].srv.Get(), nullptr, &g.bloom[i - 1], 0, false);
    for (int i = kBloomLevels - 2; i >= 0; i--)
        Pass(g, g.psUp.Get(), g.bloom[i], g.bloom[i + 1].srv.Get(), nullptr, &g.bloom[i + 1], 0, true);
    mark(5);
    Pass(g, g.psFinal.Get(), g.out, g.scene.srv.Get(), g.bloom[0].srv.Get(), nullptr, 0, false);
    mark(6);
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
bool g_childGone, g_reattach, g_quit, g_locked, g_displayOff, g_settingsChanged;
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
        case WM_ENDSESSION:
            g_quit = true;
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

int Headless(const wchar_t* png, double angleDeg, int w, int h, bool bench) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Gpu g;
    HRESULT hr = GpuInit(g);
    if (SUCCEEDED(hr)) hr = GpuResize(g, w, h);
    if (FAILED(hr)) {
        Log(L"GPU: 0x%08lX", static_cast<unsigned long>(hr));
        return 1;
    }
    const Params p = ReadParams();
    const View view{0, 0, float(w), float(h)};
    if (png) {
        Render(g, p, angleDeg * kPi / 180.0, view, 9.0);
        if (!SavePng(g, png)) {
            Log(L"não gravei %ls", png);
            return 1;
        }
        Log(L"foto: %ls (%dx%d, %.0f graus, %zu segmentos de luz)", png, w, h, angleDeg,
            BuildBeams(p, angleDeg * kPi / 180.0 + kRot).size());
    }
    if (bench) {
        // Tempo de GPU por quadro (consultas de tempo), com o prisma girando.
        D3D11_QUERY_DESC qd{D3D11_QUERY_TIMESTAMP_DISJOINT};
        ComPtr<ID3D11Query> disjoint, t0, t1;
        g.dev->CreateQuery(&qd, &disjoint);
        qd.Query = D3D11_QUERY_TIMESTAMP;
        g.dev->CreateQuery(&qd, &t0);
        g.dev->CreateQuery(&qd, &t1);
        std::vector<double> ms;
        double part[6] = {};
        for (auto& q : g.stamp) g.dev->CreateQuery(&qd, &q);
        for (int i = 0; i < 240; i++) {
            g.ctx->Begin(disjoint.Get());
            g.ctx->End(t0.Get());
            Render(g, p, i * 0.02, view, i / 180.0);
            g.ctx->End(t1.Get());
            g.ctx->End(disjoint.Get());
            D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj{};
            while (g.ctx->GetData(disjoint.Get(), &dj, sizeof(dj), 0) == S_FALSE) SwitchToThread();
            UINT64 a = 0, b = 0;
            g.ctx->GetData(t0.Get(), &a, sizeof(a), 0);
            g.ctx->GetData(t1.Get(), &b, sizeof(b), 0);
            if (!dj.Disjoint && i >= 20) {
                ms.push_back((b - a) * 1000.0 / dj.Frequency);
                UINT64 st[7] = {};
                for (int k = 0; k < 7; k++) g.ctx->GetData(g.stamp[k].Get(), &st[k], sizeof(UINT64), 0);
                for (int k = 0; k < 6; k++) part[k] += (st[k + 1] - st[k]) * 1000.0 / dj.Frequency / 220.0;
            }
        }
        std::sort(ms.begin(), ms.end());
        double sum = 0;
        for (double v : ms) sum += v;
        Log(L"GPU por quadro (%dx%d): média %.2f ms, mediana %.2f, pior %.2f (o quadro tem 5,56 ms)", w, h,
            sum / ms.size(), ms[ms.size() / 2], ms.back());
        Log(L"  passos: feixes %.2f · parede %.2f · chão %.2f · cena %.2f · bloom %.2f · final %.2f ms", part[0],
            part[1], part[2], part[3], part[4], part[5]);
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

    Gpu g;
    HRESULT hr = GpuInit(g);
    if (FAILED(hr)) {
        Fail(L"GPU (D3D11 + shaders)", __LINE__, hr);
        return 1;
    }
    Presenter pr;
    Settings settings;
    settings.Load(NowMs(), false);
    LvFrameMeter meter;
    double angle = 0.6, phase = 0, seconds = 0, last = NowMs(), lastReport = NowMs(), nextAttach = 0, enterT0 = 0;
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
        }
        if (g_reattach || g_childGone || (attached && !IsWindow(g_child))) {
            g_reattach = false;
            g_childGone = false;
            attached = false;
            nextAttach = now + 300;  // o Explorer novo precisa de um instante para criar o Progman
        }
        if (!attached && now >= nextAttach) {
            attached = Attach(pr, g);
            if (!attached) {
                nextAttach = now + std::min(5000.0, 500.0 * (1 << std::min(failures, 4)));
                if (++failures == 20) Fail(L"sem área de trabalho para entrar", __LINE__, E_FAIL);
            } else {
                failures = 0;
                enterT0 = NowMs();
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
        Params p = settings.At(t);
        // Entrada: a luz e as bordas acendem em 900 ms, devagar-rápido-devagar, sobre o fundo escuro.
        const float in = EaseInOutCubic(float((t - enterT0) / 900.0));
        p.rays *= in;
        for (float& c : p.glass) c *= in;
        // Balanço: o prisma vai e volta na faixa onde o leque abre (kSwingMid ± kSwingAmp), num seno:
        // devagar nas pontas, sem passar do ponto. Uma ida e volta por "segundos por volta". Giro
        // inteiro: o ângulo só cresce.
        phase = std::fmod(phase + dt / 1000.0 * p.speed, 2 * kPi);
        angle = p.swing ? (kSwingMid + kSwingAmp * std::sin(phase)) * kPi / 180.0 : phase;
        seconds += dt / 1000.0;
        Render(g, p, angle, PrimaryView(g.w, g.h), seconds);
        hr = CopyAndPresent(g, pr);
        meter.End();
        if (FAILED(hr) || g.dev->GetDeviceRemovedReason() != S_OK) {
            // Driver novo ou a GPU reiniciou: refaz tudo.
            Fail(L"quadro", __LINE__, FAILED(hr) ? hr : g.dev->GetDeviceRemovedReason());
            pr.Reset();
            pr = Presenter{};
            if (FAILED(hr = GpuInit(g))) {
                Fail(L"GPU de novo", __LINE__, hr);
                Sleep(1000);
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
    double angle = -3;
    int w = 1920, h = 1080;
    bool bench = false, quit = false, visible = false, prepare = false;
    for (int i = 1; i < argc; i++) {
        if (!wcscmp(argv[i], L"--foto") && i + 1 < argc) png = argv[++i];
        else if (!wcscmp(argv[i], L"--angulo") && i + 1 < argc) angle = _wtof(argv[++i]);
        else if (!wcscmp(argv[i], L"--tamanho") && i + 1 < argc) swscanf(argv[++i], L"%dx%d", &w, &h);
        else if (!wcscmp(argv[i], L"--medir")) bench = true;
        else if (!wcscmp(argv[i], L"--sair")) quit = true;
        else if (!wcscmp(argv[i], L"--visivel")) visible = true;
        else if (!wcscmp(argv[i], L"--preparar")) prepare = true;
    }
    if (png || bench) return Headless(png, angle, std::clamp(w, 64, 8192), std::clamp(h, 64, 8192), bench);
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
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        // Já está rodando. Uma cópia de teste (tools/test/fundo.py) espera a anterior terminar de sair:
        // a janela some antes do processo soltar a trava.
        const bool test = GetEnvironmentVariableW(L"LVFUNDO_MARCADOR", nullptr, 0) > 0;
        const DWORD r = test ? WaitForSingleObject(single, 5000) : WAIT_TIMEOUT;
        if (r != WAIT_OBJECT_0 && r != WAIT_ABANDONED) return 0;
    }
    const int code = Run();
    if (single) CloseHandle(single);
    return code;
}
