// lv: esta janela é de um jogo (ou de um vídeo) em tela cheia? Vale também minimizada e voltando. A janela dele não se
// esconde (cloak) nem se restaura com ShowWindowAsync: ele toma a tela exclusiva, perde na hora e se minimiza de novo
// (World of Tanks: "Unexpectedly lost exclusive fullscreen: minimising!", P-028). Fora da tela, o D3D apaga a marca e
// devolve o título à janela: o que sobra é o lugar para onde ela volta, o monitor inteiro sem ser maximizada.
// where: o lugar novo, quando a janela está mudando agora (em coordenadas da tela).
bool LvIsGameWindow(HWND hwnd, const RECT* where = nullptr) {
    if (GetPropW(hwnd, L"_D3DFullscreenWindowProp_")) return true;
    WINDOWPLACEMENT place{sizeof(place)};
    if (IsZoomed(hwnd) || !GetWindowPlacement(hwnd, &place) || place.showCmd == SW_SHOWMAXIMIZED ||
        (place.flags & WPF_RESTORETOMAXIMIZED))
        return false;
    RECT rect = place.rcNormalPosition;
    const bool away = !where && IsIconic(hwnd);
    if (where) rect = *where;
    else if (!away && !GetWindowRect(hwnd, &rect)) return false;
    MONITORINFO info{sizeof(info)};
    const HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONULL);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return false;
    // O lugar guardado é contado a partir da área de trabalho, não do monitor.
    if (away) OffsetRect(&rect, info.rcWork.left - info.rcMonitor.left, info.rcWork.top - info.rcMonitor.top);
    return rect.left <= info.rcMonitor.left && rect.top <= info.rcMonitor.top &&
           rect.right >= info.rcMonitor.right && rect.bottom >= info.rcMonitor.bottom;
}
