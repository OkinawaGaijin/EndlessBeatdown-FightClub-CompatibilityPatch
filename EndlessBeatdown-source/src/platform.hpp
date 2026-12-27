// Windows helpers: checked memory reads, settings and raw input.
#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace platform {

// Returns false for an unreadable address instead of faulting.
inline bool read_memory(uint64_t address, void* out, size_t size)
{
    SIZE_T done = 0;
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address), out, size, &done) &&
           done == size;
}

inline std::wstring settings_path()
{
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<const wchar_t*>(&read_memory), &self);
    wchar_t path[1024];
    const std::wstring full(path, GetModuleFileNameW(self, path, 1024));
    return full.substr(0, full.find_last_of(L"\\/") + 1) + L"EndlessBeatdown.ini";
}

inline int read_setting(const wchar_t* key, int fallback)
{
    return static_cast<int>(GetPrivateProfileIntW(L"EndlessBeatdown", key, fallback, settings_path().c_str()));
}

template <typename Fn>
Fn find_export(HMODULE module, const char* name)
{
    return module ? reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(module, name))) : nullptr;
}

// True while any of the keys is held and the game window is in front.
inline bool any_key_held(std::initializer_list<int> keys)
{
    static const HMODULE user32 = GetModuleHandleW(L"user32.dll");
    static const auto key_state = find_export<SHORT(WINAPI*)(int)>(user32, "GetAsyncKeyState");
    static const auto foreground = find_export<HWND(WINAPI*)()>(user32, "GetForegroundWindow");
    static const auto window_process = find_export<DWORD(WINAPI*)(HWND, LPDWORD)>(user32, "GetWindowThreadProcessId");
    if (!key_state || !foreground || !window_process)
        return false;
    DWORD process = 0;
    window_process(foreground(), &process);
    if (process != GetCurrentProcessId())
        return false;
    for (const int key : keys)
        if (key_state(key) & 0x8000)
            return true;
    return false;
}

inline bool attack_held() { return any_key_held({VK_LBUTTON, 'R'}); }

inline bool move_held() { return any_key_held({'W', 'A', 'S', 'D', VK_SPACE, VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT}); }

}  // namespace platform
