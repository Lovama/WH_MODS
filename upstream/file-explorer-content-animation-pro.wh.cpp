// ==WindhawkMod==

// @id              file-explorer-content-animation-pro

// @name            File Explorer WinUI-Like Content Animation (Pro)

// @description     Smooth WinUI-like slide animation for the File Explorer content area with high Hz support.

// @version         2.0

// @author          crazyboyybs (Modified)

// @github          https://github.com/crazyboyybs

// @include         explorer.exe

// @architecture    x86-64

// @compilerOptions -ldwmapi -lwinmm

// @license         MIT

// ==/WindhawkMod==



// ==WindhawkModReadme==

/*

# File Explorer WinUI-Like Content Animation (Pro)

This enhanced version introduces advanced settings for refresh rate (Hz) control, animation directions, and different easing curves.



### Features:

* **Customizable Refresh Rate:** Set to 60Hz, 120Hz, 144Hz, or 180Hz to take advantage of high refresh rate monitors.

* **Animation Directions:** Choose whether the content slides from the bottom, top, left, or right.

* **Easing Curves:**

  * `Standard WinUI`: Smooth with a slight initial delay.

  * `EaseOut Quad`: Fast start, slows down at the end.

  * `EaseInOut Cubic`: Starts slow, accelerates in the middle, and decelerates smoothly at the end.

*/

// ==/WindhawkModReadme==



// ==WindhawkModSettings==

/*

- duration: 420

  $name: Animation Duration (ms)

  $description: Total animation time in milliseconds.

- distance: 32

  $name: Distance (px)

  $description: Distance in pixels the window will travel.

- refreshRate: 180

  $name: Refresh Rate (Hz)

  $description: Update frequency (e.g., 60, 120, 180). Very high values consume more CPU.

- animationDirection: bottom

  $name: Animation Direction

  $description: Choose where the content slides from.

  $options:

  - bottom: Bottom to Top

  - top: Top to Bottom

  - right: Right to Left

  - left: Left to Right

- easingType: winui

  $name: Easing Curve

  $description: Choose the mathematical curve for the animation speed.

  $options:

  - winui: WinUI Fade

  - quad: EaseOut Quad

  - cubic: EaseInOut Cubic

- firstOpenDelay: 500

  $name: First Open Delay (ms)

  $description: Wait time on the first window open.

- navigationDelay: 140

  $name: Navigation Delay (ms)

  $description: Wait time when navigating between folders.

*/

// ==/WindhawkModSettings==



#include <windhawk_utils.h>

#include <windows.h>

#include <algorithm>

#include <chrono>

#include <mutex>

#include <thread>

#include <unordered_map>

#include <dwmapi.h>

#include <cmath>



struct Settings {

    int duration;

    int distance;

    int refreshRate;

    int animationDirection;

    int easingType;

    int firstOpenDelay;

    int navigationDelay;

};



static Settings g_s{420, 32, 180, 0, 0, 500, 140};



static void LoadSettings() {

    g_s.duration = std::clamp(Wh_GetIntSetting(L"duration"), 60, 2000);

    g_s.distance = std::clamp(Wh_GetIntSetting(L"distance"), 0, 500);

    g_s.refreshRate = std::clamp(Wh_GetIntSetting(L"refreshRate"), 30, 360);

    g_s.firstOpenDelay = std::clamp(Wh_GetIntSetting(L"firstOpenDelay"), 0, 5000);

    g_s.navigationDelay = std::clamp(Wh_GetIntSetting(L"navigationDelay"), 0, 1000);



    // Mapeia a string do dropdown de direção para um valor numérico para a lógica da animação

    PCWSTR dirStr = Wh_GetStringSetting(L"animationDirection");

    g_s.animationDirection = 0; // Fallback (bottom)

    if (dirStr) {

        if (wcscmp(dirStr, L"top") == 0) g_s.animationDirection = 1;

        else if (wcscmp(dirStr, L"right") == 0) g_s.animationDirection = 2;

        else if (wcscmp(dirStr, L"left") == 0) g_s.animationDirection = 3;

        Wh_FreeStringSetting(dirStr); // Libera a memória da string

    }



    // Mapeia a string do dropdown de suavização

    PCWSTR easeStr = Wh_GetStringSetting(L"easingType");

    g_s.easingType = 0; // Fallback (winui)

    if (easeStr) {

        if (wcscmp(easeStr, L"quad") == 0) g_s.easingType = 1;

        else if (wcscmp(easeStr, L"cubic") == 0) g_s.easingType = 2;

        Wh_FreeStringSetting(easeStr); // Libera a memória da string

    }

}



// ─────────────────────────────────────────

// Easing Functions

// ─────────────────────────────────────────

static inline float EaseOutWithFade(float t) {

    const float fadeZone = 0.12f;

    if (t < fadeZone) {

        float local = t / fadeZone;

        return local * local * 0.05f;

    }

    float adjusted = (t - fadeZone) / (1.f - fadeZone);

    float inv = 1.f - adjusted;

    return 0.05f + (1.f - inv * inv * inv * inv) * 0.95f;

}



static inline float EaseOutQuad(float t) {

    return t * (2.0f - t);

}



static inline float EaseInOutCubic(float t) {

    return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;

}



static inline float ApplyEasing(float t) {

    switch (g_s.easingType) {

        case 1: return EaseOutQuad(t);

        case 2: return EaseInOutCubic(t);

        case 0:

        default: return EaseOutWithFade(t);

    }

}



// ─────────────────────────────────────────

// State Management

// ─────────────────────────────────────────

static std::unordered_map<HWND, bool> g_animating;

static std::mutex g_animMtx;

static std::unordered_map<HWND, bool> g_rootDelayApplied;

static std::mutex g_rootDelayMtx;



static bool IsExplorerContent(HWND hwnd) {

    wchar_t c[128];

    GetClassNameW(hwnd, c, 128);

    if (wcscmp(c, L"UIItemsView") &&

        wcscmp(c, L"ItemsView") &&

        wcscmp(c, L"SHELLDLL_DefView"))

        return false;

       

    wchar_t rc[64];

    GetClassNameW(GetAncestor(hwnd, GA_ROOT), rc, 64);

    return !wcscmp(rc, L"CabinetWClass");

}



static void RunAnimation(HWND hwnd, int origX, int origY) {

    if (!IsWindow(hwnd)) return;



    int startX = origX;

    int startY = origY;



    // Define a posição inicial com base na direção selecionada no dropdown

    switch (g_s.animationDirection) {

        case 0: startY = origY + g_s.distance; break; // Bottom

        case 1: startY = origY - g_s.distance; break; // Top

        case 2: startX = origX + g_s.distance; break; // Right

        case 3: startX = origX - g_s.distance; break; // Left

    }



    SetWindowPos(hwnd, nullptr, startX, startY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);



    // Configura a resolução do sistema para 1ms

    timeBeginPeriod(1);

   

    auto t0 = std::chrono::steady_clock::now();

    long long frameDelayMicro = 1000000 / g_s.refreshRate;



    for (;;) {

        auto frameStart = std::chrono::steady_clock::now();

       

        float elapsed = std::chrono::duration<float, std::milli>(frameStart - t0).count();

        float t = std::min(elapsed / (float)g_s.duration, 1.f);

        float e = ApplyEasing(t);



        int cx = startX - (int)std::round(e * (startX - origX));

        int cy = startY - (int)std::round(e * (startY - origY));



        if (IsWindow(hwnd)) {

            SetWindowPos(hwnd, nullptr, cx, cy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);

        } else {

            break; // A janela fechou

        }



        if (t >= 1.f) break;



        auto frameEnd = std::chrono::steady_clock::now();

        auto elapsedMicro = std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart).count();

        if (elapsedMicro < frameDelayMicro) {

            std::this_thread::sleep_for(std::chrono::microseconds(frameDelayMicro - elapsedMicro));

        }

    }



    timeEndPeriod(1);



    if (IsWindow(hwnd)) {

        SetWindowPos(hwnd, nullptr, origX, origY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

    }



    std::lock_guard<std::mutex> lk(g_animMtx);

    g_animating.erase(hwnd);

}



// ─────────────────────────────────────────

// ShowWindow Hook

// ─────────────────────────────────────────



using ShowWindow_t = BOOL(WINAPI*)(HWND,int);

static ShowWindow_t g_origSW = nullptr;

static thread_local bool g_inSW = false;



BOOL WINAPI HookShowWindow(HWND hwnd, int cmd) {

    if (!g_inSW &&

        !IsWindowVisible(hwnd) &&

        (cmd == SW_SHOW || cmd == SW_SHOWNA || cmd == SW_SHOWNORMAL || cmd == SW_SHOWNOACTIVATE) &&

        IsExplorerContent(hwnd))

    {

        {

            std::lock_guard<std::mutex> lk(g_animMtx);

            if (g_animating.count(hwnd)) return g_origSW(hwnd, cmd);

            g_animating[hwnd] = true;

        }



        HWND cap = hwnd;

        HWND root = GetAncestor(cap, GA_ROOT);

        bool applyFirstDelay = false;



        {

            std::lock_guard<std::mutex> lk(g_rootDelayMtx);

            for (auto it = g_rootDelayApplied.begin(); it != g_rootDelayApplied.end(); ) {

                if (!IsWindow(it->first)) it = g_rootDelayApplied.erase(it);

                else ++it;

            }



            if (!g_rootDelayApplied[root]) {

                g_rootDelayApplied[root] = true;

                applyFirstDelay = true;

            }

        }



        HWND parent = GetParent(cap);

        RECT wrc{};

        POINT pt{};

        int origX = 0, origY = 0;



        if (parent && GetWindowRect(cap, &wrc)) {

            pt.x = wrc.left;

            pt.y = wrc.top;

            ScreenToClient(parent, &pt);



            origX = pt.x;

            origY = pt.y;



            SetWindowPos(cap, nullptr, origX, origY + 5000, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

        }



        g_inSW = true;

        BOOL r = g_origSW(cap, cmd);

        g_inSW = false;



        std::thread([cap, origX, origY, applyFirstDelay]() {

            int delayToUse = applyFirstDelay ? g_s.firstOpenDelay : g_s.navigationDelay;



            if (delayToUse > 0) Sleep(delayToUse);



            if (!IsWindow(cap)) {

                std::lock_guard<std::mutex> lk(g_animMtx);

                g_animating.erase(cap);

                return;

            }



            RunAnimation(cap, origX, origY);

        }).detach();



        return r;

    }



    return g_origSW(hwnd, cmd);

}



// ─────────────────────────────────────────

// Windhawk Entrypoints

// ─────────────────────────────────────────



BOOL Wh_ModInit() {

    LoadSettings();

    Wh_SetFunctionHook(

        reinterpret_cast<void*>(ShowWindow),

        reinterpret_cast<void*>(HookShowWindow),

        reinterpret_cast<void**>(&g_origSW));

    return TRUE;

}



void Wh_ModSettingsChanged() {

    LoadSettings();

}