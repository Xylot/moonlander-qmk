#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <strsafe.h>

const WCHAR *switch_lg(const WCHAR *input);

static WCHAR config[MAX_PATH];
static const struct {
    const WCHAR *name;
    UINT vk, modifiers;
} keys[] = {
    {L"F13", VK_F13, 0}, {L"F14", VK_F14, 0}, {L"F15", VK_F15, 0},
    {L"F17", VK_F17, 0}, {L"F18", VK_F18, 0}, {L"F19", VK_F19, 0},
    {L"F20", VK_F20, 0}, {L"F21", VK_F21, 0}, {L"F22", VK_F22, 0},
    {L"F23", VK_F23, 0}, {L"F24", VK_F24, 0},
    {L"Shift+F23", VK_F23, MOD_SHIFT},
};

static int error(const WCHAR *message) {
    MessageBoxW(NULL, message, L"Moonlander hotkeys", MB_ICONERROR);
    return 1;
}

// Read on each press so edits do not require a restart.
static int run_action(int id) {
    WCHAR exe[MAX_PATH], args[1024], command[1400];
    DWORD length = GetPrivateProfileStringW(L"Commands", keys[id].name, L"", args, ARRAYSIZE(args), config);
    if (!length) return 0;
    if (length >= ARRAYSIZE(args)-1)
        return error(L"Command too long in monitor.ini.");
    static const WCHAR lg[] = L"LG GSM5C33 ";
    if (!wcsncmp(args, lg, ARRAYSIZE(lg)-1)) {
        const WCHAR *message = switch_lg(args + ARRAYSIZE(lg)-1);
        return message ? error(message) : 0;
    }
    length = GetPrivateProfileStringW(L"Monitor", L"Executable", L"", exe, ARRAYSIZE(exe), config);
    if (!length || length >= ARRAYSIZE(exe)-1 ||
        FAILED(StringCchPrintfW(command, ARRAYSIZE(command), L"\"%s\" %s", exe, args)))
        return error(L"Check the executable path and arguments in monitor.ini.");

    STARTUPINFOW startup = {0};
    PROCESS_INFORMATION process;
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    if (!CreateProcessW(exe, command, NULL, NULL, FALSE, CREATE_NO_WINDOW,
                        NULL, NULL, &startup, &process))
        return error(L"Could not launch ControlMyMonitor. Check Executable in monitor.ini.");
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return 0;
}

#define TRAY_EVENT (WM_APP + 1)
static NOTIFYICONDATAW tray;
static UINT taskbar_created;
static BOOL registered[ARRAYSIZE(keys)];
static WCHAR unavailable[128];

// Keep working registrations on retry. Only unregister shortcuts we own.
static void register_available(HWND window) {
    unavailable[0] = 0;
    for (int i = 0; i < (int)ARRAYSIZE(keys); ++i) {
        WCHAR value[2];
        if (!GetPrivateProfileStringW(L"Commands", keys[i].name, L"", value, ARRAYSIZE(value), config)) {
            if (registered[i] && UnregisterHotKey(window, i+1)) registered[i] = FALSE;
            continue;
        }
        if (registered[i]) continue;
        registered[i] = RegisterHotKey(window, i+1, MOD_NOREPEAT | keys[i].modifiers, keys[i].vk);
        if (!registered[i]) {
            if (unavailable[0]) StringCchCatW(unavailable, ARRAYSIZE(unavailable), L", ");
            StringCchCatW(unavailable, ARRAYSIZE(unavailable), keys[i].name);
        }
    }
    StringCchPrintfW(tray.szTip, ARRAYSIZE(tray.szTip), L"Moonlander Hotkeys - %s",
                     unavailable[0] ? L"Some hotkeys unavailable" : L"Monitor inputs");
}

static void notify_conflicts(void) {
    if (!unavailable[0]) return;
    NOTIFYICONDATAW notice = tray;
    notice.uFlags = NIF_INFO;
    notice.dwInfoFlags = NIIF_WARNING;
    StringCchCopyW(notice.szInfoTitle, ARRAYSIZE(notice.szInfoTitle), L"Moonlander skipped unavailable hotkeys");
    StringCchPrintfW(notice.szInfo, ARRAYSIZE(notice.szInfo), L"%s. Retry from the tray menu.", unavailable);
    Shell_NotifyIconW(NIM_MODIFY, &notice);
}

static void show_menu(HWND window) {
    POINT point;
    if (!GetCursorPos(&point)) return;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"Moonlander Hotkeys");
    if (unavailable[0]) {
        WCHAR status[160];
        StringCchPrintfW(status, ARRAYSIZE(status), L"Unavailable: %s", unavailable);
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, status);
    }
    AppendMenuW(menu, MF_STRING, 1, L"Open monitor.ini");
    AppendMenuW(menu, MF_STRING, 3, L"Reload and retry hotkeys");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, 2, L"Exit");
    SetForegroundWindow(window);
    int choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                point.x, point.y, 0, window, NULL);
    DestroyMenu(menu);
    PostMessageW(window, WM_NULL, 0, 0);
    if (choice == 1 && (INT_PTR)ShellExecuteW(window, L"open", config, NULL, NULL, SW_SHOWNORMAL) <= 32)
        error(L"Could not open monitor.ini.");
    if (choice == 2) DestroyWindow(window);
    if (choice == 3) {
        register_available(window);
        Shell_NotifyIconW(NIM_MODIFY, &tray);
        notify_conflicts();
    }
}

static LRESULT CALLBACK tray_proc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    if (message == TRAY_EVENT) {
        if (lp == WM_RBUTTONUP || lp == WM_LBUTTONUP) show_menu(window);
        return 0;
    }
    if (message == WM_HOTKEY && wp >= 1 && wp <= ARRAYSIZE(keys)) {
        if (registered[wp - 1]) run_action((int)wp - 1);
        return 0;
    }
    if (taskbar_created && message == taskbar_created) {
        Shell_NotifyIconW(NIM_ADD, &tray);
        return 0;
    }
    if (message == WM_DESTROY) {
        Shell_NotifyIconW(NIM_DELETE, &tray);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR args, int show) {
    (void)previous;
    (void)show;
    DWORD length = GetModuleFileNameW(NULL, config, ARRAYSIZE(config));
    if (!length || length >= ARRAYSIZE(config)) return 1;
    WCHAR *name = wcsrchr(config, L'\\');
    if (!name || FAILED(StringCchCopyW(name+1, ARRAYSIZE(config)-(name+1-config), L"monitor.ini")) ||
        GetFileAttributesW(config) == INVALID_FILE_ATTRIBUTES)
        return error(L"Place monitor.ini beside moonlander-hotkeys.exe.");

    BOOL check = !lstrcmpiW(args, L"/check");
    HWND window = NULL;
    if (!check) {
        if (FindWindowW(L"MoonlanderHotkeysTray", NULL)) return 0;
        WNDCLASSW wc = {0};
        wc.hInstance = instance;
        wc.lpfnWndProc = tray_proc;
        wc.lpszClassName = L"MoonlanderHotkeysTray";
        if (!RegisterClassW(&wc)) return error(L"Cannot register tray window.");
        // A hidden top-level window receives Explorer's TaskbarCreated broadcast.
        window = CreateWindowW(wc.lpszClassName, L"Moonlander Hotkeys", WS_POPUP,
                               0, 0, 0, 0, NULL, NULL, instance, NULL);
        if (!window) return error(L"Cannot create tray window.");
    }
    register_available(window);
    // Windows releases thread hotkeys at exit.
    if (check) return unavailable[0] ? 2 : 0;
    SHSTOCKICONINFO icon = {0};
    icon.cbSize = sizeof(icon);
    SHGetStockIconInfo(SIID_DESKTOPPC, SHGSI_ICON | SHGSI_SMALLICON, &icon);
    tray.cbSize = sizeof(tray);
    tray.hWnd = window;
    tray.uID = 1;
    tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    tray.uCallbackMessage = TRAY_EVENT;
    tray.hIcon = icon.hIcon ? icon.hIcon : LoadIconW(NULL, IDI_APPLICATION);
    taskbar_created = RegisterWindowMessageW(L"TaskbarCreated");
    Shell_NotifyIconW(NIM_ADD, &tray);
    notify_conflicts();
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (icon.hIcon) DestroyIcon(icon.hIcon);
    return 0;
}
