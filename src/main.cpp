#include <iostream>
#include <Windows.h>

BOOL CALLBACK EnumWindowProc(HWND hWnd, LPARAM lParam) {
    if (!IsWindowVisible(hWnd))
        return TRUE;

    if (GetWindow(hWnd, GW_OWNER) != NULL)
        return TRUE;

    LONG exStyle = GetWindowLong(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW)
        return TRUE;

    char title[256];
    GetWindowTextA(hWnd, title, sizeof(title));
    if (strlen(title) > 0) {
        std::cout << "APP : " << title << "\n";
    }

    return TRUE;
}

int main() {
    EnumWindows(EnumWindowProc, 0);
    return 0;
}