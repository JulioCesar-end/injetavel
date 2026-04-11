#include "ProcessDetector.h"
#include "../utils/Logger.h"
#include <Psapi.h>
#include <algorithm>
#include <cctype>
#include <winternl.h>
#include <vector>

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

    std::string lowerName = processName;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    // Check Java processes first (priority for Lunar Client)
    for (const auto& javaProcess : m_JavaProcesses) {
        std::string lowerJava = javaProcess;
        std::transform(lowerJava.begin(), lowerJava.end(), lowerJava.begin(), ::tolower);

        if (lowerName == lowerJava) {
            // Check if this Java process is running Minecraft
            std::string windowTitle = GetWindowTitle(pid);
            std::string cmdLine = GetProcessCommandLine(pid);
            std::string lowerTitle = windowTitle;
            std::string lowerCmdLine = cmdLine;
            std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
            std::transform(lowerCmdLine.begin(), lowerCmdLine.end(), lowerCmdLine.begin(), ::tolower);
            
            // Check if it's any Minecraft client (not just Lunar)
            bool isMinecraft = false;
            std::string clientType = "Unknown Minecraft";
            
            // Check window title for any Minecraft indicators
            if (lowerTitle.find("minecraft") != std::string::npos ||
                lowerTitle.find("lunar") != std::string::npos ||
                lowerTitle.find("badlion") != std::string::npos ||
                lowerTitle.find("feather") != std::string::npos ||
                lowerTitle.find("pvp") != std::string::npos ||
                lowerTitle.find("client") != std::string::npos) {
                isMinecraft = true;
                clientType = windowTitle.empty() ? "Minecraft Client" : windowTitle;
            }
            
            // Check command line for Minecraft indicators
            if (!isMinecraft && (lowerCmdLine.find("minecraft") != std::string::npos ||
                lowerCmdLine.find("net.minecraft") != std::string::npos ||
                lowerCmdLine.find("launchwrapper") != std::string::npos ||
                lowerCmdLine.find("forge") != std::string::npos ||
                lowerCmdLine.find("fabric") != std::string::npos)) {
                isMinecraft = true;
                clientType = "Minecraft (Java)";
            }
            
            // Check process path for Minecraft indicators
            if (!isMinecraft) {
                std::string lowerPath = modulePath;
                std::transform(lowerPath.begin(), lowerPath.end(), lowerPath.begin(), ::tolower);
                
                if (lowerPath.find("minecraft") != std::string::npos ||
                    lowerPath.find("lunar") != std::string::npos ||
                    lowerPath.find("badlion") != std::string::npos ||
                    lowerPath.find("feather") != std::string::npos) {
                    isMinecraft = true;
                    clientType = "Minecraft Client";
                }
            }
            
            if (isMinecraft) {
                outInfo.pid = pid;
                outInfo.name = clientType;
                outInfo.executablePath = modulePath;
                Logger::Log(LogLevel::Info, "[MATCH] Found Minecraft client: " + clientType + " (PID: " + std::to_string(pid) + ")");
                return true;
            }
        }
    }

    // Check other known clients
    for (const auto& knownClient : m_OtherClients) {
        std::string lowerKnown = knownClient;
        std::transform(lowerKnown.begin(), lowerKnown.end(), lowerKnown.begin(), ::tolower);

        if (lowerName == lowerKnown) {
            outInfo.pid = pid;
            outInfo.name = processName;
            outInfo.executablePath = modulePath;
            Logger::Log(LogLevel::Info, "[MATCH] Found client: " + processName + " (PID: " + std::to_string(pid) + ")");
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



std::string ProcessDetector::GetProcessCommandLine(DWORD pid) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProcess) return "";
    
    std::string cmdLine;
    
    // Try to read command line from PEB (Process Environment Block)
    PROCESS_BASIC_INFORMATION pbi;
    typedef NTSTATUS(WINAPI* NtQueryInformationProcessPtr)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG, PULONG);
    
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    if (ntdll) {
        NtQueryInformationProcessPtr NtQueryInformationProcess = 
            (NtQueryInformationProcessPtr)GetProcAddress(ntdll, "NtQueryInformationProcess");
        
        if (NtQueryInformationProcess && 
            NtQueryInformationProcess(hProcess, ProcessBasicInformation, &pbi, sizeof(pbi), nullptr) == 0) {
            
            // Read PEB
            PEB peb;
            SIZE_T bytesRead;
            if (ReadProcessMemory(hProcess, pbi.PebBaseAddress, &peb, sizeof(peb), &bytesRead)) {
                
                // Read RTL_USER_PROCESS_PARAMETERS
                RTL_USER_PROCESS_PARAMETERS params;
                if (ReadProcessMemory(hProcess, peb.ProcessParameters, &params, sizeof(params), &bytesRead)) {
                    
                    // Read command line string
                    if (params.CommandLine.Length > 0 && params.CommandLine.Length < 32768) {
                        std::vector<wchar_t> buffer(params.CommandLine.Length / sizeof(wchar_t) + 1);
                        if (ReadProcessMemory(hProcess, params.CommandLine.Buffer, buffer.data(), 
                                            params.CommandLine.Length, &bytesRead)) {
                            buffer[params.CommandLine.Length / sizeof(wchar_t)] = L'\0';
                            
                            // Convert to narrow string
                            int size = WideCharToMultiByte(CP_UTF8, 0, buffer.data(), -1, nullptr, 0, nullptr, nullptr);
                            if (size > 0) {
                                std::vector<char> narrowBuffer(size);
                                WideCharToMultiByte(CP_UTF8, 0, buffer.data(), -1, narrowBuffer.data(), size, nullptr, nullptr);
                                cmdLine = narrowBuffer.data();
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Fallback: Check process modules for client indicators if command line reading failed
    if (cmdLine.empty()) {
        HMODULE hMods[1024];
        DWORD cbNeeded;
        
        if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
            for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++) {
                char szModName[MAX_PATH];
                if (GetModuleFileNameExA(hProcess, hMods[i], szModName, sizeof(szModName))) {
                    std::string modName = szModName;
                    std::transform(modName.begin(), modName.end(), modName.begin(), ::tolower);
                    
                    if (modName.find("lunar") != std::string::npos) {
                        cmdLine = "lunar-detected-via-modules";
                        break;
                    }
                }
            }
        }
    }
    
    CloseHandle(hProcess);
    return cmdLine;
}

std::string ProcessDetector::GetWindowTitle(DWORD pid) {
    struct WindowData {
        DWORD pid;
        std::string title;
    } data = { pid, "" };
    
    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        WindowData* pData = reinterpret_cast<WindowData*>(lParam);
        DWORD windowPid;
        GetWindowThreadProcessId(hwnd, &windowPid);
        
        if (windowPid == pData->pid && IsWindowVisible(hwnd)) {
            char title[256];
            if (GetWindowTextA(hwnd, title, sizeof(title)) > 0) {
                pData->title = std::string(title);
                return FALSE; // Found it, stop enumeration
            }
        }
        return TRUE; // Continue enumeration
    }, reinterpret_cast<LPARAM>(&data));
    
    return data.title;
}
