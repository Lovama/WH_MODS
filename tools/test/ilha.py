"""Abre e fecha o painel da ilha sem o mouse (o clique simulado não chega a ela) e mede.

  python tools/test/ilha.py              painel aberto com o fundo parado e com ele mexendo, e uma segunda abertura
  python tools/test/ilha.py --som        sem criar a música de teste (há uma tocando de verdade)
  python tools/test/ilha.py --log        mostra também o Wh_Log do mod (tempos do clique, das partes do cartão)
  python tools/test/ilha.py --perfil     tira o perfil da linha da barra durante a abertura (amostra.py); com --parado,
                                         do painel já aberto
  python tools/test/ilha.py --larguras   só isto: a vaga da ilha na bandeja de cheia a zero, em passos de meio pixel,
                                         com o tempo de cada layout da barra (acha layout que não assenta)
  python tools/test/ilha.py --escondida  com a barra escondida (uma janela de teste maximizada na frente), junto com
                                         qualquer das outras: é assim que ela fica quase o tempo todo
  python tools/test/ilha.py --fecha      com a barra escondida: mostra a barra, abre o painel e clica fora dele; a barra só pode
                                         começar a descer depois de o painel sumir (P-035)
  python tools/test/ilha.py --abre Tidal abre o painel e clica nele com o mouse de verdade: na capa, na borda, ao lado dos botões e no título. O app que
                                         toca (o nome do .exe) tem de vir para a frente maximizado e o painel fechar; o botão do meio
                                         (pausa e volta) não pode abrir o app. No fim o app volta a ficar como estava. ~70 s; não cortar no meio
  python tools/test/ilha.py --desmonta   depois do painel, desmonta e monta a ilha sem descarregar a DLL, com os
                                         filhos da barra antes e depois
  python tools/test/ilha.py --troca 8    descarrega e carrega a ilha 8 vezes com a barra escondida, com a música
                                         começando e parando junto (era o que derrubava o Explorer, P-020); não compila
  python tools/test/ilha.py --travadas   com a barra escondida, começa uma música e a para, e diz quanto a barra demorou a
                                         responder (o normal é nunca passar de 30 ms, P-020); não compila
  python tools/test/ilha.py --mostra -- <comando>   segura a barra à mostra, com o mouse na borda, enquanto o comando roda

Compila uma cópia do mod com um gatilho (o evento Local\\lv-ilha-teste, visto pela linha de mídia), troca só a DLL no
registro do Windhawk, abre o painel por ele e, no fim, devolve a DLL de antes: o código do repositório, a versão e as
configurações não mudam. A música de teste é a das amostras, muda. Precisa do shell elevado e do PC livre: cobre a tela
com uma janela cinza por alguns segundos.
"""
import ctypes, ctypes.wintypes as w, os, re, shutil, subprocess, sys, threading, time, winreg

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(ROOT, r'mods\island-media-controls\island-media-controls-lv.wh.cpp')
WH = r'C:\Program Files\Windhawk'
MODS = r'C:\ProgramData\Windhawk\Engine\Mods\64'
KEY = r'SOFTWARE\Windhawk\Engine\Mods\local@island-media-controls-lv'
WAIT = '''        std::unique_lock lock(g_mediaCommandMutex);
        g_mediaCommandCv.wait_for('''
TRIGGER = '''        {
            static HANDLE lvTest = CreateEventW(nullptr, FALSE, FALSE, L"Local\\\\lv-ilha-teste");
            navigationWait = std::min<std::chrono::milliseconds>(navigationWait, std::chrono::milliseconds(150));
            if (lvTest && WaitForSingleObject(lvTest, 0) == WAIT_OBJECT_0 && g_taskbarWnd.load())
                LvOnWindowThread(g_taskbarWnd, [](void*) {
                    try { StartExpandRenderLoop(!g_expanded); }
                    catch (...) { Wh_Log(L"o painel falhou: 0x%08X", (unsigned)winrt::to_hresult().value); }
                }, nullptr);
            static HANDLE lvOut = CreateEventW(nullptr, FALSE, FALSE, L"Local\\\\lv-ilha-desmonta");
            if (lvOut && WaitForSingleObject(lvOut, 0) == WAIT_OBJECT_0 && g_taskbarWnd.load())
                LvOnWindowThread(g_taskbarWnd, [](void*) {
                    LvTestKids(L"antes"); RemoveIslandGrid(); LvTestKids(L"desmontada"); LvTestBack();
                }, nullptr);
            static HANDLE lvWide = CreateEventW(nullptr, FALSE, FALSE, L"Local\\\\lv-ilha-larguras");
            if (lvWide && WaitForSingleObject(lvWide, 0) == WAIT_OBJECT_0 && g_taskbarWnd.load())
                LvOnWindowThread(g_taskbarWnd, [](void*) { LvTestWidths(); }, nullptr, nullptr, 0);
            static bool lvWas = false;
            if (lvWas != g_expanded) Wh_Log(L"painel %s", (lvWas = g_expanded) ? L"aberto" : L"fechado");
        }
'''
HELPERS = '''
void RemoveIslandGrid() noexcept;
bool InjectIslandGrid();
void LvTestKids(const wchar_t* when) {
    try {
        auto root = GetTaskbarXamlRoot(g_taskbarWnd);
        auto grid = FindTaskbarRootGrid(root.Content().as<FrameworkElement>());
        Wh_Log(L"%s: %d filhos em %s (%.0f x %.0f)", when, (int)grid.Children().Size(), grid.Name().c_str(), grid.ActualWidth(), grid.ActualHeight());
        for (auto const& kid : grid.Children()) {
            auto f = kid.try_as<FrameworkElement>();
            auto* p = (unsigned long long*)winrt::get_abi(kid.as<winrt::Windows::Foundation::IUnknown>());
            wchar_t raw[1200]{}; int n = 0;
            for (int i = 0; i < 44; i++) n += swprintf_s(raw + n, 1200 - n, L" %llx", p[i]);
            Wh_Log(L"   filho %s '%s' %.0f x %.0f:%s", winrt::get_class_name(kid).c_str(), f ? f.Name().c_str() : L"", f ? f.ActualWidth() : 0., f ? f.ActualHeight() : 0., raw);
        }
    } catch (...) { Wh_Log(L"%s: filhos: 0x%08X", when, (unsigned)winrt::to_hresult().value); }
}
void LvTestWidths() {
    auto slot = [](double w) {
        if (g_islandReservationColumn) g_islandReservationColumn.Width({w, GridUnitType::Pixel});
        else if (g_islandReservationSpacer) g_islandReservationSpacer.Width(w);
    };
    if (!g_injectionParent || !(g_islandReservationColumn || g_islandReservationSpacer)) { Wh_Log(L"larguras: sem vaga"); return; }
    LARGE_INTEGER f, a, b; QueryPerformanceFrequency(&f);
    static int passes; static int events; static std::vector<std::wstring> trail;
    auto root = GetTaskbarXamlRoot(g_taskbarWnd).Content().as<FrameworkElement>();
    auto token = g_injectionParent.LayoutUpdated([](auto&&, auto&&) { passes++; });
    std::vector<std::pair<FrameworkElement, winrt::event_token>> all;
    auto walk = [&](auto&& self, xaml::DependencyObject const& node, int depth) -> void {
        if (depth > 60) return;
        if (auto f = node.try_as<FrameworkElement>()) all.push_back({f, f.SizeChanged([](auto&& who, xaml::SizeChangedEventArgs const& e) {
            try { if (++events > 60 && events <= 130) { auto f = who.template as<FrameworkElement>(); auto m = f.Margin(); wchar_t t[320];
                swprintf_s(t, L"%d (volta %d) %s#%s %.3f x %.3f -> %.3f x %.3f, margem %.3f,%.3f", events, passes, winrt::get_class_name(who).c_str(), f.Name().c_str(),
                    e.PreviousSize().Width, e.PreviousSize().Height, e.NewSize().Width, e.NewSize().Height, m.Left, m.Right);
                trail.push_back(t); } } catch (...) {}
        })});
        for (int i = 0, n = VisualTreeHelper::GetChildrenCount(node); i < n; i++) self(self, VisualTreeHelper::GetChild(node, i), depth + 1);
    };
    walk(walk, root, 0);
    RECT bar{}; GetWindowRect(g_taskbarWnd, &bar);
    double full = LvFullReservationExtent(), total = 0, worst = 0; int slow = 0, n = 0, most = 0;
    Wh_Log(L"larguras: vaga de %.2f, %s; barra em y %ld; %d elementos", full, g_islandReservationColumn ? L"coluna" : L"espaço", bar.top, (int)all.size());
    for (double w = full; w >= 0 && total < 9000; w -= .5) {
        passes = events = 0; trail.clear(); unsigned hr = 0;
        QueryPerformanceCounter(&a);
        try { slot(w); g_injectionParent.UpdateLayout(); } catch (...) { hr = (unsigned)winrt::to_hresult().value; }
        QueryPerformanceCounter(&b);
        double ms = (b.QuadPart - a.QuadPart) * 1000. / f.QuadPart; total += ms; n++; worst = std::max(worst, ms); most = std::max(most, passes);
        if (ms > 15 || hr || passes > 6) {
            if (++slow <= 12) Wh_Log(L"   vaga %.2f: %.1f ms, %d voltas, %d mudanças de tamanho, 0x%08X", w, ms, passes, events, hr);
            if (slow == 1) for (auto const& t : trail) Wh_Log(L"      %s", t.c_str());
        }
    }
    g_injectionParent.LayoutUpdated(token);
    try { slot(full); g_injectionParent.UpdateLayout(); } catch (...) { Wh_Log(L"larguras: volta 0x%08X", (unsigned)winrt::to_hresult().value); }
    for (auto const& [f, t] : all) f.SizeChanged(t);
    Wh_Log(L"larguras: %d medidas, média %.2f ms, pior %.1f ms, até %d voltas, %d fora do normal", n, total / n, worst, most, slow);
}
void LvTestBack() {
    SetTimer(nullptr, 0, 2500, [](HWND, UINT, UINT_PTR id, DWORD) {
        KillTimer(nullptr, id);
        LvTestKids(L"2,5 s depois"); bool ok = InjectIslandGrid(); LvTestKids(ok ? L"montada de novo" : L"não montou");
    });
}
'''
PDB = os.path.join(os.environ['TEMP'], 'lv-ilha-teste.pdb')  # Os nomes das funções do mod, para o perfil.
LOGFILE = os.path.join(os.environ['TEMP'], 'lv-ilha-teste.log')
LOGGER = '''#include <cstdarg>
#include <cstdio>
static void LvTestLog(int line, const wchar_t* format, ...) {
    static SRWLOCK lock = SRWLOCK_INIT;
    wchar_t text[2048]; va_list args; va_start(args, format); _vsnwprintf_s(text, 2048, _TRUNCATE, format, args); va_end(args);
    SYSTEMTIME t; GetLocalTime(&t);
    AcquireSRWLockExclusive(&lock);
    if (FILE* f = _wfopen(L"@LOG@", L"ab")) {
        char utf8[4096]; int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, utf8, 4096, nullptr, nullptr);
        fprintf(f, "%02d:%02d:%02d.%03d [%d] %s\\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, line, n > 0 ? utf8 : "?");
        fclose(f);
    }
    ReleaseSRWLockExclusive(&lock);
}
#undef Wh_Log
#define Wh_Log(message, ...) LvTestLog(__LINE__, L"" message, ##__VA_ARGS__)
#line 1
'''.replace('@LOG@', LOGFILE.replace('\\', '\\\\'))
u, k = ctypes.windll.user32, ctypes.windll.kernel32
k.OpenProcess.restype = k.CreateEventW.restype = w.HANDLE
k.SetEvent.argtypes = [w.HANDLE]
u.CreateWindowExW.restype = u.FindWindowW.restype = w.HWND
u.GetDC.restype = ctypes.c_void_p
WNDENUM = ctypes.WINFUNCTYPE(ctypes.c_bool, w.HWND, w.LPARAM)


def library(value=None):
    with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, KEY, 0, winreg.KEY_ALL_ACCESS | winreg.KEY_WOW64_64KEY) as key:
        old = winreg.QueryValueEx(key, 'LibraryFileName')[0]
        if value:
            winreg.SetValueEx(key, 'LibraryFileName', 0, winreg.REG_SZ, value)
        return old


def build(log, names=False, photo=False):
    text = open(SRC, encoding='utf-8').read()
    if photo:  # O painel aparece nas fotos do teste.
        text = re.sub(r'SetWindowDisplayAffinity\(([^,;]+),[^;]+?\)(?=[; )])', r'SetWindowDisplayAffinity(\1, 0)', text)
    assert text.count(WAIT) == 1, 'a espera da linha de mídia mudou: acertar WAIT'
    one = lambda code: ' '.join(re.sub(r'//.*', '', line).strip() for line in code.splitlines())  # noqa: E731
    head = '\nvoid MediaThreadProc('
    assert text.count(head) == 1, 'a linha de mídia mudou de nome: acertar HELPERS'
    text = text.replace(WAIT, one(TRIGGER) + WAIT).replace(head, '\n' + one(HELPERS) + head)
    if log:
        # As falhas que a saída do mod engole aparecem no registro.
        text = text.replace('try { operation(); } catch (...) {}',
                            'try { operation(); } catch (...) { Wh_Log(L"saída: 0x%08X", (unsigned)winrt::to_hresult().value); }')
        text, n = re.subn(r'(g_popupXamlSource\.Close\(\);\s*\} catch \(\.\.\.\) \{)', r'\1 Wh_Log(L"fechar o XAML do painel: 0x%08X", (unsigned)winrt::to_hresult().value);', text)
        text, m = re.subn(r'(children\.RemoveAt\(i\);.*?\} catch \(\.\.\.\) \{)', r'\1 Wh_Log(L"tirar a ilha: 0x%08X", (unsigned)winrt::to_hresult().value);', text, flags=re.S, count=1)
        assert n and m, 'a saída do mod mudou: acertar os avisos'
        text = LOGGER + text
    field = lambda n: re.search(rf'^// @{n}\s+(.*?)\s*$', text, re.M)[1]  # noqa: E731
    ini = open(os.path.join(WH, 'windhawk.ini'), 'rb').read().replace(b'\0', b'').decode('latin1')
    engine = os.path.join(WH, 'Engine', re.search(r'EnginePath=Engine\\(\S+)', ini)[1])
    dll = f'local@island-media-controls-lv_teste_{os.getpid()}.dll'
    subprocess.run([WH + r'\Compiler\bin\clang++.exe', '-std=c++23', '-O2', '-shared', '-DUNICODE', '-D_UNICODE',
                    '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-D_WIN32_IE=0x0A00', '-DNTDDI_VERSION=0x0A000008',
                    '-D__USE_MINGW_ANSI_STDIO=0', '-DWH_MOD', '-DWH_MOD_ID=L"local@island-media-controls-lv"',
                    f'-DWH_MOD_VERSION=L"{field("version")}"', engine + r'\64\windhawk.lib', '-x', 'c++', '-', '-include',
                    'windhawk_api.h', '-target', 'x86_64-w64-mingw32', '-Wl,--export-all-symbols', '-o',
                    os.path.join(MODS, dll)] + field('compilerOptions').split() +
                   (['-g', '-gcodeview', '-Wl,--pdb=' + PDB] if names else []),
                   input=text.encode('utf-8'), cwd=WH + r'\Compiler', check=True)
    return dll


def explorer():
    pid = w.DWORD()
    u.GetWindowThreadProcessId(u.FindWindowW('Shell_TrayWnd', None), ctypes.byref(pid))
    return pid.value


def pid_of(name):
    out = subprocess.run(['tasklist', '/fi', f'imagename eq {name}', '/fo', 'csv', '/nh'], capture_output=True).stdout
    return int(out.decode('cp850', 'replace').split('","')[1])


def cpu(pid):
    h = k.OpenProcess(0x1000, False, pid)
    t = [w.FILETIME() for _ in range(4)]
    k.GetProcessTimes(h, *[ctypes.byref(x) for x in t])
    k.CloseHandle(h)
    return sum(x.dwHighDateTime << 32 | x.dwLowDateTime for x in t[2:]) / 1e7


def loaded(pid, dll):
    h = k.OpenProcess(0x0410, False, pid)
    arr, need, name = (ctypes.c_void_p * 4096)(), w.DWORD(), ctypes.create_unicode_buffer(260)
    ps = ctypes.windll.psapi
    ps.EnumProcessModulesEx(h, arr, ctypes.sizeof(arr), ctypes.byref(need), 3)
    found = False
    for i in range(need.value // 8):
        ps.GetModuleBaseNameW(h, ctypes.c_void_p(arr[i]), name, 260)
        found = found or name.value.lower() == dll.lower()
    k.CloseHandle(h)
    return found


def bar_top():
    r = w.RECT()
    u.GetWindowRect(u.FindWindowW('Shell_TrayWnd', None), ctypes.byref(r))
    return r.top


def panel(pid):
    out = []

    def each(h, _):
        name, owner, r = ctypes.create_unicode_buffer(120), w.DWORD(), w.RECT()
        u.GetClassNameW(h, name, 120)
        u.GetWindowThreadProcessId(h, ctypes.byref(owner))
        u.GetWindowRect(h, ctypes.byref(r))
        if owner.value == pid and u.IsWindowVisible(h) and 'sland' in name.value:
            out.append((name.value, (r.left, r.top, r.right, r.bottom)))
        return True
    u.EnumWindows(WNDENUM(each), 0)
    return out


class Cover(threading.Thread):
    """Uma janela cinza na tela toda; com move=True, uma barra anda a cada quadro. Com front=True ela é maximizada e
    vai para a frente: a barra de tarefas se esconde. Com strip=n, os n pixels da esquerda são brancos."""

    def __init__(self, front=False, strip=0):
        super().__init__(daemon=True)
        self.move = self.end = False
        self.front, self.strip = front, strip
        self.start()
        time.sleep(.6)

    def run(self):
        g = ctypes.windll.gdi32
        g.CreateSolidBrush.restype = ctypes.c_void_p
        sw, sh = u.GetSystemMetrics(0), u.GetSystemMetrics(1)
        if self.front:
            h = u.CreateWindowExW(0, 'Static', 'fundo do teste', 0x11CF0000, 0, 0, sw, sh, None, None, None, None)
            u.SetCursorPos(sw // 2, sh // 2)  # Com o mouse sobre a barra ela não se esconde.
            u.mouse_event(1, 0, 0, 0, 0)  # Sem uma entrada própria o Windows não deixa ir para a frente.
            u.SetForegroundWindow(h)
        else:
            h = u.CreateWindowExW(0x08000080, 'Static', 'fundo do teste', 0x90000000, 0, 0, sw, sh - 60, None, None, None, None)
        dc = ctypes.c_void_p(u.GetDC(h))
        gray, bar, white = (ctypes.c_void_p(g.CreateSolidBrush(c)) for c in (0x303030, 0xC08040, 0xFFFFFF))
        full, m, n = w.RECT(0, 0, sw, sh - 60), w.MSG(), 0
        u.UpdateWindow(h)  # Antes de pintar: a pintura da própria janela, que viria depois, a deixaria branca.
        u.FillRect(dc, ctypes.byref(full), gray)
        u.FillRect(dc, ctypes.byref(w.RECT(0, 0, self.strip, sh - 60)), white)
        while not self.end:
            while u.PeekMessageW(ctypes.byref(m), None, 0, 0, 1):
                u.DispatchMessageW(ctypes.byref(m))
            if self.move:
                n += 1
                x = (n * 7) % sw
                u.FillRect(dc, ctypes.byref(w.RECT(0, sh - 700, sw, sh - 60)), gray)
                u.FillRect(dc, ctypes.byref(w.RECT(x, sh - 700, x + 80, sh - 60)), bar)
                ctypes.windll.dwmapi.DwmFlush()
            else:
                time.sleep(.02)
        u.DestroyWindow(h)


def measure(what, pid, dwm, secs):
    a, d, t = cpu(pid), cpu(dwm), time.perf_counter()
    time.sleep(secs)
    s = time.perf_counter() - t
    print(f'{what}: explorer {100 * (cpu(pid) - a) / s:.1f}% de um núcleo, dwm {100 * (cpu(dwm) - d) / s:.1f}%')


MUSIC = '''
$p = [Windows.Media.Playback.MediaPlayer,Windows.Media.Playback,ContentType=WindowsRuntime]::new()
$p.IsMuted = $true; $p.IsLoopingEnabled = $true
$p.Source = [Windows.Media.Core.MediaSource,Windows.Media.Core,ContentType=WindowsRuntime]::CreateFromUri([Uri]"%s")
$p.Play(); Start-Sleep 60''' % os.path.join(os.environ['LOCALAPPDATA'], r'lv-amostras\musica.mp3')


def play():
    return subprocess.Popen(['powershell', '-NoProfile', '-Command', MUSIC])


def swaps(times):
    """Troca a DLL instalada por uma cópia dela mesma, e de volta, com a barra escondida."""
    pid, before = explorer(), library()
    copy = f'local@island-media-controls-lv_teste_{os.getpid()}.dll'
    shutil.copyfile(os.path.join(MODS, before), os.path.join(MODS, copy))
    marker = os.path.join(os.environ['LOCALAPPDATA'], 'lv-teste-em-curso')
    cover, music, ok = Cover(True), play(), True
    time.sleep(3)
    print('barra', 'escondida' if bar_top() > u.GetSystemMetrics(1) - 20 else 'à mostra', '· Explorer', pid)
    try:
        for i in range(times):
            open(marker, 'w').close()
            if i % 2:
                music = play()
            else:
                music.kill()
            time.sleep(.35 + i % 4 * .15)  # Cada troca cai num ponto diferente da animação da vaga.
            new, old = (copy, before) if i % 2 == 0 else (before, copy)
            library(new)
            t = time.perf_counter()
            while time.perf_counter() - t < 15 and not (loaded(pid, new) and not loaded(pid, old)):
                time.sleep(.05)
            took = time.perf_counter() - t
            time.sleep(1.5)
            ok = explorer() == pid
            print(f'troca {i + 1}: {took:.1f} s · Explorer o mesmo: {ok}')
            if not ok:
                break
    finally:
        library(before)
        music.kill()
        time.sleep(4)
        print('devolvida', before, '· carregada:', loaded(explorer(), before), '· Explorer o mesmo:', explorer() == pid)
        cover.end = True
        time.sleep(.3)
        os.remove(os.path.join(MODS, copy))
    return 0 if ok else 1


def stalls():
    """A barra escondida muda de largura quando a música começa ou acaba: quanto ela fica sem responder?"""
    pid, bar, slow = explorer(), u.FindWindowW('Shell_TrayWnd', None), []
    open(os.path.join(os.environ['LOCALAPPDATA'], 'lv-teste-em-curso'), 'w').close()  # O vigia não age durante o teste.
    cover, end = Cover(True), time.time() + 8
    while not (hidden := bar_top() > u.GetSystemMetrics(1) - 20) and time.time() < end:
        time.sleep(.2)
    time.sleep(1)

    def ask(seconds, what):
        end = time.perf_counter() + seconds
        while time.perf_counter() < end:
            t, r = time.perf_counter(), ctypes.c_size_t()
            u.SendMessageTimeoutW(w.HWND(bar), 0, 0, 0, 0, 5000, ctypes.byref(r))
            if (ms := (time.perf_counter() - t) * 1000) > 30:
                slow.append(f'{ms:.0f} ms ({what})')
            time.sleep(.02)
    music = play()
    ask(7, 'começando')
    music.kill()
    ask(4, 'parando')
    cover.end = True
    time.sleep(1)
    ok = hidden and not slow and explorer() == pid
    print('barra', 'escondida' if hidden else 'à mostra (não vale)', '· acima de 30 ms:', ', '.join(slow) or 'nenhuma vez',
          '· Explorer o mesmo:', explorer() == pid, '→ OK' if ok else '→ RUIM')
    return 0 if ok else 1


def keep_bar(command):
    """Segura a barra à mostra com o mouse na borda de baixo enquanto o comando roda."""
    old, limit = w.POINT(), u.GetSystemMetrics(1) - 40
    u.GetCursorPos(ctypes.byref(old))
    run = None
    while run is None or run.poll() is None:
        if bar_top() > limit:
            u.SetCursorPos(300, u.GetSystemMetrics(1) - 1)
            u.mouse_event(1, 1, 0, 0, 0)
            u.mouse_event(1, ctypes.c_ulong(-1), 0, 0, 0)
        elif run is None:
            run = subprocess.Popen(command)
        time.sleep(.3)
    u.SetCursorPos(old.x, old.y)
    return run.returncode


def main(argv):
    u.SetProcessDPIAware()
    if '--mostra' in argv:
        return keep_bar(argv[argv.index('--') + 1:])
    if '--travadas' in argv:
        return stalls()
    if '--troca' in argv:
        return swaps(int(argv[argv.index('--troca') + 1]))
    log = os.path.join(os.environ['LOCALAPPDATA'], 'lv-quadros.log')
    start = os.path.getsize(log)
    pid, dwm = explorer(), pid_of('dwm.exe')
    dll = build('--log' in argv or '--larguras' in argv, '--perfil' in argv, '--abre' in argv)
    if os.path.exists(LOGFILE):
        os.remove(LOGFILE)
    music = cover = profile = None
    marker = os.path.join(os.environ['LOCALAPPDATA'], 'lv-teste-em-curso')  # O vigia não age durante o teste.
    open(marker, 'w').close()
    before = library(dll)
    try:
        for _ in range(60):
            time.sleep(.25)
            if loaded(pid, dll):
                break
        else:
            print('a versão de teste não carregou')
            return 1
        if '--abre' in argv:
            return click_card(pid, k.CreateEventW(None, False, False, 'Local\\lv-ilha-teste'), argv[argv.index('--abre') + 1])
        if '--som' not in argv:
            music = play()
        cover = Cover('--escondida' in argv or '--fecha' in argv)
        time.sleep(3)
        print('barra', 'escondida' if bar_top() > u.GetSystemMetrics(1) - 20 else 'à mostra', bar_top())
        def spy(secs):
            return subprocess.Popen([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'amostra.py'),
                                     '0', 'barra', secs, '--fundo', '60', '--tudo'], stdout=subprocess.PIPE)
        if '--larguras' in argv:
            if '--perfil' in argv:
                profile = spy('2')
                time.sleep(.5)
            k.SetEvent(k.CreateEventW(None, False, False, 'Local\\lv-ilha-larguras'))
            time.sleep(8 if '--escondida' in argv else 5)
            return 0
        event = k.CreateEventW(None, False, False, 'Local\\lv-ilha-teste')
        if '--fecha' in argv:
            return close_outside(pid, event)
        measure('painel fechado', pid, dwm, 2)
        if '--perfil' in argv and '--parado' not in argv:
            profile = spy('1.6')
            time.sleep(.5)
        k.SetEvent(event)
        time.sleep(2)
        if '--parado' in argv:
            profile = spy('2.5')
        print('janelas da ilha:', panel(pid) or 'nenhuma (o painel não abriu)')
        measure('painel aberto, fundo parado', pid, dwm, 3)
        cover.move = True
        measure('painel aberto, fundo mexendo', pid, dwm, 3)
        cover.move = False
        for _ in range(3):  # Fecha, abre de novo (a 2ª abertura, com tudo já criado) e fecha.
            k.SetEvent(event)
            time.sleep(1.5)
        if '--desmonta' in argv:
            k.SetEvent(k.CreateEventW(None, False, False, 'Local\\lv-ilha-desmonta'))
            time.sleep(6)
            print(f'desmontada: Explorer o mesmo: {explorer() == pid}')
    finally:
        print('troca com a barra', 'escondida' if bar_top() > u.GetSystemMetrics(1) - 20 else 'à mostra')
        library(before)
        if music:
            music.kill()
        finish(pid, before, dll, log, start, profile)
        if cover:
            cover.end = True
            time.sleep(.3)
    return 0


def close_outside(pid, event):
    """O clique fora do painel: a barra espera o painel sumir para descer?"""
    sw, sh, bad = u.GetSystemMetrics(0), u.GetSystemMetrics(1), 0
    for turn in range(3):
        u.SetCursorPos(300, sh - 1)
        for d in (1, -1):
            u.mouse_event(1, ctypes.c_ulong(d), 0, 0, 0)
        time.sleep(1)
        home = bar_top()
        k.SetEvent(event)
        time.sleep(1.2)
        if home > sh - 20 or not panel(pid):
            print(f'fecha {turn + 1}: não valeu (barra em {home}, painel {panel(pid) or "fechado"})')
            bad += 1
            continue
        u.SetCursorPos(sw // 2, sh // 3)
        time.sleep(.05)
        u.mouse_event(2, 0, 0, 0, 0)  # A ilha olha o botão num timer: um clique de 0 ms não existe para ela.
        t, gone, down, up = time.perf_counter(), None, None, False
        while (now := time.perf_counter() - t) < 2.5 and not (gone and down):
            if not up and now > .08:
                up = not u.mouse_event(4, 0, 0, 0, 0) or True
            gone = gone or (None if panel(pid) else now)
            down = down or (now if bar_top() > home + 1 else None)
            time.sleep(.002)
        ok = bool(gone and down and down >= gone - .006)
        bad += not ok
        say = lambda v: f'{v * 1000:.0f} ms' if v else 'nunca'  # noqa: E731
        print(f'fecha {turn + 1}: o painel some em {say(gone)}, a barra começa a descer em {say(down)} → {"OK" if ok else "RUIM"}')
        time.sleep(.8)
    return bad


def click_card(pid, event, app):
    """Cada clique no painel, e como ficou a janela do app."""
    from PIL import ImageGrab
    out = subprocess.run(['tasklist', '/fi', f'imagename eq {app}.exe', '/fo', 'csv', '/nh'], capture_output=True).stdout.decode('cp850', 'replace')
    pids = {int(line.split('","')[1]) for line in out.splitlines() if line.startswith('"')}
    found, sh, bad = [], u.GetSystemMetrics(1), 0

    def each(h, _):
        owner = w.DWORD()
        u.GetWindowThreadProcessId(w.HWND(h), ctypes.byref(owner))
        if owner.value in pids and u.IsWindowVisible(w.HWND(h)) and u.GetWindowTextLengthW(w.HWND(h)):
            found.append(h)
        return True
    u.EnumWindows(WNDENUM(each), 0)
    if not found:
        print(f'{app} sem janela: abra antes')
        return 1
    window, old = w.HWND(found[0]), w.POINT()
    was, front = u.IsIconic(window), u.GetForegroundWindow()
    u.GetCursorPos(ctypes.byref(old))
    for what, fx, fy, state in (('capa', .5, .25, 6), ('capa, app na bandeja', .5, .25, 0), ('borda do vidro', .085, .6, 9), ('ao lado dos botões', .2, .79, 9), ('título', .3, .63, 9), ('botão do meio', .5, .788, 6), ('botão do meio', .5, .788, 6)):
        u.ShowWindow(window, 9) if state == 9 else None  # Pequena (restaurada) ou minimizada.
        if state == 9 and u.IsZoomed(window):
            u.ShowWindow(window, 9)
        elif state != 9:
            u.ShowWindow(window, 9) if state == 0 else None
            u.ShowWindow(window, state)
        time.sleep(.6)
        before = 'escondida' if not u.IsWindowVisible(window) else 'minimizada' if u.IsIconic(window) else 'maximizada' if u.IsZoomed(window) else 'pequena'
        u.SetCursorPos(300, sh - 1)
        for d in (1, -1):
            u.mouse_event(1, ctypes.c_ulong(d), 0, 0, 0)
        time.sleep(1)
        k.SetEvent(event)
        time.sleep(1.3)
        open_now = panel(pid)
        if not open_now:
            print(f'{what}: o painel não abriu')
            bad += 1
            continue
        l, t, r, b = max((x[1] for x in open_now), key=lambda q: (q[2] - q[0]) * (q[3] - q[1]))
        if what == 'capa':
            ImageGrab.grab((l, t, r, b)).save(os.path.join(os.environ['TEMP'], 'lv-ilha-painel.png'))
            print('painel', (l, t, r, b), 'foto em %TEMP%\\lv-ilha-painel.png')
        x, y = int(l + (r - l) * fx), int(t + (b - t) * fy)
        u.SetCursorPos(x - 2, y)
        u.mouse_event(1, 2, 0, 0, 0)
        time.sleep(.25)
        u.mouse_event(2, 0, 0, 0, 0)
        time.sleep(.09)
        u.mouse_event(4, 0, 0, 0, 0)
        time.sleep(4 if state == 0 else 1.4)
        after = 'minimizada' if u.IsIconic(window) else 'maximizada' if u.IsZoomed(window) else 'pequena'
        opens = 'botão' not in what
        ok = (after == 'maximizada' and u.GetForegroundWindow() == window.value and not panel(pid)) if opens else after == before and bool(panel(pid))
        bad += not ok
        print(f'{what}: {before} → {after}, na frente: {u.GetForegroundWindow() == window.value}, painel {"aberto" if panel(pid) else "fechado"} → {"OK" if ok else "RUIM"}')
        if panel(pid):
            k.SetEvent(event)
            time.sleep(.7)
    u.ShowWindow(window, 6 if was else 3)
    u.SetForegroundWindow(w.HWND(front))
    u.SetCursorPos(old.x, old.y)
    return bad


def finish(pid, before, dll, log, start, profile):
    for _ in range(40):
        time.sleep(.25)
        if loaded(pid, before) and not loaded(pid, dll):
            break
    print('devolvida', before, '· carregada:', loaded(pid, before))
    time.sleep(6)  # Uma saída mal feita derruba o Explorer segundos depois.
    print('Explorer o mesmo:', explorer() == pid)
    try:
        os.remove(os.path.join(MODS, dll))
    except OSError as e:
        print('a DLL de teste ficou:', e)
    with open(log, encoding='utf-8', errors='replace') as f:
        f.seek(start)
        print(''.join(line for line in f if 'island' in line) or 'nenhuma linha da ilha no lv-quadros.log')
    if profile:
        print(profile.communicate(timeout=60)[0].decode('utf-8', 'replace'))
    if os.path.exists(LOGFILE):
        print(open(LOGFILE, encoding='utf-8', errors='replace').read())


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
