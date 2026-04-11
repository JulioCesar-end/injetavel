#include "SwapBuffersHook.h"
#include "../modules/ModuleManager.h"
#include "../utils/Logger.h"
#include <MinHook.h>
#include <Windows.h>

typedef BOOL(WINAPI* SwapBuffers_t)(HDC);
static SwapBuffers_t o_SwapBuffers = nullptr;

BOOL WINAPI hk_SwapBuffers(HDC hDC) {
    ModuleManager::Get().OnRender();
    return o_SwapBuffers(hDC);
}

namespace SwapBuffersHook {

    void Init() {
        HMODULE opengl = GetModuleHandleA("opengl32.dll");
        if (!opengl) {
            Logger::Log("[SwapBuffersHook] opengl32.dll not found.");
            return;
        }

        void* target = reinterpret_cast<void*>(GetProcAddress(opengl, "wglSwapBuffers"));
        if (!target) {
            Logger::Log("[SwapBuffersHook] wglSwapBuffers not found.");
            return;
        }

        MH_Initialize();
        MH_CreateHook(target, reinterpret_cast<void*>(&hk_SwapBuffers),
                      reinterpret_cast<void**>(&o_SwapBuffers));
        MH_EnableHook(target);

        Logger::Log("[SwapBuffersHook] Hooked wglSwapBuffers.");
    }

    void Shutdown() {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
    }

}
