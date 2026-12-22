// ==WindhawkMod==
// @id              battle-sound-lv
// @name            Som da partida (lv)
// @description     Toca um som curto quando a partida do World of Tanks vai começar e você está fora do jogo
// @version         1.0
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -luser32 -lwinmm -lole32 -lmfplat -lmfreadwrite -lmfuuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Som da partida (lv)

Você entrou na fila, saiu do jogo e o botão do World of Tanks pisca na barra
de tarefas: a partida vai começar. Este mod toca um som nessa hora.

O jogo pisca o botão quando faltam **5 segundos** para os tanques poderem
andar. Ele também pisca num convite de pelotão e no aviso de inatividade: o
som toca nos três. Com o jogo na frente o botão não pisca, e não há som.

- **Oito sons**, feitos pelo próprio mod: Gota, Vidro, Pulso, Subida, Marimba,
  Sonar, Acorde e Clarim. Todos com o mesmo volume. Ao salvar as
  configurações, o escolhido toca uma vez.
- **Um som seu:** escolha "Meu arquivo" e escreva o caminho dele (.wav, .mp3,
  .m4a, .flac, .wma). Tocam os primeiros 20 segundos, no mesmo volume dos
  outros. Se o arquivo não abrir, toca a Gota.
- **Outros jogos** que piscam o botão: acrescente o nome do .exe na lista.
- Não mexe no jogo: nada é carregado nele e nada é lido dele. O mod ouve o
  aviso que o Windows dá quando um botão da barra pisca.
- Parado não gasta nada: só acorda com esse aviso.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sound: drop
  $name: Sound
  $name:pt-BR: Som
  $description: Plays once when you save
  $description:pt-BR: Ao salvar, toca uma vez
  $options:
  - drop: Drop
  - glass: Glass
  - pulse: Pulse
  - rise: Rise
  - marimba: Marimba
  - sonar: Sonar
  - chord: Chord
  - call: Horn call
  - file: My own file (below)
  $options:pt-BR:
  - drop: Gota
  - glass: Vidro
  - pulse: Pulso
  - rise: Subida
  - marimba: Marimba
  - sonar: Sonar
  - chord: Acorde
  - call: Clarim
  - file: Meu arquivo (abaixo)
- volume: 70
  $name: Volume (%)
  $name:pt-BR: Volume (%)
  $description: 0 to 100, on top of the Windows volume
  $description:pt-BR: De 0 a 100, em cima do volume do Windows
- file: ""
  $name: My own file
  $name:pt-BR: Meu arquivo
  $description: Path of a .wav, .mp3, .m4a, .flac or .wma, played when the sound above is "My own file"
  $description:pt-BR: Caminho de um .wav, .mp3, .m4a, .flac ou .wma, tocado quando o som acima é "Meu arquivo"
- games: [WorldOfTanks.exe]
  $name: Games
  $name:pt-BR: Jogos
  $description: Programs whose taskbar button blinks when the battle begins
  $description:pt-BR: Programas que piscam o botão da barra quando a partida começa
*/
// ==/WindhawkModSettings==

#include <windows.h>
// ==lv-shared lv-base== (tools/shared.py copia shared/lv-base.h; editar lá, não aqui)
// lv: an exception that would reach XAML (and make it end Explorer with
// 0xc000027b) is caught and written here instead: the Windhawk log and
// %LOCALAPPDATA%\lv-erros.log (tools/saude.py shows that file).
static void LvHandlerFailed(const wchar_t* name, int line, unsigned hr) {
    Wh_Log(L"lv: %s falhou (linha %d): 0x%08X", name, line, hr);
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-erros.log", path, MAX_PATH)) return;
    HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t text[400];
    int n = wsprintfW(text, L"%04u-%02u-%02u %02u:%02u:%02u %s %s linha %d 0x%08X\r\n",
                       t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond,
                       WH_MOD_ID, name, line, hr);
    if (n > 0) {
        char utf8[1200];
        int bytes = WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr);
        DWORD written;
        if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
    }
    CloseHandle(file);
}

// lv: a thread of the mod's own that can't end the process. An exception
// escaping a thread is std::terminate (0x40000015 in libc++.whl); here it is
// written by LvHandlerFailed instead. Use for every new thread:
//   HANDLE h = LvThread(L"Busca", [] { ... });   // close or wait on h as usual
template <class Fn>
struct LvThreadJob {
    const wchar_t* name;
    Fn fn;
};

template <class Fn>
static DWORD WINAPI LvThreadStart(LPVOID param) {
    LvThreadJob<Fn>* job = static_cast<LvThreadJob<Fn>*>(param);
    try {
        job->fn();
    } catch (...) {
#ifdef WINRT_BASE_H
        LvHandlerFailed(job->name, __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
#else
        LvHandlerFailed(job->name, __LINE__, 0xE06D7363u);  // C++ exception
#endif
    }
    delete job;
    return 0;
}

template <class Fn>
static HANDLE LvThread(const wchar_t* name, Fn fn, DWORD* threadId = nullptr) {
    auto* job = new LvThreadJob<Fn>{name, static_cast<Fn&&>(fn)};
    HANDLE thread = CreateThread(nullptr, 0, LvThreadStart<Fn>, job, 0, threadId);
    if (!thread) delete job;
    return thread;
}
// ==/lv-shared lv-base==
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mmsystem.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace {

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_toolMutex = nullptr, g_stop = nullptr, g_change = nullptr, g_worker = nullptr;

////////////////////////////////////////////////////////////////////////////////
// The sounds, made here: no files. tools/test/sons.py builds this part alone, to measure and hear them.
// ==sons==

constexpr double kPi = 3.14159265358979323846;

struct Sound {
    int rate = 48000;
    std::vector<float> l, r;

    void Need(size_t n) {
        if (l.size() < n) l.resize(n), r.resize(n);
    }
};

// One of the tones that make up a note: its frequency over the note's, its volume, and the seconds it takes to fade
// (60 dB).
struct Partial {
    double ratio, gain, fade;
};

double Smooth(double x) {
    x = std::clamp(x, 0.0, 1.0);
    return x * x * (3 - 2 * x);
}

// A struck note: every partial starts together and fades at its own pace. `glide` starts it that much higher (or
// lower, negative) and brings it to the note in `settle` seconds; `pan` is -1 (left) to 1 (right).
void Strike(Sound& s, double at, double hz, double gain, double pan, const std::vector<Partial>& partials,
            double attack = 0.003, double glide = 0, double settle = 0.03) {
    const double left = std::sqrt((1 - pan) / 2) * gain, right = std::sqrt((1 + pan) / 2) * gain;
    for (const Partial& p : partials) {
        const double top = hz * p.ratio * (1 + std::max(glide, 0.0));
        if (top > s.rate * 0.4) continue;
        const size_t start = static_cast<size_t>(at * s.rate), n = static_cast<size_t>(p.fade * 1.2 * s.rate);
        s.Need(start + n);
        const double fall = std::exp(-6.9078 / (p.fade * s.rate)), closer = std::exp(-1 / (settle * s.rate));
        double level = p.gain, away = glide, phase = 0;
        for (size_t i = 0; i < n; i++) {
            const double in = Smooth(i / (attack * s.rate)), out = Smooth((n - i) / (0.03 * s.rate));
            const double v = std::sin(phase) * level * in * out;
            s.l[start + i] += static_cast<float>(v * left);
            s.r[start + i] += static_cast<float>(v * right);
            phase += 2 * kPi * hz * p.ratio * (1 + away) / s.rate;
            level *= fall;
            away *= closer;
        }
    }
}

// The partials of a string or a horn: `count` multiples of the note, the high ones softer (tilt) and fading sooner.
std::vector<Partial> Harmonics(int count, double tilt, double fade, double sooner) {
    std::vector<Partial> out;
    for (int k = 1; k <= count; k++) out.push_back({double(k), std::pow(k, -tilt), fade / (1 + sooner * (k - 1))});
    return out;
}

// A room around the sound: eight delays that feed one another, a little darker at each turn. Four short ones before
// them blur each knock, or its first echoes would be heard one by one.
void Room(Sound& s, double seconds, double wet, double bright = 0.45) {
    constexpr int kLines = 8, kLength[kLines] = {1433, 1601, 1867, 2053, 2251, 2399, 2617, 2797};
    constexpr int kBlurs = 4, kBlur[2][kBlurs] = {{113, 173, 281, 443}, {127, 191, 263, 467}};
    std::vector<double> blur[2][kBlurs];
    for (int side = 0; side < 2; side++) {
        for (int k = 0; k < kBlurs; k++) blur[side][k].assign(kBlur[side][k], 0.0);
    }
    const auto blurred = [&](int side, size_t i, double v) {
        for (int k = 0; k < kBlurs; k++) {
            double& old = blur[side][k][i % kBlur[side][k]];
            const double out = old - 0.65 * v;
            old = v + 0.65 * out;
            v = out;
        }
        return v;
    };
    std::vector<float> line[kLines];
    size_t at[kLines]{};
    double low[kLines]{}, feed[kLines];
    for (int k = 0; k < kLines; k++) {
        line[k].assign(kLength[k], 0.0f);
        feed[k] = std::pow(10.0, -3.0 * kLength[k] / (seconds * s.rate));
    }
    s.Need(s.l.size() + static_cast<size_t>(seconds * s.rate));
    for (size_t i = 0; i < s.l.size(); i++) {
        double out[kLines], sum = 0;
        for (int k = 0; k < kLines; k++) {
            low[k] += (line[k][at[k]] - low[k]) * bright;
            out[k] = low[k] * feed[k];
            sum += out[k];
        }
        const double in[2] = {blurred(0, i, s.l[i]), blurred(1, i, s.r[i])};
        for (int k = 0; k < kLines; k++) {
            line[k][at[k]] = static_cast<float>(in[k & 1] + out[k] - sum / 4);
            at[k] = (at[k] + 1) % kLength[k];
        }
        s.l[i] += static_cast<float>((out[0] - out[2] + out[4] - out[6]) * wet);
        s.r[i] += static_cast<float>((out[1] - out[3] + out[5] - out[7]) * wet);
    }
}

// How loud it sounds, in LUFS: the loudest 0.4 s, through the ear's curve (ITU-R BS.1770).
double Loudness(const Sound& s) {
    struct Filter {
        double b0, b1, b2, a1, a2, z1 = 0, z2 = 0;
        double operator()(double x) {
            const double y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };
    const size_t n = s.l.size(), window = static_cast<size_t>(s.rate * 0.4);
    std::vector<double> power(n);
    for (const std::vector<float>* side : {&s.l, &s.r}) {
        Filter shelf{1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585};
        Filter high{1, -2, 1, -1.99004745483398, 0.99007225036621};
        for (size_t i = 0; i < n; i++) {
            const double y = high(shelf((*side)[i]));
            power[i] += y * y;
        }
    }
    double sum = 0, best = 0;
    for (size_t i = 0; i < n; i++) {
        sum += power[i];
        if (i >= window) sum -= power[i - window];
        best = std::max(best, sum);
    }
    return best > 0 ? -0.691 + 10 * std::log10(best / double(window)) : -100;
}

// Every sound ends up equally loud, never above 0.9 of full scale, without the silence after it.
void Level(Sound& s) {
    constexpr double kLoudness = -16;  // LUFS at 100%.
    float peak = 0;
    for (size_t i = 0; i < s.l.size(); i++) peak = std::max({peak, std::fabs(s.l[i]), std::fabs(s.r[i])});
    if (peak <= 0) return;
    const float gain = static_cast<float>(std::min(std::pow(10.0, (kLoudness - Loudness(s)) / 20), 0.9 / peak));
    size_t end = 0;
    for (size_t i = 0; i < s.l.size(); i++) {
        s.l[i] *= gain;
        s.r[i] *= gain;
        if (std::fabs(s.l[i]) > 0.0003f || std::fabs(s.r[i]) > 0.0003f) end = i + 1;  // -70 dB
    }
    s.l.resize(end);
    s.r.resize(end);
    const size_t fade = std::min<size_t>(end, s.rate / 50);
    for (size_t i = 0; i < fade; i++) {
        const float out = static_cast<float>(i) / fade;
        s.l[end - 1 - i] *= out;
        s.r[end - 1 - i] *= out;
    }
}

// Notes, in Hz.
constexpr double kG3 = 196.00, kD4 = 293.66, kG4 = 392.00, kA4 = 440.00, kC5 = 523.25, kD5 = 587.33, kE5 = 659.26,
                 kFs5 = 739.99, kG5 = 783.99, kA5 = 880.00, kB5 = 987.77, kD6 = 1174.66, kE6 = 1318.51, kB6 = 1975.53;

Sound Make(std::wstring_view name) {
    Sound s;
    if (name == L"glass") {
        // Two thin glasses, a fifth apart.
        const std::vector<Partial> glass{{1, 1, 1.5}, {2.756, 0.30, 0.75}, {5.404, 0.10, 0.32}, {8.933, 0.03, 0.14}};
        Strike(s, 0, kE6, 0.9, -0.35, glass, 0.002);
        Strike(s, 0.11, kB6, 0.6, 0.2, glass, 0.002);
        Strike(s, 0.11, kE5, 0.35, 0, {{1, 1, 1.1}}, 0.02);
        Room(s, 1.5, 0.22, 0.6);
    } else if (name == L"pulse") {
        // Two soft beats and a light on the second.
        const std::vector<Partial> beat{{1, 1, 0.30}, {2, 0.45, 0.20}, {3, 0.20, 0.13}, {4, 0.08, 0.09}};
        Strike(s, 0, kG3, 1.0, 0, beat, 0.004, 0.35, 0.02);
        Strike(s, 0.19, kD4, 1.0, 0, beat, 0.004, 0.35, 0.02);
        Strike(s, 0.19, kD6, 0.22, -0.4, {{1, 1, 0.9}, {2, 0.2, 0.4}}, 0.01);
        Strike(s, 0.19, kA5, 0.22, 0.4, {{1, 1, 0.9}, {2, 0.2, 0.4}}, 0.01);
        Room(s, 0.9, 0.16);
    } else if (name == L"rise") {
        // Four notes climbing, the last one stays.
        const double notes[] = {kD5, kG5, kA5, kD6};
        for (int i = 0; i < 4; i++) {
            const double fade = i == 3 ? 1.3 : 0.5;
            Strike(s, i * 0.085, notes[i], 0.55 + i * 0.12, -0.36 + i * 0.24,
                   {{1, 1, fade}, {2, 0.28, fade * 0.6}, {3, 0.12, fade * 0.35}, {4, 0.05, fade * 0.2}}, 0.004);
        }
        Room(s, 1.2, 0.2);
    } else if (name == L"marimba") {
        // Wooden bars: the fundamental, a short fourth partial, the knock of the mallet.
        const std::vector<Partial> bar{{1, 1, 0.65}, {3.93, 0.26, 0.17}, {9.2, 0.07, 0.05}, {0.5, 0.12, 0.25}};
        Strike(s, 0, kC5, 0.9, -0.3, bar, 0.0015);
        Strike(s, 0.12, kG5, 0.8, 0, bar, 0.0015);
        Strike(s, 0.24, kE6, 0.75, 0.3, bar, 0.0015);
        Room(s, 0.8, 0.14);
    } else if (name == L"sonar") {
        // A ping that comes back twice, farther each time.
        for (int i = 0; i < 3; i++) {
            const double weaker = std::pow(0.33, i);
            Strike(s, i * 0.42, kB5, weaker, i == 1 ? -0.5 : i == 2 ? 0.5 : 0,
                   {{1, 1, 1.0}, {2, 0.18 * weaker, 0.35}, {3, 0.05 * weaker, 0.15}}, 0.006, 0.02, 0.06);
        }
        Room(s, 2.2, 0.3, 0.35);
    } else if (name == L"chord") {
        // A warm D major with the ninth: each note twice, a hair apart, one on each side. It opens bright and closes.
        const double notes[] = {kD4, kA4, kD5, kE5, kFs5};
        for (double hz : notes) {
            const std::vector<Partial> string = Harmonics(9, 1.35, 1.25, 0.42);
            Strike(s, 0, hz * 1.0018, 0.5, -0.65, string, 0.014);
            Strike(s, 0.006, hz * 0.9982, 0.5, 0.65, string, 0.014);
        }
        Strike(s, 0.02, kD6 * 1.5, 0.12, 0, {{1, 1, 0.8}}, 0.02);
        Room(s, 1.4, 0.2);
    } else if (name == L"call") {
        // Two horn notes, a fifth apart. The high partials arrive last, as in a real horn.
        const double notes[] = {kG4, kD5};
        for (int i = 0; i < 2; i++) {
            for (const Partial& p : Harmonics(10, 0.95, i ? 1.5 : 0.75, 0.16)) {
                const double late = 0.018 + 0.006 * p.ratio;
                Strike(s, i * 0.17, notes[i] * 1.0012, 0.5, -0.4, {p}, late, -0.012, 0.03);
                Strike(s, i * 0.17, notes[i] * 0.9988, 0.5, 0.4, {p}, late, -0.012, 0.03);
            }
        }
        Room(s, 1.3, 0.2, 0.4);
    } else {
        // "drop": two drops of water. The pitch jumps up as the bubble closes.
        const std::vector<Partial> bubble{{1, 1, 0.34}, {2, 0.10, 0.16}};
        Strike(s, 0, kD6 * 0.98, 1.0, -0.2, bubble, 0.004, -0.55, 0.022);
        Strike(s, 0.13, kD6 * 1.47, 0.62, 0.25, bubble, 0.004, -0.55, 0.018);
        Room(s, 1.0, 0.2, 0.55);
    }
    Level(s);
    return s;
}

// The sound as a .wav in memory. A little silence first: a sound device that was asleep eats the start.
std::vector<uint8_t> Wav(const Sound& s, int volume) {
    const double gain = std::pow(std::clamp(volume, 0, 100) / 100.0, 1.66);  // 50% sounds half as loud.
    const uint32_t lead = s.rate / 20, frames = lead + static_cast<uint32_t>(s.l.size()), bytes = frames * 4;
    std::vector<uint8_t> out(44 + bytes);
    const auto put = [&](size_t at, uint32_t value, int size) {
        for (int i = 0; i < size; i++) out[at + i] = static_cast<uint8_t>(value >> (8 * i));
    };
    std::copy_n("RIFF", 4, out.begin());
    put(4, 36 + bytes, 4);
    std::copy_n("WAVEfmt ", 8, out.begin() + 8);
    put(16, 16, 4);
    put(20, 1, 2);  // PCM
    put(22, 2, 2);
    put(24, s.rate, 4);
    put(28, s.rate * 4, 4);
    put(32, 4, 2);
    put(34, 16, 2);
    std::copy_n("data", 4, out.begin() + 36);
    put(40, bytes, 4);
    for (size_t i = 0; i < s.l.size(); i++) {
        const size_t at = 44 + (lead + i) * 4;
        put(at, static_cast<uint16_t>(std::lround(std::clamp(s.l[i] * gain, -1.0, 1.0) * 32767)), 2);
        put(at + 2, static_cast<uint16_t>(std::lround(std::clamp(s.r[i] * gain, -1.0, 1.0) * 32767)), 2);
    }
    return out;
}

// ==/sons==
////////////////////////////////////////////////////////////////////////////////
// The owner's file, decoded by Windows (the first 20 seconds), as loud as the others.

bool ReadFileSound(const std::wstring& path, Sound& s) {
    using Microsoft::WRL::ComPtr;
    ComPtr<IMFSourceReader> reader;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &reader))) return false;
    const DWORD audio = static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
    reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    if (FAILED(reader->SetStreamSelection(audio, TRUE))) return false;
    ComPtr<IMFMediaType> wanted, got;
    MFCreateMediaType(&wanted);
    wanted->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    wanted->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_Float);
    if (FAILED(reader->SetCurrentMediaType(audio, nullptr, wanted.Get())) ||
        FAILED(reader->GetCurrentMediaType(audio, &got))) {
        return false;
    }
    const UINT32 channels = std::max<UINT32>(1, MFGetAttributeUINT32(got.Get(), MF_MT_AUDIO_NUM_CHANNELS, 2));
    s.rate = static_cast<int>(MFGetAttributeUINT32(got.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000));
    const size_t limit = static_cast<size_t>(s.rate) * 20;
    while (s.l.size() < limit) {
        DWORD stream = 0, flags = 0;
        LONGLONG time = 0;
        ComPtr<IMFSample> sample;
        if (FAILED(reader->ReadSample(audio, 0, &stream, &flags, &time, &sample)) ||
            (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
            break;
        }
        ComPtr<IMFMediaBuffer> buffer;
        BYTE* data = nullptr;
        DWORD length = 0;
        if (!sample || FAILED(sample->ConvertToContiguousBuffer(&buffer)) ||
            FAILED(buffer->Lock(&data, nullptr, &length))) {
            continue;
        }
        const float* x = reinterpret_cast<const float*>(data);
        for (size_t i = 0; i < length / (sizeof(float) * channels) && s.l.size() < limit; i++) {
            s.l.push_back(x[i * channels]);
            s.r.push_back(x[i * channels + (channels > 1 ? 1 : 0)]);
        }
        buffer->Unlock();
    }
    if (s.l.empty()) return false;
    Level(s);
    return !s.l.empty();
}

////////////////////////////////////////////////////////////////////////////////
// Playing it.

std::vector<uint8_t> g_wav;            // PlaySound reads it while it plays.
std::vector<std::wstring> g_games;     // Lower case.

std::wstring Lower(std::wstring text) {
    if (!text.empty()) CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
    return text;
}

void LoadSettings() {
    PCWSTR name = Wh_GetStringSetting(L"sound");
    PCWSTR file = Wh_GetStringSetting(L"file");
    Sound sound;
    bool ready = false;
    if (!wcscmp(name, L"file")) {
        std::wstring path = file;
        path.erase(std::remove(path.begin(), path.end(), L'"'), path.end());  // As "Copy as path" gives it.
        wchar_t full[MAX_PATH * 2];
        const DWORD n = ExpandEnvironmentStringsW(path.c_str(), full, ARRAYSIZE(full));
        if (n && n <= ARRAYSIZE(full) && SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) {
            ready = !path.empty() && ReadFileSound(full, sound);
            MFShutdown();
        }
        if (!ready) Wh_Log(L"Can't play '%s': the drop instead", path.c_str());
    }
    if (!ready) sound = Make(name);
    PlaySoundW(nullptr, nullptr, 0);  // Lets go of the old one before it is replaced.
    g_wav = Wav(sound, Wh_GetIntSetting(L"volume"));
    Wh_FreeStringSetting(name);
    Wh_FreeStringSetting(file);
    g_games.clear();
    for (int i = 0;; i++) {
        PCWSTR game = Wh_GetStringSetting(L"games[%d]", i);
        const bool any = *game != 0;
        if (any) g_games.push_back(Lower(game));
        Wh_FreeStringSetting(game);
        if (!any) break;
    }
    if (g_games.empty()) g_games.push_back(L"worldoftanks.exe");
}

void Play() {
    if (!PlaySoundW(reinterpret_cast<PCWSTR>(g_wav.data()), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT))
        Wh_Log(L"PlaySound failed (%u)", GetLastError());
}

////////////////////////////////////////////////////////////////////////////////
// The taskbar button. Windows tells the shell (and whoever registers as one) each time a button blinks.

constexpr WPARAM kFlash = HSHELL_REDRAW | 0x8000;  // HSHELL_FLASH
constexpr ULONGLONG kSeriesMs = 4000;              // The next blink comes sooner: still the same call.
constexpr double kStartSeconds = 45;               // A game that is opening blinks too, when Windows keeps it back.

struct Blink {
    ULONGLONG last = 0;
};
std::map<HWND, Blink> g_blinks;
UINT g_shellMessage = 0, g_taskbarCreated = 0;

// The window's program is one of the games, and it has been open for a while.
bool IsGameWaiting(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
    if (!process) return false;
    wchar_t path[1024];
    DWORD size = ARRAYSIZE(path);
    std::wstring name;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) name = Lower(path);
    name = name.substr(name.find_last_of(L'\\') + 1);
    double seconds = kStartSeconds;
    FILETIME created, exited, kernel, user, now;
    if (GetProcessTimes(process, &created, &exited, &kernel, &user)) {
        GetSystemTimeAsFileTime(&now);
        const auto ticks = [](FILETIME t) { return (LONGLONG(t.dwHighDateTime) << 32) | t.dwLowDateTime; };
        seconds = (ticks(now) - ticks(created)) / 1e7;
    }
    CloseHandle(process);
    if (std::find(g_games.begin(), g_games.end(), name) == g_games.end()) return false;
    if (seconds < kStartSeconds) Wh_Log(L"%s blinked %.0f s after opening: not a battle", name.c_str(), seconds);
    return seconds >= kStartSeconds;
}

void OnBlink(HWND hwnd) {
    const ULONGLONG now = GetTickCount64();
    std::erase_if(g_blinks, [&](const auto& item) { return now - item.second.last > kSeriesMs; });
    Blink& blink = g_blinks[hwnd];
    const bool first = !blink.last;
    blink.last = now;
    if (!first || !IsGameWaiting(hwnd)) return;
    Wh_Log(L"The battle is about to begin");
    Play();
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == g_shellMessage && g_shellMessage) {
        if (wParam == kFlash) OnBlink(reinterpret_cast<HWND>(lParam));
        return 0;
    }
    if (message == g_taskbarCreated && g_taskbarCreated) {  // Explorer started again.
        DeregisterShellHookWindow(hwnd);
        RegisterShellHookWindow(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void Work() {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    LoadSettings();
    g_shellMessage = RegisterWindowMessageW(L"SHELLHOOK");
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvBattleSound";
    RegisterClassW(&wc);
    // A real top-level window, never shown: a message-only one doesn't get the shell's messages.
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
                                nullptr, wc.hInstance, nullptr);
    if (!hwnd || !RegisterShellHookWindow(hwnd)) Wh_Log(L"No shell messages (%u)", GetLastError());
    const HANDLE waits[] = {g_stop, g_change};
    for (;;) {
        const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            LoadSettings();
            Play();  // So the owner hears the choice.
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    }
    PlaySoundW(nullptr, nullptr, 0);
    if (hwnd) {
        DeregisterShellHookWindow(hwnd);
        DestroyWindow(hwnd);
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    if (SUCCEEDED(com)) CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////
// The mod's own process.

DWORD WINAPI KeepAlive(void*) {
    Sleep(INFINITE);
    return 0;
}

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

bool IsWindhawkProcess() {
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) return false;
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"windhawk.exe") == 0;
}

}  // namespace

BOOL Wh_ModInit() {
    DWORD session = 0;
    if (!IsWindhawkProcess() || (ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == 0))
        return FALSE;
    PCWSTR commandLine = GetCommandLineW();
    if (wcsstr(commandLine, L"-service")) return FALSE;
    PCWSTR toolMod = wcsstr(commandLine, L"-tool-mod");
    if (!toolMod) {
        g_role = Role::Launcher;
        return TRUE;
    }
    if (!wcsstr(toolMod, WH_MOD_ID)) return FALSE;  // Another mod's tool process.
    g_toolMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (!g_toolMutex) ExitProcess(1);
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        const DWORD wait = WaitForSingleObject(g_toolMutex, 8000);
        if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED) ExitProcess(1);
    }
    g_role = Role::Tool;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_change = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_worker = LvThread(L"Som da partida", [] { Work(); });
    if (HANDLE keep = CreateThread(nullptr, 0, KeepAlive, nullptr, 0, nullptr)) CloseHandle(keep);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
    Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,
                       reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role != Role::Launcher) return;
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) return;
    std::wstring commandLine = L"\"" + std::wstring(path) + L"\" -tool-mod \"" WH_MOD_ID L"\"";
    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel) kernel = GetModuleHandleW(L"kernel32.dll");
    using CreateProcessInternalW_t =
        BOOL(WINAPI*)(HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, WINBOOL, DWORD, LPVOID,
                      LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto createProcess =
        kernel ? reinterpret_cast<CreateProcessInternalW_t>(GetProcAddress(kernel, "CreateProcessInternalW")) : nullptr;
    if (!createProcess) return;
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (createProcess(nullptr, path, commandLine.data(), nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS, nullptr,
                      nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (g_role == Role::Tool) SetEvent(g_change);
}

void Wh_ModUninit() {
    if (g_role != Role::Tool) return;
    if (g_stop) SetEvent(g_stop);
    if (g_worker) WaitForSingleObject(g_worker, 5000);
    ExitProcess(0);
}
