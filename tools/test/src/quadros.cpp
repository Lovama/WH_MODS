// quadros.exe <x0> <y0> <x1> <y1> <ms> <saída.bin>
// Grava cada quadro que o DWM compõe (Duplicação da Área de Trabalho do DXGI, no ritmo do monitor)
// durante <ms>: para cada um, o tempo (ms, double, desde o início) e a região reduzida a 32×32 em cinza
// (1024 bytes). O animacao.py lê o arquivo e julga a curva. Janelas com WDA_EXCLUDEFROMCAPTURE não
// aparecem (a duplicação respeita isso). Só o monitor principal.
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <cstdio>
#include <cstdlib>
#include <vector>

template <class T> struct Ptr {
    T* p = nullptr;
    ~Ptr() { if (p) p->Release(); }
    T** operator&() { return &p; }
    T* operator->() { return p; }
    operator T*() { return p; }
};

int wmain(int argc, wchar_t** argv) {
    if (argc < 7) {
        fwprintf(stderr, L"uso: quadros.exe x0 y0 x1 y1 ms saida.bin\n");
        return 2;
    }
    const int x0 = _wtoi(argv[1]), y0 = _wtoi(argv[2]), x1 = _wtoi(argv[3]), y1 = _wtoi(argv[4]);
    const int ms = _wtoi(argv[5]);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    Ptr<ID3D11Device> dev;
    Ptr<ID3D11DeviceContext> ctx;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev,
                                 nullptr, &ctx))) {
        fwprintf(stderr, L"sem D3D11\n");
        return 1;
    }
    Ptr<IDXGIDevice> dxgi;
    dev->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&dxgi));
    Ptr<IDXGIAdapter> adapter;
    dxgi->GetAdapter(&adapter);
    Ptr<IDXGIOutput> output;
    if (FAILED(adapter->EnumOutputs(0, &output))) {
        fwprintf(stderr, L"sem monitor\n");
        return 1;
    }
    Ptr<IDXGIOutput1> output1;
    output->QueryInterface(__uuidof(IDXGIOutput1), reinterpret_cast<void**>(&output1));
    Ptr<IDXGIOutputDuplication> dup;
    HRESULT hr = output1->DuplicateOutput(dev, &dup);
    if (FAILED(hr)) {
        fwprintf(stderr, L"DuplicateOutput falhou: 0x%08lX\n", hr);
        return 1;
    }
    DXGI_OUTDUPL_DESC dd{};
    dup->GetDesc(&dd);
    const int w = x1 - x0, h = y1 - y0;
    D3D11_TEXTURE2D_DESC sd{};
    sd.Width = w;
    sd.Height = h;
    sd.MipLevels = sd.ArraySize = 1;
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.Usage = D3D11_USAGE_STAGING;
    sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    Ptr<ID3D11Texture2D> staging;
    if (FAILED(dev->CreateTexture2D(&sd, nullptr, &staging))) return 1;

    FILE* out = _wfopen(argv[6], L"wb");
    if (!out) return 1;
    LARGE_INTEGER freq, start, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    int frames = 0;
    std::vector<unsigned char> small(32 * 32);
    for (;;) {
        QueryPerformanceCounter(&now);
        if ((now.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart > ms) break;
        DXGI_OUTDUPL_FRAME_INFO info{};
        Ptr<IDXGIResource> res;
        hr = dup->AcquireNextFrame(50, &info, &res);
        if (hr == DXGI_ERROR_WAIT_TIMEOUT) continue;
        if (FAILED(hr)) {
            fwprintf(stderr, L"AcquireNextFrame: 0x%08lX\n", hr);
            break;
        }
        if (info.LastPresentTime.QuadPart) {  // 0: só o ponteiro mudou.
            Ptr<ID3D11Texture2D> tex;
            res->QueryInterface(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&tex));
            D3D11_BOX box{UINT(x0), UINT(y0), 0, UINT(x1), UINT(y1), 1};
            ctx->CopySubresourceRegion(staging, 0, 0, 0, 0, tex, 0, &box);
            D3D11_MAPPED_SUBRESOURCE map{};
            if (SUCCEEDED(ctx->Map(staging, 0, D3D11_MAP_READ, 0, &map))) {
                for (int by = 0; by < 32; by++) {
                    for (int bx = 0; bx < 32; bx++) {
                        unsigned sum = 0, n = 0;
                        for (int y = by * h / 32; y < (by + 1) * h / 32; y += 2) {
                            const unsigned char* row = static_cast<unsigned char*>(map.pData) + y * map.RowPitch;
                            for (int x = bx * w / 32; x < (bx + 1) * w / 32; x += 2) {
                                const unsigned char* p = row + x * 4;
                                sum += (p[2] * 299 + p[1] * 587 + p[0] * 114) / 1000;
                                n++;
                            }
                        }
                        small[by * 32 + bx] = static_cast<unsigned char>(n ? sum / n : 0);
                    }
                }
                ctx->Unmap(staging, 0);
                const double t = (info.LastPresentTime.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
                fwrite(&t, sizeof(t), 1, out);
                fwrite(small.data(), 1, small.size(), out);
                frames++;
            }
        }
        dup->ReleaseFrame();
    }
    fclose(out);
    wprintf(L"%d quadros\n", frames);
    return 0;
}
