// janela-some: um programa que destrói a própria janela enquanto responde a um aviso do Windows. Os mods que entram em todo
// programa (Window Motion) guardam um estado por janela: se mexem nele depois, escrevem em memória que já é de outro.
// Não toma a tela (janelas escondidas). Sai com 0 = ninguém mexeu.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <vector>

static UINT g_when;
struct Block { BYTE* p; SIZE_T size; int from; };
static std::vector<Block> g_blocks;
// De onde os mods tiram memória: um deles é o certo, conforme a biblioteca C com que foram feitos.
using Malloc = void* (*)(size_t);
using Free = void (*)(void*);
static Malloc g_malloc[3];
static Free g_free[3];
constexpr SIZE_T kFrom = 48, kTo = 208;  // Um pouco menos e um pouco mais que o estado de uma janela.

static LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_when) {
        g_when = 0;
        DestroyWindow(hwnd);
        // Toma a memória que acabou de ser solta e põe uma marca nela.
        for (SIZE_T size = kFrom; size <= kTo; size += 8)
            for (int from = 0; from < 3; from++)
                for (int i = 0; i < 40 && g_malloc[from]; i++) {
                    auto* p = static_cast<BYTE*>(g_malloc[from](size));
                    memset(p, 0xAA, size);
                    g_blocks.push_back({p, size, from});
                }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int wmain() {
    g_malloc[0] = malloc;
    g_free[0] = free;
    int n = 1;
    for (const wchar_t* dll : {L"ucrtbase.dll", L"msvcrt.dll"})
        if (HMODULE m = LoadLibraryW(dll); m) {
            g_malloc[n] = reinterpret_cast<Malloc>(GetProcAddress(m, "malloc"));
            g_free[n++] = reinterpret_cast<Free>(GetProcAddress(m, "free"));
        }
    Sleep(300);  // Os mods entram logo depois do começo do programa.
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvJanelaSome";
    RegisterClassW(&wc);
    int bad = 0, held = 0;
    for (const auto& [name, msg] : {std::pair{"WM_WINDOWPOSCHANGING", UINT(WM_WINDOWPOSCHANGING)},
                                    std::pair{"WM_WINDOWPOSCHANGED", UINT(WM_WINDOWPOSCHANGED)},
                                    std::pair{"WM_EXITSIZEMOVE", UINT(WM_EXITSIZEMOVE)}}) {
        int hits = 0;
        for (int turn = 0; turn < 20; turn++) {
            HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"some", WS_OVERLAPPEDWINDOW, -5000, 100, 500, 400, nullptr, nullptr,
                                        wc.hInstance, nullptr);
            held += reinterpret_cast<WNDPROC>(GetWindowLongPtrW(hwnd, GWLP_WNDPROC)) != Proc;
            g_when = msg;
            if (msg == WM_EXITSIZEMOVE) SendMessageW(hwnd, msg, 0, 0);
            else SetWindowPos(hwnd, nullptr, -5000, 300, 700, 500, SWP_NOZORDER | SWP_NOACTIVATE);
            bool touched = false;
            for (const auto& [p, size, from] : g_blocks) {
                for (SIZE_T b = 0; b < size; b++) touched |= p[b] != 0xAA;
                g_free[from](p);
            }
            g_blocks.clear();
            hits += touched;
        }
        printf("%s %s: %d de 20 mexeram em memoria de outro\n", hits ? "RUIM" : "ok  ", name, hits);
        bad += hits != 0;
    }
    printf("     um mod estava preso em %d de 60 janelas\n", held);
    printf("janela que some -> %s\n", bad ? "RUIM" : "OK");
    return bad;
}
