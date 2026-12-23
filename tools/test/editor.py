"""Testa o editor da Captura (lv) sem tomar a tela: compila o mod num programa à parte, manda os cliques, as teclas e a
roda direto ao tratador do editor e confere o resultado (marcas, desfazer, área, exportação e a foto fixada).

  python tools/test/editor.py

~15 s, tudo em segundo plano (a foto fixada abre fora da tela). Fotos em %TEMP%\\lv-editor-*.png: a tela do editor e o
que seria salvo.
"""
import os, re, subprocess, sys
from PIL import Image, ImageChops, ImageDraw, ImageFont, ImageStat

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WH = r'C:\Program Files\Windhawk'
MOD = os.path.join(ROOT, r'mods\capture-bar\capture-bar-lv.wh.cpp')
TEMP = os.path.join(os.environ['TEMP'], 'lv-editor')
W, H = 1920, 1080

SOURCE = r'''
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#define WH_MOD_ID L"teste"
#define WH_MOD_VERSION L"0"
static void Wh_Log(const wchar_t* f, ...) { va_list a; va_start(a, f); vwprintf(f, a); va_end(a); putwchar(10); }
static PCWSTR Wh_GetStringSetting(const wchar_t*, ...) { return _wcsdup(L""); }
static int Wh_GetIntSetting(const wchar_t*, ...) { return 1; }
static void Wh_FreeStringSetting(PCWSTR s) { free((void*)s); }
static BOOL Wh_SetFunctionHook(void*, void*, void**) { return TRUE; }
static int Wh_GetIntValue(PCWSTR, int d) { return d; }
static BOOL Wh_SetIntValue(PCWSTR, int) { return TRUE; }
template <class... A> BOOL InternalWh_HookSymbols_Wrapper(A...) { return TRUE; }
static const wchar_t* g_testPath = L"";  // Em vez da janela "Salvar como".
#include "@MOD@"

int g_bad = 0;
void Check(bool ok, const char* what) { printf("%s %s\n", ok ? "ok  " : "RUIM", what); g_bad += !ok; }
void Send(UINT msg, WPARAM w, int x = 0, int y = 0) { LRESULT r; EdMessage(msg, w, MAKELPARAM(x, y), r); }
void Drag(int x0, int y0, int x1, int y1) {
    Send(WM_LBUTTONDOWN, 0, x0, y0);
    for (int i = 1; i <= 12; i++) Send(WM_MOUSEMOVE, 0, x0 + (x1 - x0) * i / 12, y0 + (y1 - y0) * i / 12);
    Send(WM_LBUTTONUP, 0, x1, y1);
}
void Click(int x, int y) { Send(WM_LBUTTONDOWN, 0, x, y); Send(WM_LBUTTONUP, 0, x, y); }
void Button(int id) {
    EdLayout();
    for (const auto& b : g_ed.buttons) if (b.id == id) return Click(int(b.rect.left + b.rect.right) / 2, int(b.rect.top + b.rect.bottom) / 2);
    Check(false, "botao sem lugar");
}
void Hold(int key, bool down) { BYTE k[256]; GetKeyboardState(k); k[key] = down ? 0x80 : 0; SetKeyboardState(k); }
void Key(WPARAM key, bool ctrl = false, bool shift = false) {
    Hold(VK_CONTROL, ctrl); Hold(VK_SHIFT, shift);
    Send(WM_KEYDOWN, key);
    Hold(VK_CONTROL, false); Hold(VK_SHIFT, false);
}
void Type(const wchar_t* s) { for (; *s; s++) Send(WM_CHAR, *s); }
void Write(const char* name, const void* p, size_t n) { FILE* f = fopen(name, "wb"); fwrite(p, 1, n, f); fclose(f); }
void Photo(const char* name) {
    RenderEditor();
    ComPtr<ID2D1Bitmap1> read;
    const auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                               D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    g_gfx.res->CreateBitmap(D2D1::SizeU(g_ui.w, g_ui.h), nullptr, 0, props, &read);
    read->CopyFromBitmap(nullptr, g_ui.frame.Get(), nullptr);
    D2D1_MAPPED_RECT m{};
    read->Map(D2D1_MAP_OPTIONS_READ, &m);
    std::vector<BYTE> out(size_t(g_ui.w) * g_ui.h * 4);
    for (int y = 0; y < g_ui.h; y++) memcpy(out.data() + size_t(y) * g_ui.w * 4, m.bits + size_t(y) * m.pitch, size_t(g_ui.w) * 4);
    read->Unmap();
    Write(name, out.data(), out.size());
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    g_ui.hwnd = MakeWindow(kOverlayClass, OverlayWndProc, 0);
    if (!g_ui.hwnd || !EnsureGfx()) return 9;
    g_osdWnd = g_ui.hwnd;
    RefreshTheme();
    g_ui.w = 1920; g_ui.h = 1080; g_ui.s = 1; g_ui.mon = {0, 0, 1920, 1080};
    g_ui.monitor = MonitorFromPoint({}, MONITOR_DEFAULTTOPRIMARY);
    if (!EnsureFormats()) return 8;
    g_ui.frame = TargetBitmap(g_ui.w, g_ui.h);
    g_ui.open = true;
    std::vector<BYTE> photo(1920 * 1080 * 4);
    FILE* f = fopen("fundo.raw", "rb"); fread(photo.data(), 1, photo.size(), f); fclose(f);

    OpenEditor(photo, 1920, 1080, {300, 150, 1500, 850});
    Check(g_ed.on, "abre");
    Send(WM_KEYDOWN, 'S');
    Drag(400, 300, 600, 220);
    Check(g_ed.marks.size() == 1 && g_ed.marks[0].tool == Tool::Arrow, "seta (tecla S)");
    Button(kEdTool + int(Tool::Rect)); Button(kEdColor + 5);
    g_ed.selected = -1;
    Drag(640, 200, 860, 330);
    Check(g_ed.marks.size() == 2 && g_ed.marks[1].color == kInks[5], "retangulo azul");
    Button(kEdPaint + 1);
    Check(g_ed.marks[1].paint == Paint::Soft, "fundo translucido no escolhido");
    Button(kEdTool + int(Tool::Ellipse)); Button(kEdColor + 3);
    Hold(VK_SHIFT, true); Drag(900, 200, 1040, 260); Hold(VK_SHIFT, false);
    { const auto r = Bounds(g_ed.marks.back()); Check(std::abs((r.right - r.left) - (r.bottom - r.top)) < 1, "Shift faz um circulo"); }
    Button(kEdTool + int(Tool::Pen)); Button(kEdColor + 2);
    Send(WM_LBUTTONDOWN, 0, 1080, 250);
    for (int i = 1; i < 60; i++) Send(WM_MOUSEMOVE, 0, 1080 + i * 5, 250 + int(40 * std::sin(i / 6.0)));
    Send(WM_LBUTTONUP, 0, 1375, 250);
    Check(g_ed.marks.size() == 4 && g_ed.marks[3].pts.size() > 40, "caneta");
    Button(kEdTool + int(Tool::Marker)); Drag(340, 420, 760, 420);
    Button(kEdTool + int(Tool::Step)); Button(kEdColor + 0);
    Click(340, 500); Click(400, 500); Click(460, 500);
    Check(g_ed.marks.back().number == 3, "numeros 1, 2, 3");
    Button(kEdTool + int(Tool::Blur)); Drag(340, 560, 640, 640);
    Button(kEdTool + int(Tool::Pixel)); Drag(680, 560, 980, 640);
    Button(kEdTool + int(Tool::Text)); Button(kEdColor + 8);
    Click(700, 480); Type(L"Olá, çãé"); Send(WM_CHAR, L'\r'); Type(L"linha 2X"); Key(VK_BACK);
    Check(g_ed.marks.back().text == L"Olá, çãé\nlinha 2", "texto com acentos e duas linhas");
    Key(VK_UP); Key(VK_HOME); Type(L"» ");
    Check(g_ed.marks.back().text.starts_with(L"» Olá"), "setas e Home no texto");
    Send(WM_MOUSEWHEEL, MAKEWPARAM(0, 120)); Send(WM_MOUSEWHEEL, MAKEWPARAM(0, 120));
    Check(g_ed.marks.back().size == 24, "roda muda o tamanho da letra");
    Photo("tela1.raw");
    Send(WM_CB_ESC, 0);
    Check(g_ed.typing < 0 && g_ed.on, "Esc para de escrever");
    size_t n = g_ed.marks.size();
    Click(1300, 700);
    Send(WM_CB_ESC, 0);
    Check(g_ed.marks.size() == n, "texto vazio some");
    // Move, resize, delete, undo, redo.
    Send(WM_KEYDOWN, 'V');
    Drag(750, 270, 800, 300);
    Check(g_ed.selected == 1 && std::abs(g_ed.marks[1].pts[0].x - 690) < 1 && std::abs(g_ed.marks[1].pts[0].y - 230) < 1, "move o retangulo");
    Drag(910, 360, 960, 400);
    Check(std::abs(g_ed.marks[1].pts[1].x - 960) < 1 && std::abs(g_ed.marks[1].pts[1].y - 400) < 1, "puxa o canto");
    const size_t undos = g_ed.undo.size();
    for (int i = 0; i < 5; i++) Send(WM_MOUSEWHEEL, MAKEWPARAM(0, 120));
    Check(g_ed.undo.size() == undos + 1, "5 passos da roda = 1 desfazer");
    Key('Z', true); Check(g_ed.marks[1].width == 4, "Ctrl+Z da roda");
    Key('Z', true); Check(std::abs(g_ed.marks[1].pts[1].x - 910) < 1, "Ctrl+Z do canto");
    Key('Y', true); Check(std::abs(g_ed.marks[1].pts[1].x - 960) < 1, "Ctrl+Y");
    Click(700, 300); Key('D', true); Check(g_ed.marks.size() == n + 1, "Ctrl+D duplica");
    Key(VK_DELETE); Check(g_ed.marks.size() == n, "Delete apaga");
    // The area.
    Send(WM_CB_ESC, 0);
    Drag(1500, 850, 1600, 900);
    Check(g_ed.area.right == 1600 && g_ed.area.bottom == 900, "estica a borda da foto");
    Drag(1400, 800, 5000, 800);
    Check(g_ed.area.right == 1920 && g_ed.area.right - g_ed.area.left == 1300, "move a area ate a beira da tela");
    Key('Z', true); Key('Z', true);
    Check(g_ed.area.right == 1500 && g_ed.area.bottom == 850, "desfaz a area");
    Button(kEdTool + int(Tool::Focus)); Drag(620, 180, 1060, 350);
    // The colors.
    g_ed.selected = -1;
    Button(kEdCustom); Check(g_ed.panel, "painel de cores");
    EdLayout();
    for (const auto& b : std::vector(g_ed.buttons)) if (b.id == kEdHue) Click(int(b.rect.left + 3), int(b.rect.top + (b.rect.bottom - b.rect.top) * 0.75f));
    EdLayout();
    for (const auto& b : std::vector(g_ed.buttons)) if (b.id == kEdShade) Click(int(b.rect.right - 20), int(b.rect.top + 12));
    Check((g_ed.color & 0xFF) > 180 && (g_ed.color >> 8 & 0xFF) < 90, "cor propria (roxo)");
    Send(WM_MOUSEMOVE, 0, 1200, 600);
    Photo("tela2.raw");
    Button(kEdDropper); Click(1450, 160);
    Check(g_ed.color == PixelOf({1450, 160}) && !g_ed.picking, "conta-gotas");
    std::vector<BYTE> out; int w = 0, h = 0;
    LARGE_INTEGER a, b, freq; QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&a);
    for (int i = 0; i < 60; i++) RenderEditor();
    { std::vector<BYTE> t; int x, y; EdExport(t, x, y); }
    QueryPerformanceCounter(&b);
    printf("     quadro: %.2f ms (60 desenhos e uma exportacao)\n", (b.QuadPart - a.QuadPart) * 1000.0 / freq.QuadPart / 61);
    Check(EdExport(out, w, h) && w == 1200 && h == 700, "exporta no tamanho da area");
    bool opaque = true;
    for (size_t i = 3; i < out.size(); i += 4) opaque &= out[i] == 255;
    Check(opaque, "sem transparencia");
    Write("saida.raw", out.data(), out.size());
    // Esc twice throws away only when something was drawn.
    Send(WM_CB_ESC, 0); Send(WM_CB_ESC, 0);
    Check(g_ed.on && g_ed.discardAt, "o primeiro Esc avisa");
    g_ui.surface.Reset();
    Send(WM_CB_ESC, 0);
    Check(!g_ed.on && !g_ui.open, "o segundo descarta e fecha");
    // Pinned, out of the screen.
    PinPhoto(out, w, h, {-9000, -9000});
    Check(g_pins.size() == 1, "fixa a foto");
    if (!g_pins.empty()) {
        const HWND pin = g_pins[0]->hwnd;
        SendMessageW(pin, WM_MOUSEWHEEL, MAKEWPARAM(0, 120), MAKELPARAM(-8400, -8650));
        RECT r{}; GetWindowRect(pin, &r);
        Check(r.right - r.left == 1320 && r.left == -9060, "a roda aumenta a foto fixada sob o mouse");
        SendMessageW(pin, WM_NCRBUTTONUP, HTCAPTION, 0);
        Check(g_pins.empty() && !IsWindow(pin), "o botao direito fecha a foto fixada");
    }
    // "Salvar como".
    for (const wchar_t* name : {L"salvo.png", L"salvo.jpg"}) {
        DeleteFileW(name);
        g_testPath = name;
        SavePhoto(out, w, h, Finish::Ask);
        for (HANDLE h : g_saving) WaitForSingleObject(h, 10000);
        MSG m{};
        Check(PeekMessageW(&m, g_ui.hwnd, WM_CB_SAVED, WM_CB_SAVED, PM_REMOVE), "avisa que salvou");
        std::unique_ptr<Saved> saved(reinterpret_cast<Saved*>(m.lParam));
        Check(saved && saved->path == name && !saved->png.empty() && GetFileAttributesW(name) != INVALID_FILE_ATTRIBUTES, "Salvar como");
    }
    printf("%d ruins\n", g_bad);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_bad);
}
'''


def fundo():
    """Uma página com texto e uma foto falsa, do tamanho da tela."""
    im = Image.new('RGB', (W, H), '#f4f4f2')
    d = ImageDraw.Draw(im)
    font = ImageFont.truetype('segoeui.ttf', 18)
    for y in range(20, H, 28):
        d.text((320, y), 'Relatório de teste, 1234-5678, valores e nomes que se quer esconder ou marcar na captura.', '#222', font)
    for x in range(1100, W):
        d.line([(x, 400), (x, H)], fill=(x % 256, 120, 255 - x % 200))
    d.rectangle([1420, 150, 1480, 190], fill='#1e8a5a')
    im.convert('RGBA').save(TEMP + '-fundo.png')
    r, g, b = im.split()
    return Image.merge('RGBA', (b, g, r, Image.new('L', im.size, 255))).tobytes()


def main():
    os.makedirs(TEMP, exist_ok=True)
    open(os.path.join(TEMP, 'fundo.raw'), 'wb').write(fundo())
    text = open(MOD, encoding='utf-8').read()
    options = re.search(r'^// @compilerOptions\s+(.*?)\s*$', text, re.M)[1].split()
    ask = 'std::wstring AskPath() {'
    assert ask in text
    open(TEMP + '-mod.cpp', 'w', encoding='utf-8').write(text.replace(ask, ask + ' return g_testPath;'))
    open(TEMP + '.cpp', 'w', encoding='utf-8').write(SOURCE.replace('@MOD@', (TEMP + '-mod.cpp').replace('\\', '/')))
    subprocess.run([WH + r'\Compiler\bin\clang++.exe', '-std=c++23', '-O1', '-static', '-DUNICODE', '-D_UNICODE',
                    '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-DNTDDI_VERSION=0x0A000008', '-D__USE_MINGW_ANSI_STDIO=0',
                    '-I', 'include', '-target', 'x86_64-w64-mingw32', TEMP + '.cpp', '-o', TEMP + '.exe'] + options,
                   cwd=WH + r'\Compiler', check=True)
    p = subprocess.run([TEMP + '.exe'], cwd=TEMP, timeout=60)
    for name, size in (('tela1', (W, H)), ('tela2', (W, H)), ('saida', (1200, 700))):
        raw = os.path.join(TEMP, name + '.raw')
        if os.path.exists(raw):
            b, g, r, a = Image.frombytes('RGBA', size, open(raw, 'rb').read()).split()
            Image.merge('RGB', (r, g, b)).save(f'{TEMP}-{name}.png')
            os.remove(raw)
            print(f'{TEMP}-{name}.png')
    for name in ('salvo.png', 'salvo.jpg'):
        path = os.path.join(TEMP, name)
        im = Image.open(path)
        im.load()
        diff = max(ImageStat.Stat(ImageChops.difference(im.convert('RGB'), Image.open(TEMP + '-saida.png'))).mean)
        print(name, im.format, im.size, f'{os.path.getsize(path) // 1024} KB, diferença média {diff:.2f}')
        if im.size != (1200, 700) or diff > 3:
            p.returncode = 1
    print('editor da captura →', 'OK' if p.returncode == 0 else f'RUIM ({p.returncode})')
    return p.returncode


if __name__ == '__main__':
    sys.exit(main())
