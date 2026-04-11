#include "ProcessDetector.h"
#include "../utils/Logger.h"
#include <Psapi.h>
#include <algorithm>
#include <cctype>

ProcessDetector::ProcessDetector() {
    EnableDebugPrivilege();
}

bool ProcessDetector::EnableDebugPrivilege() {
    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
        return false;

    LUID luid;
    if (!LookupPrivilegeValueA(nullptr, "SeDebugPrivilege", &luid)) {
        CloseHandle(hToken);
        return false;
    }

    TOKEN_PRIVILEGES tp{};
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    bool success = (GetLastError() == ERROR_SUCCESS);
    CloseHandle(hToken);
    return success;
}

std::vector<ClientInfo> ProcessDetector::FindMinecraftClients() {
    std::vector<ClientInfo> clients;
    DWORD processes[2048], bytesReturned;

    if (!EnumProcesses(processes, sizeof(processes), &bytesReturned))
        return clients;

    DWORD processCount = bytesReturned / sizeof(DWORD);

    for (DWORD i = 0; i < processCount; i++) {
        if (processes[i] == 0) continue;

        ClientInfo info;
        if (IsMinecraftClient(processes[i], info)) {
            clients.push_back(info);
        }
    }

    return clients;
}

bool ProcessDetector::IsMinecraftClient(DWORD pid, ClientInfo& outInfo) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProcess) return false;

    std::string processName = GetProcessName(hProcess);
    std::string modulePath = GetModulePath(hProcess);

    CloseHandle(hProcess);

    if (processName.empty()) return false;

    // Debug: Log all processes (uncomment to debug)
    // Logger::Log(LogLevel::Debug, "[DEBUG] Process found: " + processName);

    std::string lowerName = processName;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    for (const auto& knownClient : m_KnownClients) {
        std::string lowerKnown = knownClient;
        std::transform(lowerKnown.begin(), lowerKnown.end(), lowerKnown.begin(), ::tolower);

        // Exact match
        if (lowerName == lowerKnown) {
            outInfo.pid = pid;
            outInfo.name = processName;
            outInfo.executablePath = modulePath;
            Logger::Log(LogLevel::Info, "[MATCH] Found client: " + processName);
            return true;
        }

        // Substring match for "lunar" to catch variations like "Lunar Client (1.8.9)"
        if (lowerKnown.find("lunar") != std::string::npos && 
            lowerName.find("lunar") != std::string::npos) {
            outInfo.pid = pid;
            outInfo.name = processName;
            outInfo.executablePath = modulePath;
            Logger::Log(LogLevel::Info, "[MATCH] Found Lunar Client variant: " + processName);
            return true;
        }
    }

    return false;
}

std::string ProcessDetector::GetProcessName(HANDLE hProcess) {
    char buffer[MAX_PATH];
    HMODULE hMod;
    DWORD cbNeeded;

    if (EnumProcessModules(hProcess, &hMod, sizeof(hMod), &cbNeeded)) {
        if (GetModuleBaseNameA(hProcess, hMod, buffer, sizeof(buffer))) {
            return std::string(buffer);
        }
    }

    return "";
}

std::string ProcessDetector::GetModulePath(HANDLE hProcess) {
    char buffer[MAX_PATH];
    HMODULE hMod;
    DWORD cbNeeded;

    if (EnumProcessModules(hProcess, &hMod, sizeof(hMod), &cbNeeded)) {
        if (GetModuleFileNameExA(hProcess, hMod, buffer, sizeof(buffer))) {
            return std::string(buffer);
        }
    }

    return "";
}
