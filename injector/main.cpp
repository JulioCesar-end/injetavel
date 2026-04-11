#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <string>

// ─── NtCreateThreadEx (bypassa proteção do CreateRemoteThread) ────────────────
typedef NTSTATUS(NTAPI* NtCreateThreadEx_t)(
    PHANDLE             ThreadHandle,
    ACCESS_MASK         DesiredAccess,
    LPVOID              ObjectAttributes,
    HANDLE              ProcessHandle,
    LPTHREAD_START_ROUTINE StartAddress,
    LPVOID              Parameter,
    BOOL                CreateSuspended,
    DWORD               StackZeroBits,
    DWORD               SizeOfStackCommit,
    DWORD               SizeOfStackReserve,
    LPVOID              BytesBuffer
);

// ─── SeDebugPrivilege ─────────────────────────────────────────────────────────
static bool EnableDebugPrivilege() {
    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
        return false;

    LUID luid;
    if (!LookupPrivilegeValueA(nullptr, "SeDebugPrivilege", &luid)) {
        CloseHandle(hToken);
        return false;
    }

    TOKEN_PRIVILEGES tp{};
    tp.PrivilegeCount           = 1;
    tp.Privileges[0].Luid       = luid;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    bool ok = (GetLastError() == ERROR_SUCCESS);
    CloseHandle(hToken);
    return ok;
}

// ─── PID por nome ─────────────────────────────────────────────────────────────
static DWORD GetProcessID(const std::string& procName) {
    DWORD pid  = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32 entry{};
    entry.dwSize = sizeof(entry);

    if (Process32First(snap, &entry)) {
        do {
            if (procName == entry.szExeFile) {
                pid = entry.th32ProcessID;
                break;
            }
        } while (Process32Next(snap, &entry));
    }

    CloseHandle(snap);
    return pid;
}

// ─── Injeção via NtCreateThreadEx ────────────────────────────────────────────
static bool Inject(DWORD pid, const std::string& dllPath) {
    // Resolve NtCreateThreadEx em ntdll
    NtCreateThreadEx_t NtCreateThreadEx = reinterpret_cast<NtCreateThreadEx_t>(
        GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtCreateThreadEx")
    );
    if (!NtCreateThreadEx) {
        std::cerr << "[!] NtCreateThreadEx nao encontrado.\n";
        return false;
    }

    HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!hProc) {
        std::cerr << "[!] OpenProcess falhou. Erro: " << GetLastError() << "\n";
        return false;
    }

    // Aloca e escreve o path da DLL no processo alvo
    void* remMem = VirtualAllocEx(hProc, nullptr, dllPath.size() + 1,
                                  MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remMem) {
        std::cerr << "[!] VirtualAllocEx falhou. Erro: " << GetLastError() << "\n";
        CloseHandle(hProc);
        return false;
    }

    if (!WriteProcessMemory(hProc, remMem, dllPath.c_str(), dllPath.size() + 1, nullptr)) {
        std::cerr << "[!] WriteProcessMemory falhou. Erro: " << GetLastError() << "\n";
        VirtualFreeEx(hProc, remMem, 0, MEM_RELEASE);
        CloseHandle(hProc);
        return false;
    }

    FARPROC loadLib = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");

    HANDLE hThread = nullptr;
    NTSTATUS status = NtCreateThreadEx(
        &hThread,
        GENERIC_ALL,
        nullptr,
        hProc,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLib),
        remMem,
        FALSE, 0, 0, 0, nullptr
    );

    if (status != 0 || !hThread) {
        std::cerr << "[!] NtCreateThreadEx falhou. NTSTATUS: 0x"
                  << std::hex << status << "\n";
        VirtualFreeEx(hProc, remMem, 0, MEM_RELEASE);
        CloseHandle(hProc);
        return false;
    }

    WaitForSingleObject(hThread, 5000);

    DWORD exitCode = 0;
    GetExitCodeThread(hThread, &exitCode);

    CloseHandle(hThread);
    VirtualFreeEx(hProc, remMem, 0, MEM_RELEASE);
    CloseHandle(hProc);

    return exitCode != 0;
}

// ─── Path absoluto ────────────────────────────────────────────────────────────
static std::string ResolvePath(const std::string& rel) {
    char buf[MAX_PATH];
    GetFullPathNameA(rel.c_str(), MAX_PATH, buf, nullptr);
    return std::string(buf);
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    SetConsoleTitleA("Injector");

    if (EnableDebugPrivilege())
        std::cout << "[+] SeDebugPrivilege habilitado.\n";
    else
        std::cout << "[!] SeDebugPrivilege falhou (continuando...)\n";

    std::string target  = "javaw.exe";
    std::string dllName = "base.dll";

    if (argc >= 2) target  = argv[1];
    if (argc >= 3) dllName = argv[2];

    std::string dllPath = ResolvePath(dllName);

    std::cout << "================================\n";
    std::cout << "  Minecraft Base Injector\n";
    std::cout << "================================\n";
    std::cout << "[*] Alvo  : " << target  << "\n";
    std::cout << "[*] DLL   : " << dllPath << "\n\n";

    if (GetFileAttributesA(dllPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        std::cerr << "[!] DLL nao encontrada: " << dllPath << "\n";
        std::cout << "\nPressione Enter para sair...";
        std::cin.get();
        return 1;
    }

    std::cout << "[*] Aguardando " << target << "...\n";
    DWORD pid = 0;
    for (int i = 0; i < 60 && pid == 0; i++) {
        pid = GetProcessID(target);
        if (pid == 0) Sleep(500);
    }

    if (pid == 0) {
        std::cerr << "[!] Processo nao encontrado.\n";
        std::cout << "\nPressione Enter para sair...";
        std::cin.get();
        return 1;
    }

    std::cout << "[+] Processo encontrado! PID: " << pid << "\n";
    std::cout << "[*] Injetando...\n";

    if (Inject(pid, dllPath)) {
        std::cout << "[+] Injecao concluida com sucesso!\n";
    } else {
        std::cerr << "[!] Injecao falhou.\n";
        std::cout << "\nPressione Enter para sair...";
        std::cin.get();
        return 1;
    }

    std::cout << "\nPressione Enter para sair...";
    std::cin.get();
    return 0;
}
