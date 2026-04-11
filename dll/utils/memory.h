#pragma once
#include <Windows.h>
#include <cstdint>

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

}
