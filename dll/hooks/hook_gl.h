#pragma once
#include <Windows.h>

namespace HookGL {
    bool Initialize();
    void Shutdown();
    void* FindGLFunction(const char* name);
}
