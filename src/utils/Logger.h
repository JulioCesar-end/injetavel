#pragma once
#include <cstdio>
#include <cstdarg>
#include <Windows.h>

namespace Logger {

    inline void CreateConsole() {
        ::AllocConsole();
        FILE* f = nullptr;
        freopen_s(&f, "CONOUT$", "w", stdout);
        freopen_s(&f, "CONOUT$", "w", stderr);
    }

    inline void Log(const char* fmt, ...) {
        char buf[512];
        va_list args;
        va_start(args, fmt);
        vsnprintf(buf, sizeof(buf), fmt, args);
        va_end(args);

        printf("%s\n", buf);
        OutputDebugStringA(buf);
        OutputDebugStringA("\n");
    }

}
