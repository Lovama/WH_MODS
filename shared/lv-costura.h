// lv: emenda fotos de uma janela que rola numa imagem comprida (captura com rolagem). Só contas, sem Windows: o teste
// (tools/test/src/costura.cpp) roda com páginas desenhadas.
//   LvStitch s;  s.Begin(w, h, pixels);  s.Add(pixels, esperado) → quantos pixels a página andou (0: nada, -1: não achou a emenda)
// Os pixels são BGRA, de cima para baixo. O que não se mexe entre duas fotos (cabeçalho e rodapé presos, barras laterais) não
// conta para achar a emenda; o cabeçalho fica só no topo e o rodapé só no fim.
struct LvStitch {
    static constexpr int kCols = 48;
    int w = 0, h = 0, at = 0;       // `at`: onde a última foto começa na imagem.
    std::vector<BYTE> image;        // w × (at + h).
    std::vector<int> cells;         // A média de cada pedaço de linha da última foto.

    int Height() const { return at + h; }

    std::vector<int> CellsOf(const std::vector<BYTE>& p) const {
        std::vector<int> out(size_t(h) * kCols);
        for (int y = 0; y < h; y++) {
            const BYTE* row = p.data() + size_t(y) * w * 4;
            for (int c = 0; c < kCols; c++) {
                const int from = w * c / kCols, to = std::max(from + 1, w * (c + 1) / kCols);
                int sum = 0;
                for (int x = from; x < to && x < w; x++) sum += row[x * 4] + 2 * row[x * 4 + 1] + row[x * 4 + 2];
                out[size_t(y) * kCols + c] = sum * 4 / (to - from);  // Em 1/16 de tom.
            }
        }
        return out;
    }
    static bool Near(int a, int b) { return std::abs(a - b) <= 24; }  // 1,5 tom.

    // Quanto de duas fotos seguidas é diferente (0 a 1): a rolagem suave ainda anda?
    static double Changed(const std::vector<int>& a, const std::vector<int>& b) {
        size_t n = 0;
        for (size_t i = 0; i < a.size(); i++) n += !Near(a[i], b[i]);
        return a.empty() ? 0 : double(n) / a.size();
    }

    void Begin(int width, int height, const std::vector<BYTE>& pixels) {
        w = width;
        h = height;
        at = 0;
        image = pixels;
        cells = CellsOf(pixels);
    }

    int Add(const std::vector<BYTE>& pixels, int expected) {
        std::vector<int> now = CellsOf(pixels);
        // As linhas de cima e de baixo que ficaram iguais: presas (ou vazias, e aí tanto faz).
        auto same = [&](int y) {
            for (int c = 0; c < kCols; c++) {
                if (!Near(cells[size_t(y) * kCols + c], now[size_t(y) * kCols + c])) return false;
            }
            return true;
        };
        int head = 0, foot = 0;
        while (head < h && same(head)) head++;
        if (head == h) return 0;
        while (foot < h - head && same(h - 1 - foot)) foot++;
        // Os pedaços que dizem alguma coisa: mudaram de uma foto para a outra e não são fundo liso.
        struct Cell {
            int y, c, value;
        };
        std::vector<Cell> marks;
        for (int y = head; y < h - foot; y++) {
            for (int c = 0; c < kCols; c++) {
                const size_t i = size_t(y) * kCols + c;
                const bool edge = (y > 0 && !Near(now[i], now[i - kCols])) || (y + 1 < h && !Near(now[i], now[i + kCols]));
                if (edge && !Near(now[i], cells[i])) marks.push_back({y, c, now[i]});
            }
        }
        if (marks.size() < 12) {  // Quase nada se mexeu: um cursor piscando, um relógio. Não é rolagem.
            cells = std::move(now);
            return 0;
        }
        const int longest = h - foot - head - std::max(16, (h - foot - head) / 10);
        double best = 0;
        std::vector<double> score(std::max(1, longest + 1));
        for (int d = 1; d <= longest; d++) {
            int hit = 0, seen = 0;
            for (const Cell& m : marks) {
                if (m.y + d >= h - foot) break;
                seen++;
                hit += Near(cells[size_t(m.y + d) * kCols + m.c], m.value);
            }
            if (seen >= 12 && seen >= int(marks.size()) / 12) score[d] = double(hit) / seen;
            best = std::max(best, score[d]);
        }
        if (best < 0.6) return -1;
        // Empate (linhas repetidas de uma tabela): a mais perto do passo de antes. Quanto melhor o casamento, menor a folga: linhas que
        // só mudam no número perdem por menos de 1% para as certas (P-055).
        const double slack = std::clamp(2 * (1 - best), 0.002, 0.02);
        int found = 0;
        for (int d = 1; d <= longest; d++) {
            if (score[d] < best - slack) continue;
            if (!found || std::abs(d - expected) < std::abs(found - expected)) found = d;
        }
        // Longe do passo esperado, só um casamento bom: num salto maior que a foto, linhas parecidas casam no lugar errado (nota
        // 0,75 na página do teste), e um pedaço some sem aviso (P-055). Um passo certo com um vídeo no meio tem 0,87. Quem chama
        // volta um pouco e tenta passos menores.
        if (score[found] < 0.82 && std::abs(found - expected) > std::max(24, expected / 4)) return -1;
        // Até onde vai o cabeçalho preso: a divisa que melhor explica as linhas, paradas acima dela e andando abaixo. (Uma barra de
        // título que só mudou de cor não casa com nenhuma das duas, e fica do lado das vizinhas.)
        head = 0;
        for (int y = 0, sum = 0, top = 0; y + found < h - foot; y++) {
            for (int c = 0; c < kCols; c++) {
                const int v = now[size_t(y) * kCols + c];
                sum += Near(cells[size_t(y) * kCols + c], v) - Near(cells[size_t(y + found) * kCols + c], v);
            }
            if (sum > top) {
                top = sum;
                head = y + 1;
            }
        }
        at += found;
        image.resize(size_t(w) * 4 * (at + h));
        // Por cima do fim da foto anterior: o rodapé preso dela some debaixo da página.
        memcpy(image.data() + size_t(at + head) * w * 4, pixels.data() + size_t(head) * w * 4, size_t(h - head) * w * 4);
        cells = std::move(now);
        return found;
    }
};
