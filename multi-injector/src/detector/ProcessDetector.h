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
    std::string GetProcessName(HANDLE hProcess);
    std::string GetModulePath(HANDLE hProcess);
    bool EnableDebugPrivilege();

    std::vector<std::string> m_KnownClients = {
        "javaw.exe",
        "java.exe",
        "badlion.exe",
        "lunarclient.exe",
        "Lunar Client",
        "Lunar Client.exe",
        "feather.exe",
        "minecraft.exe",
        "LaunchWrapper.exe"
    };
};
