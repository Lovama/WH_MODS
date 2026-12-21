// ==WindhawkMod==
// @id              taskbar-smooth-motion-lv
// @name            Taskbar Smooth Motion (lv)
// @description     Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, tudo pela GPU
// @version         1.0-lv.7
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Smooth Motion (lv)

Quando um app abre ou fecha, os ícones da barra de tarefas **deslizam** até
o novo lugar em vez de pular.

- Botões novos crescem e aparecem; os que fecham diminuem e somem.
- O fundo do dock (tema DockLike) estica e encolhe junto com os ícones.
- O indicador do app ativo cresce e diminui com suavidade.
- Tudo roda no compositor do Windows, pela GPU, no ritmo do monitor.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- slideIcons: true
  $name: Icons glide to their new place
- iconInOut: true
  $name: New buttons grow in, closing buttons fade out
- dockBackground: true
  $name: Dock background follows the icons
- hoverSpring: true
  $name: Icon grows under the mouse and shrinks when pressed (instant)
- runningIndicator: true
  $name: Running indicator grows and shrinks smoothly
- durationMs: 320
  $name: Glide duration (ms)
- hoverScale: 108
  $name: Icon size under the mouse (%)
- pressScale: 88
  $name: Icon size while pressed (%)
- debugLog: false
  $name: Detailed log
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
// ==lv-shared lv-na-linha== (tools/shared.py copia shared/lv-na-linha.h; editar lá, não aqui)
// lv: roda uma função na linha de execução de uma janela, a partir do LAÇO DE MENSAGENS dela, e espera acabar.
//   LvOnWindowThread(janela, [](void* p) { ... }, p, &rodou, 200)
// Devolve true se a função rodou sem exceção. "rodou" diz se ela chegou a começar. O número é quanto esperar por uma
// linha ocupada antes de nem tentar (0: tenta de qualquer jeito; o descarregamento do mod usa 0). Mais um número limita
// a espera pela vez da função: só para um gancho que roda na partida do Explorer, quando a outra linha pode estar
// esperando pela nossa. Depois dele a função não roda mais.
//
// O RunFromWindowThread de costume dos mods do Windhawk roda a função dentro de um SendMessage. A linha da barra de
// tarefas atende mensagens enviadas também no MEIO do layout do XAML: com a barra escondida, cada mudança de largura
// da bandeja chama ShowWindow/SetWindowPos lá de dentro (TrayUI::InvisibleUnhide). Tirar um elemento da barra nessa
// hora deixava o laço do XAML com um filho já destruído e o Explorer caía (P-020). A mensagem postada só sai pelo
// laço de mensagens, nunca dentro de um layout. De quebra, ali o COM pode chamar outros processos (dentro de um
// SendMessage ele recusa: RPC_E_CANTCALLOUT_ININPUTSYNCCALL).
struct LvThreadCall {
    void (*proc)(void*);
    void* param;
    HANDLE done;
    bool ran = false, ok = false;
};

inline UINT LvThreadCallMessage() {
    static const UINT message = RegisterWindowMessageW(L"LvOnWindowThread");
    return message;
}

inline LRESULT CALLBACK LvThreadCallHook(int code, WPARAM wParam, LPARAM lParam) {
    auto msg = reinterpret_cast<MSG*>(lParam);
    // O wParam da mensagem é o endereço deste gancho: a cópia desta peça em outro mod não atende as nossas.
    if (code == HC_ACTION && (wParam & PM_REMOVE) && msg->message == LvThreadCallMessage() &&
        msg->wParam == reinterpret_cast<WPARAM>(&LvThreadCallHook)) {
        auto call = reinterpret_cast<LvThreadCall*>(msg->lParam);
        *msg = {};
        call->ran = true;
        try {
            call->proc(call->param);
            call->ok = true;
        } catch (...) {
            Wh_Log(L"exception in a call on another thread");
        }
        SetEvent(call->done);  // Daqui em diante "call" pode não existir mais.
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

inline bool LvOnWindowThread(HWND hwnd, void (*proc)(void*), void* param, bool* ran = nullptr, UINT probeMs = 200,
                             DWORD waitMs = INFINITE) {
    if (ran) *ran = false;
    const DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        if (ran) *ran = true;
        try {
            proc(param);
            return true;
        } catch (...) {
            Wh_Log(L"exception in a call on this thread");
            return false;
        }
    }
    if (probeMs && !SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, probeMs, nullptr)) {
        Wh_Log(L"the window's thread is busy");
        return false;
    }
    LvThreadCall call{proc, param, CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    HANDLE waits[2] = {call.done, OpenThread(SYNCHRONIZE, FALSE, tid)};
    // Enquanto espera, atende as mensagens enviadas às janelas desta linha: a outra pode estar esperando por elas.
    auto wait = [&waits](DWORD ms) {
        const ULONGLONG until = GetTickCount64() + ms;
        for (;;) {
            const ULONGLONG now = GetTickCount64();
            const DWORD left = ms == INFINITE ? INFINITE : now < until ? static_cast<DWORD>(until - now) : 0;
            const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, left, QS_SENDMESSAGE, 0);
            if (r == WAIT_FAILED) return WaitForMultipleObjects(2, waits, FALSE, left);
            if (r != WAIT_OBJECT_0 + 2) return r;
            MSG m;
            PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
        }
    };
    HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid) : nullptr;
    // Para a linha, e não para a janela: uma mensagem de janela some se a janela for destruída antes.
    if (hook && PostThreadMessageW(tid, LvThreadCallMessage(), reinterpret_cast<WPARAM>(&LvThreadCallHook),
                                   reinterpret_cast<LPARAM>(&call))) {
        wait(waitMs);
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
        // O evento é sinalizado de dentro do gancho: antes de voltar (e, quem sabe, descarregar esta DLL), espera a
        // linha sair dele. Ela só responde a uma mensagem enviada depois de voltar ao seu laço.
        HWND alive = IsWindow(hwnd) ? hwnd : nullptr;
        if (!alive) {
            EnumThreadWindows(tid, [](HWND h, LPARAM out) -> BOOL {
                *reinterpret_cast<HWND*>(out) = h;
                return FALSE;
            }, reinterpret_cast<LPARAM>(&alive));
        }
        if (alive) SendMessageTimeoutW(alive, WM_NULL, 0, 0, SMTO_NORMAL, 5000, nullptr);
        if (call.ran) wait(INFINITE);  // O limite acabou com ela já rodando: "call" é desta pilha.
    }
    if (waits[1]) CloseHandle(waits[1]);
    if (call.done) CloseHandle(call.done);
    if (ran) *ran = call.ran;
    return call.ok;
}
// ==/lv-shared lv-na-linha==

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

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wfn = winrt::Windows::Foundation::Numerics;
namespace wuc = winrt::Windows::UI::Composition;
namespace xaml = winrt::Windows::UI::Xaml;
namespace xc = winrt::Windows::UI::Xaml::Controls;
namespace xh = winrt::Windows::UI::Xaml::Hosting;
namespace xi = winrt::Windows::UI::Xaml::Input;
namespace xm = winrt::Windows::UI::Xaml::Media;

using xaml::FrameworkElement;
using xaml::UIElement;
using xm::VisualTreeHelper;

namespace {

struct Settings {
    bool slideIcons = true;
    bool iconInOut = true;
    bool dockBackground = true;
    bool hoverSpring = true;
    bool runningIndicator = true;
    int durationMs = 320;
    float hoverScale = 1.08f;
    float pressScale = 0.88f;
    bool debugLog = false;
} g_settings;

#define LOGD(...)                  \
    do {                           \
        if (g_settings.debugLog) { \
            Wh_Log(__VA_ARGS__);   \
        }                          \
    } while (0)

std::atomic<bool> g_unloading;
std::atomic<HWND> g_taskbarWnd;

////////////////////////////////////////////////////////////////////////////////
// Getting to the taskbar's XAML (same route as Taskbar Styler / Island Media
// Controls: TaskbarHost holds the taskbar's root element).

using CTaskBand_GetTaskbarHost_t = void(WINAPI*)(void* pThis, void* result);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
using Std_Ref_Decref_t = void(WINAPI*)(void* pThis);
using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);

void* CTaskBand_ITaskListWndSite_vftable;
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original;
Std_Ref_Decref_t Std_Ref_Decref_Original;
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original;

HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM param) -> BOOL {
            DWORD pid = 0;
            wchar_t className[64]{};
            if (GetWindowThreadProcessId(hwnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(param) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

xaml::XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    HWND taskSwWnd =
        reinterpret_cast<HWND>(GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }
    void* taskBandForSite = taskBand;
    for (int i = 0; i < 20; ++i) {
        if (*reinterpret_cast<void**>(taskBandForSite) ==
            CTaskBand_ITaskListWndSite_vftable) {
            break;
        }
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
        if (i == 19) {
            return nullptr;
        }
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForSite, taskbarHostSharedPtr);
    auto releaseTaskbarHost = [&] {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
            taskbarHostSharedPtr[1] = nullptr;
        }
    };
    if (!taskbarHostSharedPtr[0] || !TaskbarHost_FrameHeight_Original) {
        releaseTaskbarHost();
        return nullptr;
    }

    // TaskbarHost::FrameHeight starts with "sub rsp, N; add rcx, OFFSET":
    // OFFSET is where TaskbarHost keeps its root element.
    const BYTE* bytes =
        reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (!(bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
          bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 &&
          bytes[7] <= 0x7F)) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight code");
        releaseTaskbarHost();
        return nullptr;
    }
    size_t elementOffset = bytes[7];

    auto elementUnknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + elementOffset);
    FrameworkElement taskbarElement{nullptr};
    if (elementUnknown) {
        elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                       winrt::put_abi(taskbarElement));
    }

    auto root = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    releaseTaskbarHost();
    return root;
}

using WindowThreadProc = void (*)(void* param);

////////////////////////////////////////////////////////////////////////////////
// Tree helpers.

FrameworkElement FindChildByName(FrameworkElement const& root,
                                 std::wstring_view name,
                                 int depth = 32) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child =
            VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (child.Name() == name) {
            return child;
        }
        if (auto found = FindChildByName(child, name, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

template <typename T>
T FindChildOfType(FrameworkElement const& root, int depth = 8) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (auto typed = child.try_as<T>()) {
            return typed;
        }
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (auto found = FindChildOfType<T>(fe, depth - 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Animation helpers. Animations go through the element's composition
// properties (UIElement.StartAnimation on Translation/Scale/Opacity), so they
// run in the compositor at the display's refresh rate. A new animation starts
// from the property's current, possibly still animating value
// (this.StartingValue), so interrupted motion continues without a jump.

struct AnimationState {
    wuc::Compositor compositor{nullptr};
    wuc::CompositionEasingFunction glideEasing{nullptr};
    wuc::CompositionEasingFunction outEasing{nullptr};
};

AnimationState g_anim;

wf::TimeSpan Ms(double ms) {
    return wf::TimeSpan{(int64_t)(ms * 10000)};
}

float Snap(double value) {
    return (float)value;
}

// Elements whose composition properties Windows already drives through
// their handout visual: XAML refuses the UIElement properties there, so our
// animations go to the same handout visual (still on the GPU).
std::unordered_set<void*> g_handoutElements;

void StartElementAnimation(UIElement const& element,
                           PCWSTR property,
                           wuc::CompositionAnimation const& animation) {
    void* key = winrt::get_abi(element);
    animation.Target(property);
    if (!g_handoutElements.contains(key)) {
        try {
            element.StartAnimation(animation);
            return;
        } catch (...) {
            LOGD(L"UIElement.StartAnimation(%s) failed: %08X, using the "
                 L"handout visual",
                 property, winrt::to_hresult());
            g_handoutElements.insert(key);
        }
    }
    try {
        if (wcscmp(property, L"Translation") == 0) {
            xh::ElementCompositionPreview::SetIsTranslationEnabled(element,
                                                                   true);
        }
        xh::ElementCompositionPreview::GetElementVisual(element)
            .StartAnimation(property, animation);
    } catch (...) {
        LOGD(L"Visual.StartAnimation(%s) failed: %08X", property,
             winrt::to_hresult());
    }
}

void SetCenter(UIElement const& element, wfn::float3 center) {
    void* key = winrt::get_abi(element);
    if (!g_handoutElements.contains(key)) {
        try {
            element.CenterPoint(center);
            return;
        } catch (...) {
            g_handoutElements.insert(key);
        }
    }
    try {
        xh::ElementCompositionPreview::GetElementVisual(element).CenterPoint(
            center);
    } catch (...) {
    }
}

// Whether something other than this mod has moved the element (dragging a
// button): its translation is left alone then.
bool HasForeignTranslation(UIElement const& element) {
    if (g_handoutElements.contains(winrt::get_abi(element))) {
        return false;
    }
    try {
        auto own = element.Translation();
        return own.x != 0 || own.y != 0;
    } catch (...) {
        g_handoutElements.insert(winrt::get_abi(element));
        return false;
    }
}

// Glide from (current + offset) back to the layout position.
void AnimateTranslationFrom(UIElement const& element, wfn::float3 offset) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.SetVector3Parameter(L"offset", offset);
    anim.InsertExpressionKeyFrame(0.0f, L"this.StartingValue + offset");
    anim.InsertKeyFrame(1.0f, wfn::float3{0, 0, 0}, g_anim.glideEasing);
    anim.Duration(Ms(g_settings.durationMs));
    StartElementAnimation(element, L"Translation", anim);
}

// Scale from (current * factor) back to the given end value.
void AnimateScaleFrom(UIElement const& element,
                      wfn::float3 factor,
                      wfn::float3 end,
                      double durationMs) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.SetVector3Parameter(L"factor", factor);
    anim.InsertExpressionKeyFrame(0.0f, L"this.StartingValue * factor");
    anim.InsertKeyFrame(1.0f, end, g_anim.glideEasing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Scale", anim);
}

void AnimateScaleFromTo(UIElement const& element,
                        wfn::float3 from,
                        wfn::float3 to,
                        double durationMs,
                        wuc::CompositionEasingFunction const& easing) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.InsertKeyFrame(0.0f, from);
    anim.InsertKeyFrame(1.0f, to, easing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Scale", anim);
}

void AnimateOpacityFromTo(UIElement const& element,
                          float from,
                          float to,
                          double durationMs,
                          wuc::CompositionEasingFunction const& easing) {
    auto anim = g_anim.compositor.CreateScalarKeyFrameAnimation();
    anim.InsertKeyFrame(0.0f, from);
    anim.InsertKeyFrame(1.0f, to, easing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Opacity", anim);
}

// lv: hover and press change the size on the next frame (the pointer is
// always instant, and nothing springs).
void SnapScaleTo(UIElement const& element, float scale) {
    auto snap = g_anim.compositor.CreateVector3KeyFrameAnimation();
    snap.InsertKeyFrame(1.0f, wfn::float3{scale, scale, 1});
    snap.Duration(Ms(1));
    StartElementAnimation(element, L"Scale", snap);
}

// Puts an element back at rest: a 1 ms animation to the resting values
// replaces whatever ours left on it.
void ResetFacades(UIElement const& element) {
    try {
        auto t = g_anim.compositor.CreateVector3KeyFrameAnimation();
        t.InsertKeyFrame(1.0f, wfn::float3{0, 0, 0});
        t.Duration(Ms(1));
        StartElementAnimation(element, L"Translation", t);
        auto s = g_anim.compositor.CreateVector3KeyFrameAnimation();
        s.InsertKeyFrame(1.0f, wfn::float3{1, 1, 1});
        s.Duration(Ms(1));
        StartElementAnimation(element, L"Scale", s);
        auto o = g_anim.compositor.CreateScalarKeyFrameAnimation();
        o.InsertKeyFrame(1.0f, 1.0f);
        o.Duration(Ms(1));
        StartElementAnimation(element, L"Opacity", o);
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Tracking the taskbar's buttons.

struct Rect {
    double x = 0, y = 0, w = 0, h = 0;
};

struct TrackedButton {
    FrameworkElement element{nullptr};
    FrameworkElement icon{nullptr};       // Image#Icon (hover, ghost).
    FrameworkElement indicator{nullptr};  // Rectangle#RunningIndicator.
    xm::ImageSource iconSource{nullptr};
    Rect rect;
    Rect iconRect;  // Relative to the button.
    double indicatorWidth = 0;
    bool indicatorShown = false;
    bool present = false;
    bool hovered = false;
    bool pressed = false;
    bool handlersAdded = false;
    UINT seenScan = 0;
};

struct TaskbarState {
    xaml::XamlRoot xamlRoot{nullptr};
    FrameworkElement root{nullptr};      // XamlRoot content.
    FrameworkElement repeater{nullptr};  // ItemsRepeater#TaskbarFrameRepeater
    xc::Panel rootGrid{nullptr};         // Its parent (TaskbarFrame RootGrid).
    FrameworkElement dock{nullptr};      // Taskbar.TaskbarBackground > Grid.
    xc::Canvas overlay{nullptr};         // Ghosts of closing buttons.
    Rect dockRect;
    bool dockKnown = false;
    double rootWidth = 0, rootHeight = 0;
    UINT scan = 0;
    bool baselineDone = false;
    winrt::event_token layoutUpdatedToken{};
    winrt::event_token unloadedToken{};
    std::unordered_map<void*, TrackedButton> buttons;
    UINT_PTR retryTimer = 0;
    int retryCount = 0;
};

TaskbarState* g_state;  // Only touched on the taskbar thread.

// Timers that remove ghosts; a DispatcherQueueTimer must stay referenced to
// tick.
std::vector<winrt::Windows::System::DispatcherQueueTimer> g_ghostTimers;

wf::IInspectable g_pointerEnteredHandler{nullptr};
wf::IInspectable g_pointerExitedHandler{nullptr};
wf::IInspectable g_pointerPressedHandler{nullptr};
wf::IInspectable g_pointerReleasedHandler{nullptr};
wf::IInspectable g_pointerCaptureLostHandler{nullptr};

bool RectOf(FrameworkElement const& element,
            UIElement const& relativeTo,
            Rect* rect) {
    try {
        // lv.6: the layout place, without this mod's own Translation on the
        // element. TransformToVisual counts it, so a button still gliding
        // looked moved again on the next layout pass and glided back: the
        // icons shook (+22, -22 px) when an app opened or closed. The
        // parent's place plus the element's layout offset leaves it out.
        auto parent = VisualTreeHelper::GetParent(element).try_as<UIElement>();
        wf::Point point;
        if (parent) {
            point = parent.TransformToVisual(relativeTo).TransformPoint({0, 0});
            auto offset = element.ActualOffset();
            point.X += offset.x;
            point.Y += offset.y;
        } else {
            point = element.TransformToVisual(relativeTo).TransformPoint({0, 0});
        }
        rect->x = point.X;
        rect->y = point.Y;
        rect->w = element.ActualWidth();
        rect->h = element.ActualHeight();
        return true;
    } catch (...) {
        return false;
    }
}

TrackedButton* FindTracked(wf::IInspectable const& sender) {
    if (!g_state || !sender) {
        return nullptr;
    }
    auto it = g_state->buttons.find(winrt::get_abi(
        sender.try_as<FrameworkElement>()));
    return it == g_state->buttons.end() ? nullptr : &it->second;
}

void UpdateHoverScale(TrackedButton& button) {
    if (!g_settings.hoverSpring || !button.icon) {
        return;
    }
    float target = button.pressed   ? g_settings.pressScale
                   : button.hovered ? g_settings.hoverScale
                                    : 1.0f;
    double w = button.icon.ActualWidth(), h = button.icon.ActualHeight();
    SetCenter(button.icon, wfn::float3{Snap(w / 2), Snap(h / 2), 0});
    SnapScaleTo(button.icon, target);
}

void CreatePointerHandlers() {
    if (g_pointerEnteredHandler) {
        return;
    }
    auto onEnter = [](wf::IInspectable const& sender,
                      xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->hovered = true;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onExit = [](wf::IInspectable const& sender,
                     xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->hovered = false;
                b->pressed = false;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onPress = [](wf::IInspectable const& sender,
                      xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->pressed = true;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onRelease = [](wf::IInspectable const& sender,
                        xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->pressed = false;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    g_pointerEnteredHandler = winrt::box_value(xi::PointerEventHandler(onEnter));
    g_pointerExitedHandler = winrt::box_value(xi::PointerEventHandler(onExit));
    g_pointerPressedHandler = winrt::box_value(xi::PointerEventHandler(onPress));
    g_pointerReleasedHandler =
        winrt::box_value(xi::PointerEventHandler(onRelease));
    g_pointerCaptureLostHandler =
        winrt::box_value(xi::PointerEventHandler(onExit));
}

void AddPointerHandlers(TrackedButton& button) {
    if (button.handlersAdded) {
        return;
    }
    try {
        CreatePointerHandlers();
        auto& e = button.element;
        // handledEventsToo: the taskbar's buttons mark these as handled.
        e.AddHandler(UIElement::PointerEnteredEvent(), g_pointerEnteredHandler,
                     true);
        e.AddHandler(UIElement::PointerExitedEvent(), g_pointerExitedHandler,
                     true);
        e.AddHandler(UIElement::PointerPressedEvent(), g_pointerPressedHandler,
                     true);
        e.AddHandler(UIElement::PointerReleasedEvent(),
                     g_pointerReleasedHandler, true);
        e.AddHandler(UIElement::PointerCaptureLostEvent(),
                     g_pointerCaptureLostHandler, true);
        button.handlersAdded = true;
    } catch (...) {
        LOGD(L"AddHandler failed: %08X", winrt::to_hresult());
    }
}

void RemovePointerHandlers(TrackedButton& button) {
    if (!button.handlersAdded) {
        return;
    }
    try {
        auto& e = button.element;
        e.RemoveHandler(UIElement::PointerEnteredEvent(),
                        g_pointerEnteredHandler);
        e.RemoveHandler(UIElement::PointerExitedEvent(),
                        g_pointerExitedHandler);
        e.RemoveHandler(UIElement::PointerPressedEvent(),
                        g_pointerPressedHandler);
        e.RemoveHandler(UIElement::PointerReleasedEvent(),
                        g_pointerReleasedHandler);
        e.RemoveHandler(UIElement::PointerCaptureLostEvent(),
                        g_pointerCaptureLostHandler);
    } catch (...) {
    }
    button.handlersAdded = false;
}

// No BrushTransition on the button backgrounds: XAML only supports it
// between SolidColorBrush values, and the DockLike theme paints them with
// AcrylicBrush, so the first hover or state change made XAML throw and crash
// explorer (Windows.UI.Xaml.dll 0xc000027b). The hover highlight stays
// instant.

void FillButtonParts(TrackedButton& button) {
    if (!button.icon) {
        button.icon = FindChildByName(button.element, L"Icon", 6);
        if (button.icon && !button.icon.try_as<xc::Image>()) {
            // Only Image icons: other kinds (animated Start logo) keep their
            // own animations.
            button.icon = nullptr;
        }
    }
    if (!button.indicator) {
        button.indicator =
            FindChildByName(button.element, L"RunningIndicator", 6);
    }
    // lv: the icon and the running indicator are animated through their
    // handout visual from the start. Windows animates the icon's press
    // through GetElementVisual (SharedAnimations::StartItemPressedScaleAnimation);
    // once this mod had used the UIElement facades on it (hover/press scale,
    // right after Explorer starts), that call failed with E_ACCESSDENIED and
    // Explorer went down (0xc000027b) on the first press of a taskbar button.
    // The key is the IUIElement pointer, as StartElementAnimation sees it
    // (a FrameworkElement's own pointer is another interface).
    if (button.icon) {
        g_handoutElements.insert(winrt::get_abi(button.icon.as<UIElement>()));
    }
    if (button.indicator) {
        g_handoutElements.insert(
            winrt::get_abi(button.indicator.as<UIElement>()));
    }
    if (button.icon) {
        if (auto image = button.icon.try_as<xc::Image>()) {
            if (auto source = image.Source()) {
                button.iconSource = source;
            }
        }
        RectOf(button.icon, button.element, &button.iconRect);
    }
}

void SpawnGhost(TrackedButton const& button) {
    if (!g_state->overlay || !button.iconSource || button.iconRect.w <= 0) {
        return;
    }
    Rect overlayRect;
    if (!RectOf(g_state->overlay, g_state->root, &overlayRect)) {
        return;
    }
    try {
        xc::Image ghost;
        ghost.Source(button.iconSource);
        ghost.Width(button.iconRect.w);
        ghost.Height(button.iconRect.h);
        ghost.Stretch(xm::Stretch::Uniform);
        ghost.IsHitTestVisible(false);
        xc::Canvas::SetLeft(ghost,
                            button.rect.x + button.iconRect.x - overlayRect.x);
        xc::Canvas::SetTop(ghost,
                           button.rect.y + button.iconRect.y - overlayRect.y);
        g_state->overlay.Children().Append(ghost);
        ghost.CenterPoint(wfn::float3{Snap(button.iconRect.w / 2),
                                      Snap(button.iconRect.h / 2), 0});
        double duration = std::max(120.0, g_settings.durationMs * 0.7);
        AnimateScaleFromTo(ghost, {1, 1, 1}, {0.6f, 0.6f, 1}, duration,
                           g_anim.outEasing);
        AnimateOpacityFromTo(ghost, 1, 0, duration, g_anim.outEasing);

        // Remove it once the animation is over.
        auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (queue) {
            auto timer = queue.CreateTimer();
            timer.Interval(Ms(duration + 40));
            timer.IsRepeating(false);
            xc::Canvas overlay = g_state->overlay;
            timer.Tick([ghost, overlay](auto const& sender, auto const&) {
                try {
                    uint32_t index;
                    if (overlay.Children().IndexOf(ghost, index)) {
                        overlay.Children().RemoveAt(index);
                    }
                } catch (...) {
                }
                sender.Stop();
                std::erase(g_ghostTimers, sender);
            });
            timer.Start();
            g_ghostTimers.push_back(timer);
        }
    } catch (...) {
        LOGD(L"Ghost failed: %08X", winrt::to_hresult());
    }
}

// Only the buttons (Start, search, apps, overflow...), not the system tray
// when Windows puts it in the same row: its position follows the tray's
// width, which the island mod animates on its own.
bool IsAnimatedButton(FrameworkElement const& element) {
    auto name = winrt::get_class_name(element);
    std::wstring_view view(name);
    return view.starts_with(L"Taskbar.") &&
           view.find(L"Button") != std::wstring_view::npos;
}

bool IsElementShown(FrameworkElement const& element, Rect const& rect) {
    if (element.Visibility() != xaml::Visibility::Visible) {
        return false;
    }
    if (rect.w <= 0.5 || rect.h <= 0.5) {
        return false;
    }
    // Recycled elements can be parked far outside the view.
    return std::abs(rect.x) < 20000 && std::abs(rect.y) < 20000;
}

void AnimateDock() {
    if (!g_settings.dockBackground || !g_state->dock) {
        return;
    }
    Rect rect;
    if (!RectOf(g_state->dock, g_state->root, &rect) || rect.w <= 1) {
        return;
    }
    if (g_state->dockKnown && g_state->baselineDone) {
        const Rect& old = g_state->dockRect;
        double oldCenter = old.x + old.w / 2;
        double newCenter = rect.x + rect.w / 2;
        double dx = oldCenter - newCenter;
        double sx = old.w / rect.w;
        if ((std::abs(dx) > 0.25 || std::abs(sx - 1) > 0.001) &&
            std::abs(dx) < 2000 && sx > 0.2 && sx < 5) {
            // Scale about the centre, so the corners stay put: a few percent
            // of stretch on an 8 px radius is invisible.
            SetCenter(g_state->dock,
                wfn::float3{Snap(rect.w / 2), Snap(rect.h / 2), 0});
            AnimateTranslationFrom(g_state->dock, {Snap(dx), 0, 0});
            AnimateScaleFrom(g_state->dock, {Snap(sx), 1, 1}, {1, 1, 1},
                             g_settings.durationMs);
            LOGD(L"Dock: %.1f px, width %.1f -> %.1f", dx, old.w, rect.w);
        }
    }
    g_state->dockRect = rect;
    g_state->dockKnown = true;
}

void AnimateIndicator(TrackedButton& button, bool isNew) {
    if (!button.indicator) {
        return;
    }
    double width = button.indicator.ActualWidth();
    bool shown = button.indicator.Visibility() == xaml::Visibility::Visible &&
                 button.indicator.Opacity() > 0.01 && width > 0.5;
    if (g_settings.runningIndicator && !isNew && g_state->baselineDone) {
        double h = button.indicator.ActualHeight();
        if (shown && !button.indicatorShown) {
            // Appears: grows from the centre.
            SetCenter(button.indicator,
                wfn::float3{Snap(width / 2), Snap(h / 2), 0});
            AnimateScaleFromTo(button.indicator, {0.2f, 1, 1}, {1, 1, 1},
                               g_settings.durationMs * 0.8,
                               g_anim.glideEasing);
        } else if (shown && button.indicatorShown &&
                   std::abs(width - button.indicatorWidth) > 1.5) {
            // Changes width in one step (a smaller change per layout pass is
            // Windows' own animation, left alone).
            SetCenter(button.indicator,
                wfn::float3{Snap(width / 2), Snap(h / 2), 0});
            AnimateScaleFrom(button.indicator,
                             {Snap(button.indicatorWidth / width), 1, 1},
                             {1, 1, 1}, g_settings.durationMs * 0.8);
        }
    }
    button.indicatorWidth = width;
    button.indicatorShown = shown;
}

void ScanButtons() {
    auto& state = *g_state;
    state.scan++;

    // A resized taskbar (DPI, monitor, settings) moves everything: take the
    // new layout as it is.
    double rootWidth = state.root.ActualWidth();
    double rootHeight = state.root.ActualHeight();
    bool resized = std::abs(rootWidth - state.rootWidth) > 0.5 ||
                   std::abs(rootHeight - state.rootHeight) > 0.5;
    state.rootWidth = rootWidth;
    state.rootHeight = rootHeight;
    bool animate = state.baselineDone && !resized;

    struct Change {
        TrackedButton* button;
        double dx, dy;
        bool isNew;
    };
    std::vector<Change> changes;
    int appeared = 0, disappeared = 0;

    int count = VisualTreeHelper::GetChildrenCount(state.repeater);
    for (int i = 0; i < count; ++i) {
        auto element = VisualTreeHelper::GetChild(state.repeater, i)
                           .try_as<FrameworkElement>();
        if (!element || !IsAnimatedButton(element)) {
            continue;
        }
        Rect rect;
        if (!RectOf(element, state.root, &rect)) {
            continue;
        }
        void* key = winrt::get_abi(element);
        auto [it, inserted] = state.buttons.try_emplace(key);
        TrackedButton& button = it->second;
        if (inserted) {
            button.element = element;
        }
        button.seenScan = state.scan;

        bool shown = IsElementShown(element, rect);
        if (!shown) {
            if (button.present) {
                disappeared++;
                if (animate && g_settings.iconInOut) {
                    SpawnGhost(button);
                }
            }
            button.present = false;
            continue;
        }

        FillButtonParts(button);
        if (g_settings.hoverSpring) {
            AddPointerHandlers(button);
        }

        if (!button.present) {
            appeared++;
            changes.push_back({&button, 0, 0, true});
        } else {
            double dx = button.rect.x - rect.x;
            double dy = button.rect.y - rect.y;
            if ((std::abs(dx) > 0.25 || std::abs(dy) > 0.25) &&
                std::abs(dx) < 3000 && std::abs(dy) < 3000) {
                changes.push_back({&button, dx, dy, false});
            }
        }
        AnimateIndicator(button, !button.present);
        button.rect = rect;
        button.present = true;
    }

    // Buttons no longer in the repeater at all: closed.
    for (auto it = state.buttons.begin(); it != state.buttons.end();) {
        if (it->second.seenScan != state.scan) {
            if (it->second.present) {
                disappeared++;
                if (animate && g_settings.iconInOut) {
                    SpawnGhost(it->second);
                }
            }
            RemovePointerHandlers(it->second);
            it = state.buttons.erase(it);
        } else {
            ++it;
        }
    }

    // Many buttons coming and going at once is the taskbar being rebuilt,
    // not apps opening: no animation then.
    if (appeared + disappeared > 4) {
        animate = false;
    }

    if (animate) {
        for (auto& change : changes) {
            auto& element = change.button->element;
            // Something else (dragging a button) owns its translation.
            if (HasForeignTranslation(element)) {
                continue;
            }
            if (change.isNew) {
                if (g_settings.iconInOut) {
                    auto& r = change.button->rect;
                    SetCenter(element,
                        wfn::float3{Snap(r.w / 2), Snap(r.h / 2), 0});
                    AnimateScaleFromTo(element, {0.6f, 0.6f, 1}, {1, 1, 1},
                                       g_settings.durationMs,
                                       g_anim.glideEasing);
                    AnimateOpacityFromTo(element, 0, 1,
                                         g_settings.durationMs * 0.75,
                                         g_anim.glideEasing);
                }
            } else if (g_settings.slideIcons) {
                AnimateTranslationFrom(
                    element, {Snap(change.dx), Snap(change.dy), 0});
            }
        }
        if (!changes.empty() || appeared || disappeared) {
            LOGD(L"Layout: %zu moved/new, %d appeared, %d gone",
                 changes.size(), appeared, disappeared);
        }
    }

    AnimateDock();
    state.baselineDone = true;
}

void OnLayoutUpdated() {
    if (!g_state || g_unloading) {
        return;
    }
    try {
        ScanButtons();
    } catch (...) {
        Wh_Log(L"Scan failed: %08X", winrt::to_hresult());
    }
}

////////////////////////////////////////////////////////////////////////////////
// Attach / detach (taskbar thread).

void Detach(bool resetVisuals);
void ScheduleRetry();

bool Attach() {
    HWND taskbarWnd = g_taskbarWnd;
    if (!taskbarWnd) {
        return false;
    }
    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    if (!xamlRoot) {
        return false;
    }
    auto root = xamlRoot.Content().try_as<FrameworkElement>();
    if (!root) {
        return false;
    }
    auto repeater = FindChildByName(root, L"TaskbarFrameRepeater");
    if (!repeater) {
        return false;
    }
    auto rootGrid =
        VisualTreeHelper::GetParent(repeater).try_as<xc::Panel>();
    if (!rootGrid) {
        return false;
    }

    auto state = new TaskbarState;
    state->xamlRoot = xamlRoot;
    state->root = root;
    state->repeater = repeater;
    state->rootGrid = rootGrid;

    // The dock's painted background (DockLike paints this Grid).
    int count = VisualTreeHelper::GetChildrenCount(rootGrid);
    for (int i = 0; i < count; ++i) {
        auto child =
            VisualTreeHelper::GetChild(rootGrid, i).try_as<FrameworkElement>();
        if (child &&
            winrt::get_class_name(child) == L"Taskbar.TaskbarBackground") {
            state->dock = FindChildOfType<xc::Grid>(child, 2);
            break;
        }
    }

    // Overlay for the ghosts of closing buttons: a Canvas measures as 0x0,
    // so the taskbar's layout doesn't change.
    xc::Canvas overlay;
    overlay.Name(L"WindhawkSmoothMotionOverlay");
    overlay.IsHitTestVisible(false);
    overlay.HorizontalAlignment(xaml::HorizontalAlignment::Left);
    overlay.VerticalAlignment(xaml::VerticalAlignment::Top);
    if (auto grid = rootGrid.try_as<xc::Grid>()) {
        xc::Grid::SetColumnSpan(overlay, 64);
        xc::Grid::SetRowSpan(overlay, 64);
    }
    rootGrid.Children().Append(overlay);
    state->overlay = overlay;

    g_anim.compositor =
        xh::ElementCompositionPreview::GetElementVisual(overlay).Compositor();
    // lv: glide slow-fast-slow (cubic ease-in-out), no overshoot.
    g_anim.glideEasing = g_anim.compositor.CreateCubicBezierEasingFunction(
        {0.65f, 0.0f}, {0.35f, 1.0f});
    g_anim.outEasing = g_anim.compositor.CreateCubicBezierEasingFunction(
        {0.4f, 0.0f}, {0.9f, 0.6f});

    g_state = state;
    state->layoutUpdatedToken = repeater.LayoutUpdated(
        [](auto const&, auto const&) { try { OnLayoutUpdated();  } catch (...) { LvHandlerFailed(L"LayoutUpdated", __LINE__, (unsigned)winrt::to_hresult().value); } // lv: nenhuma exceção escapa para o XAML
});
    state->unloadedToken =
        repeater.Unloaded([](auto const&, auto const&) { try {
            Wh_Log(L"Taskbar unloaded, waiting for the new one");
            Detach(false);
            ScheduleRetry();
         } catch (...) { LvHandlerFailed(L"Unloaded", __LINE__, (unsigned)winrt::to_hresult().value); } // lv: nenhuma exceção escapa para o XAML
});

    ScanButtons();
    Wh_Log(L"Attached: %zu buttons, dock background %s",
           state->buttons.size(), state->dock ? L"found" : L"not found");
    return true;
}

void Detach(bool resetVisuals) {
    auto state = g_state;
    if (!state) {
        return;
    }
    g_state = nullptr;
    try {
        state->repeater.LayoutUpdated(state->layoutUpdatedToken);
        state->repeater.Unloaded(state->unloadedToken);
    } catch (...) {
    }
    for (auto& [key, button] : state->buttons) {
        RemovePointerHandlers(button);
        if (resetVisuals && g_anim.compositor) {
            ResetFacades(button.element);
            if (button.icon) {
                ResetFacades(button.icon);
            }
            if (button.indicator) {
                ResetFacades(button.indicator);
            }
        }
    }
    if (resetVisuals) {
        if (state->dock && g_anim.compositor) {
            ResetFacades(state->dock);
        }
    }
    for (auto& timer : g_ghostTimers) {
        try {
            timer.Stop();
        } catch (...) {
        }
    }
    g_ghostTimers.clear();
    g_handoutElements.clear();
    try {
        uint32_t index;
        if (state->overlay &&
            state->rootGrid.Children().IndexOf(state->overlay, index)) {
            state->rootGrid.Children().RemoveAt(index);
        }
    } catch (...) {
    }
    delete state;
}

UINT_PTR g_retryTimer;
int g_retryCount;

void CALLBACK RetryTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    if (g_unloading || g_state) {
        KillTimer(nullptr, g_retryTimer);
        g_retryTimer = 0;
        return;
    }
    bool attached = false;
    try {
        attached = Attach();
    } catch (...) {
        Wh_Log(L"Attach failed: %08X", winrt::to_hresult());
    }
    if (attached || ++g_retryCount > 60) {
        KillTimer(nullptr, g_retryTimer);
        g_retryTimer = 0;
        if (!attached) {
            Wh_Log(L"Taskbar not found, giving up");
        }
    }
}

// Taskbar thread: try again every 500 ms until the taskbar's XAML is there.
void ScheduleRetry() {
    if (g_retryTimer || g_unloading) {
        return;
    }
    g_retryCount = 0;
    g_retryTimer = SetTimer(nullptr, 0, 500, RetryTimerProc);
}

void AttachOrRetry() {
    if (g_state) {
        return;
    }
    bool attached = false;
    try {
        attached = Attach();
    } catch (...) {
        Wh_Log(L"Attach failed: %08X", winrt::to_hresult());
    }
    if (!attached) {
        ScheduleRetry();
    }
}

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading) {
        return;
    }
    g_taskbarWnd = FindCurrentProcessTaskbarWnd();
    if (HWND wnd = g_taskbarWnd) {
        LvOnWindowThread(wnd, [](void*) { AttachOrRetry(); }, nullptr, nullptr, 1000, 3000);
    }
}

void LoadSettings() {
    g_settings.slideIcons = Wh_GetIntSetting(L"slideIcons");
    g_settings.iconInOut = Wh_GetIntSetting(L"iconInOut");
    g_settings.dockBackground = Wh_GetIntSetting(L"dockBackground");
    g_settings.hoverSpring = Wh_GetIntSetting(L"hoverSpring");
    g_settings.runningIndicator = Wh_GetIntSetting(L"runningIndicator");
    g_settings.durationMs =
        std::clamp(Wh_GetIntSetting(L"durationMs"), 60, 2000);
    g_settings.hoverScale =
        std::clamp(Wh_GetIntSetting(L"hoverScale"), 50, 200) / 100.0f;
    g_settings.pressScale =
        std::clamp(Wh_GetIntSetting(L"pressScale"), 50, 200) / 100.0f;
    g_settings.debugLog = Wh_GetIntSetting(L"debugLog");
}

bool HookTaskbarSymbols() {
    HMODULE taskbarDll = LoadLibraryExW(L"taskbar.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarDll) {
        Wh_Log(L"Couldn't load taskbar.dll");
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"const CTaskBand::`vftable'{for `ITaskListWndSite'}"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{L"public: virtual class std::shared_ptr<class TaskbarHost> __cdecl "
          L"CTaskBand::GetTaskbarHost(void)const "},
         &CTaskBand_GetTaskbarHost_Original},
        {{L"public: int __cdecl TaskbarHost::FrameHeight(void)const "},
         &TaskbarHost_FrameHeight_Original},
        {{L"public: void __cdecl std::_Ref_count_base::_Decref(void)"},
         &Std_Ref_Decref_Original},
        {{L"public: virtual void __cdecl TrayUI::StartTaskbar(void)"},
         &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
    };
    return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));
}

void RunOnTaskbar(WindowThreadProc proc) {
    HWND wnd = g_taskbarWnd ? g_taskbarWnd.load()
                            : FindCurrentProcessTaskbarWnd();
    g_taskbarWnd = wnd;
    if (wnd) {
        LvOnWindowThread(wnd, proc, nullptr, nullptr, 1000);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    if (!HookTaskbarSymbols()) {
        Wh_Log(L"Failed to hook taskbar symbols");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    RunOnTaskbar([](void*) { AttachOrRetry(); });
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
    RunOnTaskbar([](void*) {
        if (g_retryTimer) {
            KillTimer(nullptr, g_retryTimer);
            g_retryTimer = 0;
        }
        Detach(true);
    });
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    RunOnTaskbar([](void*) {
        Detach(true);
        LoadSettings();
        AttachOrRetry();
    });
}
