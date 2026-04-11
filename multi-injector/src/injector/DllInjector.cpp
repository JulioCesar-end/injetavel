#include "DllInjector.h"
#include "../utils/Logger.h"

typedef NTSTATUS(NTAPI* NtCreateThreadEx_t)(
    PHANDLE ThreadHandle,
    ACCESS_MASK DesiredAccess,
    LPVOID ObjectAttributes,
    HANDLE ProcessHandle,
    LPTHREAD_START_ROUTINE StartAddress,
    LPVOID Parameter,
    BOOL CreateSuspended,
    DWORD StackZeroBits,
    DWORD SizeOfStackCommit,
    DWORD SizeOfStackReserve,
    LPVOID BytesBuffer
);

DllInjector::DllInjector(const std::string& dllPath)
    : m_DllPath(GetAbsolutePath(dllPath)) {}

bool DllInjector::ValidateDll() {
    return GetFileAttributesA(m_DllPath.c_str()) != INVALID_FILE_ATTRIBUTES;
}

std::string DllInjector::GetAbsolutePath(const std::string& relativePath) {
    char buffer[MAX_PATH];
    GetFullPathNameA(relativePath.c_str(), MAX_PATH, buffer, nullptr);
    return std::string(buffer);
}

InjectionResult DllInjector::Inject(DWORD pid) {
    if (!ValidateDll()) {
        return InjectionResult::DllNotFound;
    }

    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!hProcess) {
        DWORD error = GetLastError();
        if (error == ERROR_ACCESS_DENIED)
            return InjectionResult::AccessDenied;
        return InjectionResult::ProcessNotFound;
    }

    InjectionResult result = InjectViaNtCreateThreadEx(hProcess);
    
    if (result != InjectionResult::Success) {
        result = InjectViaLoadLibrary(hProcess);
    }

    CloseHandle(hProcess);
    return result;
}

InjectionResult DllInjector::InjectViaLoadLibrary(HANDLE hProcess) {
    void* remoteMemory = VirtualAllocEx(hProcess, nullptr, m_DllPath.size() + 1,
                                        MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remoteMemory) {
        return InjectionResult::InjectionFailed;
    }

    if (!WriteProcessMemory(hProcess, remoteMemory, m_DllPath.c_str(),
                           m_DllPath.size() + 1, nullptr)) {
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        return InjectionResult::InjectionFailed;
    }

    FARPROC loadLibAddr = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");
    HANDLE hThread = CreateRemoteThread(hProcess, nullptr, 0,
                                       reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLibAddr),
                                       remoteMemory, 0, nullptr);

    if (!hThread) {
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        return InjectionResult::InjectionFailed;
    }

    WaitForSingleObject(hThread, 5000);

    DWORD exitCode = 0;
    GetExitCodeThread(hThread, &exitCode);

    CloseHandle(hThread);
    VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);

    return (exitCode != 0) ? InjectionResult::Success : InjectionResult::InjectionFailed;
}

InjectionResult DllInjector::InjectViaNtCreateThreadEx(HANDLE hProcess) {
    NtCreateThreadEx_t NtCreateThreadEx = reinterpret_cast<NtCreateThreadEx_t>(
        GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtCreateThreadEx")
    );

    if (!NtCreateThreadEx) {
        return InjectionResult::InjectionFailed;
    }

    void* remoteMemory = VirtualAllocEx(hProcess, nullptr, m_DllPath.size() + 1,
                                        MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remoteMemory) {
        return InjectionResult::InjectionFailed;
    }

    if (!WriteProcessMemory(hProcess, remoteMemory, m_DllPath.c_str(),
                           m_DllPath.size() + 1, nullptr)) {
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        return InjectionResult::InjectionFailed;
    }

    FARPROC loadLibAddr = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");
    HANDLE hThread = nullptr;

    NTSTATUS status = NtCreateThreadEx(
        &hThread, GENERIC_ALL, nullptr, hProcess,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLibAddr),
        remoteMemory, FALSE, 0, 0, 0, nullptr
    );

    if (status != 0 || !hThread) {
        VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);
        return InjectionResult::InjectionFailed;
    }

    WaitForSingleObject(hThread, 5000);

    DWORD exitCode = 0;
    GetExitCodeThread(hThread, &exitCode);

    CloseHandle(hThread);
    VirtualFreeEx(hProcess, remoteMemory, 0, MEM_RELEASE);

    return (exitCode != 0) ? InjectionResult::Success : InjectionResult::InjectionFailed;
}
