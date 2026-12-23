// A peça lv-costura com páginas desenhadas na memória: a imagem emendada tem de ser a página, pixel por pixel.
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
#include "../../../shared/lv-costura.h"

using Pixels = std::vector<BYTE>;
void Put(Pixels& p, int w, int x, int y, BYTE v, BYTE g = 0) {
    BYTE* q = p.data() + (size_t(y) * w + x) * 4;
    q[0] = v; q[1] = BYTE(v + g); q[2] = v; q[3] = 255;
}
// "Texto": linhas de traços ao acaso, com margens e parágrafos vazios. `table`: linhas quase iguais.
Pixels Page(int w, int h, int seed, bool table) {
    std::mt19937 r(seed);
    Pixels p(size_t(w) * h * 4, 30);
    for (int y = 0; y + 20 < h; y += 20) {
        if (!table && r() % 7 == 0) continue;
        std::mt19937 line(table ? 5 : r());
        for (int x = 40; x < w - 60; x += 3) {
            if (line() % 4 == 0) { x += 5; continue; }
            for (int k = 4; k < 15; k++) if (line() % 2) for (int i = 0; i < 2; i++) Put(p, w, x + i, y + k, BYTE(120 + line() % 130), 5);
        }
        if (table) for (int k = 4; k < 15; k++) for (int i = 0; i < 24; i++) if (r() % 2) Put(p, w, 10 + i, y + k, 200);  // O número da linha.
    }
    return p;
}
struct Case { const char* name; int w, h, page, head, foot, side; bool table, clock; int step, wobble; int title = 0; };
int wmain() {
    const Case cases[] = {
        {"página simples", 900, 700, 6000, 0, 0, 0, false, false, 300, 0},
        {"passo desigual", 900, 700, 6000, 0, 0, 0, false, false, 260, 180},
        {"cabeçalho e rodapé presos", 900, 700, 6000, 60, 45, 0, false, false, 300, 30},
        {"barra lateral parada", 1200, 800, 5000, 50, 0, 260, false, false, 350, 0},
        {"tabela de linhas iguais", 900, 700, 5000, 0, 0, 0, true, false, 300, 0},
        {"um pedaço que se mexe", 900, 700, 6000, 0, 0, 0, false, true, 300, 0},
        {"barra de título que muda de cor", 900, 700, 6000, 60, 0, 0, false, false, 300, 0, 30},
        {"janela baixa", 700, 160, 2400, 0, 0, 0, false, false, 60, 0},
    };
    int bad = 0;
    for (const Case& t : cases) {
        const Pixels page = Page(t.w, t.page, 7, t.table), fixed = Page(t.w, t.h, 99, false);
        std::mt19937 r(3);
        auto shot = [&](int scroll) {
            Pixels p(page.begin() + size_t(scroll) * t.w * 4, page.begin() + size_t(scroll + t.h) * t.w * 4);
            auto row = [&](int y) { memcpy(p.data() + size_t(y) * t.w * 4, fixed.data() + size_t(y) * t.w * 4, size_t(t.w) * 4); };
            for (int y = 0; y < t.head; y++) row(y);
            for (int y = t.h - t.foot; y < t.h; y++) row(y);
            for (int y = 0; y < t.h && t.side; y++) memcpy(p.data() + size_t(y) * t.w * 4, fixed.data() + size_t(y) * t.w * 4, size_t(t.side) * 4);
            for (int y = 0; y < t.title; y++) for (int x = 0; x < t.w; x++) Put(p, t.w, x, y, BYTE(scroll == 0 ? 90 : 40));
            if (t.clock) for (int y = 300; y < 380; y++) for (int x = 600; x < 800; x++) Put(p, t.w, x, y, BYTE(r()));
            return p;
        };
        LvStitch s;
        s.Begin(t.w, t.h, shot(0));
        int scroll = 0, expected = t.step, wrong = 0;
        LARGE_INTEGER f, a, b;
        QueryPerformanceFrequency(&f);
        QueryPerformanceCounter(&a);
        int n = 0;
        while (scroll + t.h < t.page) {
            const int go = std::min(t.page - t.h - scroll, t.step + (t.wobble ? int(r() % (2 * t.wobble)) - t.wobble : 0));
            scroll += go;
            const int got = s.Add(shot(scroll), expected);
            wrong += got != go;
            if (got > 0) expected = got;
            n++;
        }
        QueryPerformanceCounter(&b);
        wrong += s.Add(shot(scroll), expected) != 0 && !t.clock;
        // A página inteira, fora o que estava preso por cima.
        size_t differs = 0;
        for (int y = t.head; y < t.page - t.foot && s.Height() == t.page && !t.clock; y++) {
            differs += memcmp(s.image.data() + (size_t(y) * t.w + t.side) * 4, page.data() + (size_t(y) * t.w + t.side) * 4, size_t(t.w - t.side) * 4) != 0;
        }
        const bool ok = !wrong && !differs && s.Height() == t.page;
        bad += !ok;
        printf("%s %s: %d emendas, %d erradas, altura %d de %d, %zu linhas diferentes, %.0f ms cada\n", ok ? "ok  " : "RUIM", t.name, n, wrong, s.Height(), t.page,
               differs, (b.QuadPart - a.QuadPart) * 1000.0 / f.QuadPart / std::max(1, n));
    }
    // Uma foto que não tem nada a ver: não inventa emenda.
    LvStitch s;
    s.Begin(900, 700, Page(900, 700, 1, false));
    const int lost = s.Add(Page(900, 700, 2, false), 300);
    bad += lost != -1;
    printf("%s sem emenda possível: %d\n", lost == -1 ? "ok  " : "RUIM", lost);
    // Um salto maior que a foto numa página de linhas parecidas (P-055): avisa, em vez de emendar no lugar errado.
    {
        const int w = 900, h = 700, row = 60;
        Pixels page(size_t(w) * 3000 * 4, 30);
        for (int i = 0; i < 50; i++) {
            std::mt19937 text(i % 4), number(1000 + i);
            for (int x = 10; x < 130; x++) for (int k = 10; k < 50; k++) Put(page, w, x, i * row + k, BYTE(x % 16 ? 60 + ((1000 + i) >> (x / 16) & 1) * 150 : 30));
            for (int x = 200; x < 760; x += 3) for (int k = 20; k < 40; k++) if (text() % 2) Put(page, w, x, i * row + k, 200);
        }
        auto shot = [&](int y) { return Pixels(page.begin() + size_t(y) * w * 4, page.begin() + size_t(y + h) * w * 4); };
        LvStitch p;
        p.Begin(w, h, shot(0));
        const int step = p.Add(shot(360), 360), jump = p.Add(shot(360 + 720), 360), back = p.Add(shot(360 + 420), 90);
        const bool ok = step == 360 && jump == -1 && back == 420;
        bad += !ok;
        printf("%s salto maior que a foto: %d, %d, %d (certo 360, -1, 420)\n", ok ? "ok  " : "RUIM", step, jump, back);
    }
    return bad > 0;
}
