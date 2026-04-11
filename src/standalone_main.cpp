#include "detector/ProcessDetector.h"
#include "injector/DllInjector.h"
#include "utils/Logger.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <set>
#include <Windows.h>

// Hide console window for standalone exe
void HideConsole() {
    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_HIDE);
}

// Show console window
void ShowConsole() {
    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_SHOW);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Allocate console for output
    AllocConsole();
    freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
    freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
    freopen_s((FILE**)stdin, "CONIN$", "r", stdin);
    
    Logger::Init("injector.log");
    
    std::string dllPath = "client.dll";

    std::cout << "=================================\n";
    std::cout << "  Auto-Injector - Minecraft\n";
    std::cout << "=================================\n\n";
    std::cout << "[*] Monitoring for Minecraft clients...\n";
    std::cout << "[*] Checking every 5 seconds\n";
    std::cout << "[*] Close this window to exit\n\n";

    ProcessDetector detector;
    DllInjector injector(dllPath);
    std::set<DWORD> injectedPids;

    while (true) {
        auto clients = detector.FindMinecraftClients();

        if (!clients.empty()) {
            for (const auto& client : clients) {
                if (injectedPids.find(client.pid) != injectedPids.end()) {
                    continue;
                }

                std::cout << "[+] Found new client: " << client.name << " (PID: " << client.pid << ")\n";
                std::cout << "[*] Injecting...\n";
                
                InjectionResult result = injector.Inject(client.pid);
                
                switch (result) {
                    case InjectionResult::Success:
                        std::cout << "[+] SUCCESS! Injected into " << client.name << "\n";
                        Logger::Log(LogLevel::Info, "Auto-injected into " + client.name + " (PID: " + std::to_string(client.pid) + ")");
                        injectedPids.insert(client.pid);
                        break;
                    case InjectionResult::ProcessNotFound:
                        std::cerr << "[!] Process not found.\n";
                        break;
                    case InjectionResult::AccessDenied:
                        std::cerr << "[!] Access denied. Make sure you're running as Administrator.\n";
                        break;
                    case InjectionResult::DllNotFound:
                        std::cerr << "[!] DLL not found: " << dllPath << "\n";
                        std::cerr << "[!] Make sure client.dll is in the same folder.\n";
                        return 2;
                    case InjectionResult::InjectionFailed:
                        std::cerr << "[!] Injection failed.\n";
                        break;
                }
                std::cout << "\n";
            }
        }

        // Clean up dead processes
        auto it = injectedPids.begin();
        while (it != injectedPids.end()) {
            HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, *it);
            if (!hProcess) {
                std::cout << "[*] Process " << *it << " has exited.\n";
                it = injectedPids.erase(it);
            } else {
                CloseHandle(hProcess);
                ++it;
            }
        }

        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
    
    return 0;
}