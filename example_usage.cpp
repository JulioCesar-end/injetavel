// Example: Custom callback registration in dllmain.cpp
// This shows how to add your own hooks without modifying the core

#include "callbacks.h"
#include "utils/memory.h"
#include <GL/gl.h>

void RegisterCustomCallbacks() {
    // Example 1: Modify sky color on every frame
    HookCallbacks::Get().RegisterFrameCallback("custom_sky", [](const FrameData& data) {
        // Your logic here
        // Return false to cancel the original draw call
        return true;
    });

    // Example 2: Draw custom overlay on swap
    HookCallbacks::Get().RegisterSwapCallback("custom_overlay", [](void* hdc) {
        // Draw your overlay here using OpenGL or GDI
        glColor3f(1.0f, 0.0f, 0.0f);
        glBegin(GL_LINES);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(1.0f, 1.0f);
        glEnd();
    });

    // Example 3: Pattern scan and memory modification
    HookCallbacks::Get().RegisterFrameCallback("fov_modifier", [](const FrameData& data) {
        static uintptr_t fovAddress = 0;
        
        if (fovAddress == 0) {
            // Find FOV address (example pattern)
            fovAddress = Memory::PatternScan("javaw.exe", "\xF3\x0F\x10\x05\x00\x00\x00\x00", "xxxx????");
            if (fovAddress) {
                // Offset to actual FOV value
                fovAddress += 8;
            }
        }

        if (fovAddress) {
            // Modify FOV (example: set to 120)
            Memory::Write<float>(fovAddress, 120.0f);
        }

        return true;
    });

    // Example 4: Entity ESP (simplified)
    HookCallbacks::Get().RegisterSwapCallback("entity_esp", [](void* hdc) {
        // This would require finding entity list via pattern scanning
        // and projecting 3D coords to 2D screen space
        
        // Pseudo-code:
        // for (auto& entity : GetEntityList()) {
        //     Vec2 screenPos = WorldToScreen(entity.position);
        //     DrawBox(screenPos.x, screenPos.y, 50, 50);
        // }
    });
}

// Usage in dllmain.cpp:
// Replace RegisterExampleCallbacks() with RegisterCustomCallbacks()
