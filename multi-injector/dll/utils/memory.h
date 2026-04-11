#pragma once
#include <Windows.h>
#include <Psapi.h>
#include <cstdint>
#include <vector>
#include <cstring>

namespace Memory {

template<typename T>
inline T Read(uintptr_t address) {
    return *reinterpret_cast<T*>(address);
}

template<typename T>
inline bool Write(uintptr_t address, T value) {
    DWORD oldProtect;
    if (!VirtualProtect(reinterpret_cast<void*>(address), sizeof(T), PAGE_EXECUTE_READWRITE, &oldProtect))
        return false;
    
    *reinterpret_cast<T*>(address) = value;
    
    VirtualProtect(reinterpret_cast<void*>(address), sizeof(T), oldProtect, &oldProtect);
    return true;
}

inline uintptr_t PatternScan(const char* moduleName, const char* pattern, const char* mask) {
    HMODULE hModule = GetModuleHandleA(moduleName);
    if (!hModule) return 0;

    MODULEINFO modInfo;
    if (!GetModuleInformation(GetCurrentProcess(), hModule, &modInfo, sizeof(MODULEINFO)))
        return 0;

    uintptr_t base = reinterpret_cast<uintptr_t>(hModule);
    size_t size = modInfo.SizeOfImage;
    size_t patternLen = strlen(mask);

    for (size_t i = 0; i < size - patternLen; i++) {
        bool found = true;
        for (size_t j = 0; j < patternLen; j++) {
            if (mask[j] != '?' && pattern[j] != *reinterpret_cast<char*>(base + i + j)) {
                found = false;
                break;
            }
        }
        if (found) return base + i;
    }

    return 0;
}

inline std::vector<uintptr_t> PatternScanAll(const char* moduleName, const char* pattern, const char* mask) {
    std::vector<uintptr_t> results;
    HMODULE hModule = GetModuleHandleA(moduleName);
    if (!hModule) return results;

    MODULEINFO modInfo;
    if (!GetModuleInformation(GetCurrentProcess(), hModule, &modInfo, sizeof(MODULEINFO)))
        return results;

    uintptr_t base = reinterpret_cast<uintptr_t>(hModule);
    size_t size = modInfo.SizeOfImage;
    size_t patternLen = strlen(mask);

    for (size_t i = 0; i < size - patternLen; i++) {
        bool found = true;
        for (size_t j = 0; j < patternLen; j++) {
            if (mask[j] != '?' && pattern[j] != *reinterpret_cast<char*>(base + i + j)) {
                found = false;
                break;
            }
        }
        if (found) results.push_back(base + i);
    }

    return results;
}

}
