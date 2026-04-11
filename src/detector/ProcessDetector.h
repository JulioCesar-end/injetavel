#pragma once
#include <Windows.h>
#include <string>
#include <vector>

struct ClientInfo {
    DWORD pid;
    std::string name;
    std::string executablePath;
};

class ProcessDetector {
public:
    ProcessDetector();
    std::vector<ClientInfo> FindMinecraftClients();

private:
    bool IsMinecraftClient(DWORD pid, ClientInfo& outInfo);
    bool IsLunarClientJava(DWORD pid, const std::string& processPath);
    std::string GetProcessName(HANDLE hProcess);
    std::string GetModulePath(HANDLE hProcess);
    std::string GetProcessCommandLine(DWORD pid);
    std::string GetWindowTitle(DWORD pid);
    bool EnableDebugPrivilege();

    std::vector<std::string> m_JavaProcesses = {
        "javaw.exe",
        "java.exe"
    };
    
    std::vector<std::string> m_OtherClients = {
        "badlion.exe",
        "feather.exe",
        "minecraft.exe",
        "LaunchWrapper.exe"
    };
};
