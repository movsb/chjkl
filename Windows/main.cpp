#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <string>
#include "Remapper.h"

namespace {
constexpr ULONG_PTR marker = 0x43484A4B;
constexpr UINT trayMessage = WM_APP + 1;
constexpr UINT pauseId = 1, startupId = 2, exitId = 3;
constexpr wchar_t runPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
chjkl::Remapper remapper;
HHOOK hook = nullptr;
NOTIFYICONDATAW tray{};

void send(const chjkl::Events& events) {
	if (events.empty()) return;
	std::vector<INPUT> inputs;
	for (const auto& key : events) {
		INPUT input{};
		input.type = INPUT_KEYBOARD;
		input.ki.wVk = static_cast<WORD>(key.key);
		input.ki.dwFlags = (key.down ? 0 : KEYEVENTF_KEYUP) | (key.extended ? KEYEVENTF_EXTENDEDKEY : 0);
		input.ki.dwExtraInfo = marker;
		inputs.push_back(input);
	}
	if (SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT)) != inputs.size())
		OutputDebugStringW(L"Chjkl: SendInput failed. Check target application permissions.\n");
}

LRESULT CALLBACK keyboard(int code, WPARAM message, LPARAM data) {
	if (code >= 0) {
		const auto& key = *reinterpret_cast<KBDLLHOOKSTRUCT*>(data);
		if (key.dwExtraInfo != marker) {
			bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
			auto events = remapper.process(static_cast<int>(key.vkCode), down, (key.flags & LLKHF_EXTENDED) != 0);
			if (events) { send(*events); return 1; }
		}
	}
	return CallNextHookEx(hook, code, message, data);
}

bool startupEnabled() {
	return RegGetValueW(HKEY_CURRENT_USER, runPath, L"Chjkl", RRF_RT_REG_SZ, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
}
void toggleStartup(HWND window) {
	HKEY key = nullptr;
	auto result = RegCreateKeyExW(HKEY_CURRENT_USER, runPath, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr);
	if (result == ERROR_SUCCESS) {
		if (startupEnabled()) result = RegDeleteValueW(key, L"Chjkl");
		else {
			wchar_t path[32768];
			DWORD length = GetModuleFileNameW(nullptr, path, 32768);
			if (!length || length >= 32768) result = ERROR_INSUFFICIENT_BUFFER;
			else {
				std::wstring command = L"\"" + std::wstring(path, length) + L"\"";
				result = RegSetValueExW(key, L"Chjkl", 0, REG_SZ,
					reinterpret_cast<const BYTE*>(command.c_str()), static_cast<DWORD>((command.size() + 1) * sizeof(wchar_t)));
			}
		}
		RegCloseKey(key);
	}
	if (result != ERROR_SUCCESS) MessageBoxW(window, L"无法更改登录启动设置。", L"Chjkl", MB_OK | MB_ICONERROR);
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
	static UINT taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
	if (message == taskbarCreated) { Shell_NotifyIconW(NIM_ADD, &tray); return 0; }
	if (message == trayMessage && (lParam == WM_RBUTTONUP || lParam == WM_LBUTTONUP)) {
		HMENU menu = CreatePopupMenu();
		AppendMenuW(menu, MF_STRING | MF_DISABLED, 0, L"右 Alt + H/J/K/L → ←/↓/↑/→");
		AppendMenuW(menu, MF_STRING, pauseId, remapper.enabled ? L"暂停映射" : L"启用映射");
		AppendMenuW(menu, MF_STRING | (startupEnabled() ? MF_CHECKED : MF_UNCHECKED), startupId, L"登录时启动");
		AppendMenuW(menu, MF_STRING, exitId, L"退出");
		POINT point{};
		GetCursorPos(&point);
		SetForegroundWindow(window);
		UINT selected = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, point.x, point.y, 0, window, nullptr);
		DestroyMenu(menu);
		PostMessageW(window, WM_NULL, 0, 0);
		if (selected == pauseId) remapper.enabled = !remapper.enabled;
		if (selected == startupId) toggleStartup(window);
		if (selected == exitId) DestroyWindow(window);
		return 0;
	}
	if (message == WM_DESTROY) {
		if (hook) { UnhookWindowsHookEx(hook); hook = nullptr; }
		send(remapper.release());
		Shell_NotifyIconW(NIM_DELETE, &tray);
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProcW(window, message, wParam, lParam);
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
	HANDLE singleton = CreateMutexW(nullptr, FALSE, L"Local\\Chjkl.Windows");
	if (!singleton) return 1;
	if (GetLastError() == ERROR_ALREADY_EXISTS) { CloseHandle(singleton); return 0; }
	WNDCLASSW cls{};
	cls.lpfnWndProc = windowProc;
	cls.hInstance = instance;
	cls.lpszClassName = L"Chjkl.Tray";
	RegisterClassW(&cls);
	HWND window = CreateWindowExW(0, cls.lpszClassName, L"Chjkl", WS_OVERLAPPED, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
	if (!window) { CloseHandle(singleton); return 1; }
	tray.cbSize = sizeof(tray);
	tray.hWnd = window;
	tray.uID = 1;
	tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
	tray.uCallbackMessage = trayMessage;
	tray.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
	lstrcpyW(tray.szTip, L"Chjkl · 右 Alt + HJKL");
	hook = SetWindowsHookExW(WH_KEYBOARD_LL, keyboard, instance, 0);
	if (!hook || !Shell_NotifyIconW(NIM_ADD, &tray)) {
		MessageBoxW(window, L"无法启动键盘监听或托盘图标。", L"Chjkl", MB_OK | MB_ICONERROR);
		DestroyWindow(window);
		CloseHandle(singleton);
		return 1;
	}
	MSG message{};
	int result;
	while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
		TranslateMessage(&message);
		DispatchMessageW(&message);
	}
	if (result == -1) DestroyWindow(window);
	CloseHandle(singleton);
	return result == -1 ? 1 : 0;
}
