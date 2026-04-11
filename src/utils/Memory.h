#pragma once
#include <Windows.h>
#include <Psapi.h>
#include <cstdint>
#include <cstring>

namespace Memory {

    template<typename T>
    inline T Read(uintptr_t address) {
        return *reinterpret_cast<T*>(address);
    }

    template<typename T>
    inline void Write(uintptr_t address, T value) {
        *reinterpret_cast<T*>(address) = value;
    }

    // Pattern scan: pattern = raw bytes, mask = "xx?" style
    inline uintptr_t PatternScan(const char* moduleName, const char* pattern, const char* mask) {
        HMODULE hMod = GetModuleHandleA(moduleName);
        if (!hMod) return 0;

        MODULEINFO info{};
        GetModuleInformation(GetCurrentProcess(), hMod, &info, sizeof(info));

        auto   base   = reinterpret_cast<uintptr_t>(hMod);
        size_t size   = static_cast<size_t>(info.SizeOfImage);
        size_t patLen = strlen(mask);

        for (size_t i = 0; i < size - patLen; i++) {
            bool found = true;
            for (size_t j = 0; j < patLen; j++) {
                if (mask[j] != '?' && pattern[j] != *reinterpret_cast<char*>(base + i + j)) {
                    found = false;
                    break;
                }
            }
            if (found) return base + i;
        }
        return 0;
    }

}
