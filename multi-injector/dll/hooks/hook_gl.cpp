#include "hook_gl.h"
#include "../callbacks.h"
#include "../utils/filelog.h"
#include <MinHook.h>
#include <GL/gl.h>

typedef void (WINAPI* glDrawElements_t)(GLenum mode, GLsizei count, GLenum type, const void* indices);
static glDrawElements_t o_glDrawElements = nullptr;

void WINAPI hk_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) {
    FrameData data{ static_cast<int>(mode), static_cast<int>(count), static_cast<int>(type), indices };
    
    if (HookCallbacks::Get().InvokeFrameCallbacks(data)) {
        o_glDrawElements(mode, count, type, indices);
    }
}

namespace HookGL {

void* FindGLFunction(const char* name) {
    HMODULE opengl = GetModuleHandleA("opengl32.dll");
    if (!opengl) return nullptr;
    return reinterpret_cast<void*>(GetProcAddress(opengl, name));
}

bool Initialize() {
    void* target = FindGLFunction("glDrawElements");
    if (!target) {
        FileLog::Write("HookGL: glDrawElements not found");
        return false;
    }

    if (MH_CreateHook(target, &hk_glDrawElements, reinterpret_cast<void**>(&o_glDrawElements)) != MH_OK) {
        FileLog::Write("HookGL: Failed to create hook");
        return false;
    }

    if (MH_EnableHook(target) != MH_OK) {
        FileLog::Write("HookGL: Failed to enable hook");
        return false;
    }

    FileLog::Write("HookGL: Initialized successfully");
    return true;
}

void Shutdown() {
    void* target = FindGLFunction("glDrawElements");
    if (target) {
        MH_DisableHook(target);
    }
}

}
