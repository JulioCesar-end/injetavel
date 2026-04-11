#include <Windows.h>
#include <MinHook.h>
#include "callbacks.h"
#include "hooks/hook_gl.h"
#include "hooks/hook_wgl.h"
#include "utils/filelog.h"

void RegisterExampleCallbacks() {
    HookCallbacks::Get().RegisterFrameCallback("sky_color", [](const FrameData& data) {
        return true;
    });

    HookCallbacks::Get().RegisterSwapCallback("fps_counter", [](void* hdc) {
        static int frameCount = 0;
        frameCount++;
    });
}

DWORD WINAPI InitThread(LPVOID lpParam) {
    FileLog::Init("client_hooks.log");
    FileLog::Write("DLL loaded, initializing hooks...");

    if (MH_Initialize() != MH_OK) {
        FileLog::Write("MinHook initialization failed");
        return 1;
    }

    RegisterExampleCallbacks();

    bool glSuccess = HookGL::Initialize();
    bool wglSuccess = HookWGL::Initialize();

    if (!glSuccess && !wglSuccess) {
        FileLog::Write("All hooks failed to initialize");
        MH_Uninitialize();
        return 1;
    }

    FileLog::Write("Hooks initialized successfully");
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved) {
    switch (dwReason) {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hModule);
            CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);
            break;

        case DLL_PROCESS_DETACH:
            HookGL::Shutdown();
            HookWGL::Shutdown();
            MH_Uninitialize();
            HookCallbacks::Get().Clear();
            FileLog::Write("DLL unloaded");
            FileLog::Close();
            break;
    }
    return TRUE;
}
