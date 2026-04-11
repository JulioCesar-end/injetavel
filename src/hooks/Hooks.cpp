#include "Hooks.h"
#include "SwapBuffersHook.h"
#include "../utils/Logger.h"

namespace Hooks {

    void Init() {
        Logger::Log("[Hooks] Initializing...");
        SwapBuffersHook::Init();
    }

    void Shutdown() {
        SwapBuffersHook::Shutdown();
        Logger::Log("[Hooks] Shutdown.");
    }

}
