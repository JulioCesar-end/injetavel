#include "detector/ProcessDetector.h"
#include "injector/DllInjector.h"
#include "utils/Logger.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <set>

int main(int argc, char* argv[]) {
    Logger::Init("injector.log");
    
    std::string dllPath = "client.dll";
    if (argc >= 2) dllPath = argv[1];

    std::cout << "=================================\n";
    std::cout << "  Auto-Injector - Lunar Client\n";
    std::cout << "=================================\n\n";
    std::cout << "[*] Monitoring for Minecraft clients...\n";
    std::cout << "[*] Checking every 5 seconds\n";
    std::cout << "[*] Press Ctrl+C to exit\n\n";

    ProcessDetector detector;
    DllInjector injector(dllPath);
    std::set<DWORD> injectedPids; // Track already injected processes

    while (true) {
        auto clients = detector.FindMinecraftClients();

        if (!clients.empty()) {
            for (const auto& client : clients) {
                // Skip if already injected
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
                        Logger::Log(LogLevel::Error, "Process not found: " + client.name);
                        break;
                    case InjectionResult::AccessDenied:
                        std::cerr << "[!] Access denied. Make sure you're running as Administrator.\n";
                        Logger::Log(LogLevel::Error, "Access denied: " + client.name);
                        break;
                    case InjectionResult::DllNotFound:
                        std::cerr << "[!] DLL not found: " << dllPath << "\n";
                        std::cerr << "[!] Make sure client.dll is in the same folder.\n";
                        Logger::Log(LogLevel::Error, "DLL not found");
                        return 2;
                    case InjectionResult::InjectionFailed:
                        std::cerr << "[!] Injection failed.\n";
                        Logger::Log(LogLevel::Error, "Injection failed: " + client.name);
                        break;
                }
                std::cout << "\n";
            }
        }

        // Clean up PIDs of processes that no longer exist
        auto it = injectedPids.begin();
        while (it != injectedPids.end()) {
            HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, *it);
            if (!hProcess) {
                std::cout << "[*] Process " << *it << " has exited. Removing from tracking.\n";
                it = injectedPids.erase(it);
            } else {
                CloseHandle(hProcess);
                ++it;
            }
        }

        // Wait 5 seconds before next check
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
    
    return 0;
}
