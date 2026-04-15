// ------------------ main.c ------------------
// Author      : lycarus, Gemini
// Description : A simple program, prevent your
//               Windows computer fall into
//               sleep state.
// DateTime    : 2026-04-15
// Language    : C
// Email       : me@lycarus.cn
// --------------------------------------------

#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <shellapi.h>

#define ID_TRAY_APP_ICON                1001
#define ID_TRAY_EXIT_CONTEXT_MENU_ITEM  3000
#define WM_TRAYICON                     (WM_USER + 1)

NOTIFYICONDATA nid;

// 窗口过程函数，用于处理托盘菜单事件
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_TRAYICON) {
        if (lParam == WM_RBUTTONUP) { // 右键点击图标
            POINT lpClickPoint;
            GetCursorPos(&lpClickPoint);
            HMENU hPopMenu = CreatePopupMenu();
            InsertMenu(hPopMenu, 0, MF_BYPOSITION | MF_STRING, ID_TRAY_EXIT_CONTEXT_MENU_ITEM, "Exit");
            
            // 必须设置前景窗口才能让菜单在点击别处时自动消失
            SetForegroundWindow(hWnd);
            TrackPopupMenu(hPopMenu, TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_BOTTOMALIGN, lpClickPoint.x, lpClickPoint.y, 0, hWnd, NULL);
            DestroyMenu(hPopMenu);
        }
    } else if (message == WM_COMMAND) {
        if (LOWORD(wParam) == ID_TRAY_EXIT_CONTEXT_MENU_ITEM) {
            Shell_NotifyIcon(NIM_DELETE, &nid);
            PostQuitMessage(0);
        }
    } else if (message == WM_DESTROY) {
        PostQuitMessage(0);
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 1. 设置防休眠状态
    // ES_CONTINUOUS: 持续有效
    // ES_SYSTEM_REQUIRED: 防止系统休眠
    // ES_DISPLAY_REQUIRED: 防止显示器关闭（可选）
    SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);

    // 2. 创建一个隐藏的窗口来接收托盘消息
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "NoSleepTrayClass";
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(ID_TRAY_APP_ICON));
    RegisterClass(&wc);

    HWND hWnd = CreateWindow("NoSleepTrayClass", "NoSleepApp", 0, 0, 0, 0, 0, NULL, NULL, hInstance, NULL);

    // 3. 初始化并添加托盘图标
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = hWnd;
    nid.uID = ID_TRAY_APP_ICON;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_TRAYICON;
    nid.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(ID_TRAY_APP_ICON)); // 加载图标
    lstrcpy(nid.szTip, "noSleep");
    Shell_NotifyIcon(NIM_ADD, &nid);

    // 4. 消息循环
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // 5. 退出时恢复系统默认状态
    SetThreadExecutionState(ES_CONTINUOUS);
    return (int)msg.wParam;
}
