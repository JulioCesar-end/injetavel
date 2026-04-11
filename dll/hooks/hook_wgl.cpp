#include "hook_wgl.h"
#include "../callbacks.h"
#include "../utils/filelog.h"
#include <MinHook.h>
#include <Windows.h>

typedef BOOL (WINAPI* wglSwapBuffers_t)(HDC hdc);
static wglSwapBuffers_t o_wglSwapBuffers = nullptr;

BOOL WINAPI hk_wglSwapBuffers(HDC hdc) {
    HookCallbacks::Get().InvokeSwapCallbacks(hdc);
    return o_wglSwapBuffers(hdc);
}

namespace HookWGL {

bool Initialize() {
    HMODULE opengl = GetModuleHandleA("opengl32.dll");
    if (!opengl) {
        FileLog::Write("HookWGL: opengl32.dll not found");
        return false;
    }

    void* target = GetProcAddress(opengl, "wglSwapBuffers");
    if (!target) {
        FileLog::Write("HookWGL: wglSwapBuffers not found");
        return false;
    }

    if (MH_CreateHook(target, &hk_wglSwapBuffers, reinterpret_cast<void**>(&o_wglSwapBuffers)) != MH_OK) {
        FileLog::Write("HookWGL: Failed to create hook");
        return false;
    }

    if (MH_EnableHook(target) != MH_OK) {
        FileLog::Write("HookWGL: Failed to enable hook");
        return false;
    }

    FileLog::Write("HookWGL: Initialized successfully");
    return true;
}

void Shutdown() {
    HMODULE opengl = GetModuleHandleA("opengl32.dll");
    if (opengl) {
        void* target = GetProcAddress(opengl, "wglSwapBuffers");
        if (target) MH_DisableHook(target);
    }
}

}
