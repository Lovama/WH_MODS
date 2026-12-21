// lv: há um jogo, um vídeo ou uma apresentação em tela cheia na frente? Avisos e cartões esperam. O estado é o do
// Windows, menos um engano dele: com a barra de tarefas que se esconde, uma janela só maximizada cobre o monitor
// inteiro e pode contar como "ocupado" (aconteceu em 19/12; em 21/12 não). Uma chamada custa ~0,1 ms.
#include <windows.h>
#include <shellapi.h>
bool LvFullScreen() {
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    if (state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE) return true;
    if (state != QUNS_BUSY) return false;
    const HWND front = GetForegroundWindow();
    return !front || !IsZoomed(front) || (GetWindowLongW(front, GWL_STYLE) & WS_CAPTION) != WS_CAPTION;
}
