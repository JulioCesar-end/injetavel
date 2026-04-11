#include "detector/ProcessDetector.h"
#include "injector/DllInjector.h"
#include "utils/Logger.h"
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    Logger::Init("injector.log");
    
    std::string dllPath = "client.dll";
    if (argc >= 2) dllPath = argv[1];

    std::cout << "=================================\n";
    std::cout << "  Multi-Client MC Injector\n";
    std::cout << "=================================\n\n";

    ProcessDetector detector;
    auto clients = detector.FindMinecraftClients();

    if (clients.empty()) {
        std::cerr << "[!] No Minecraft clients found.\n";
        Logger::Log(LogLevel::Error, "No clients detected");
        return 1;
    }

    std::cout << "[+] Found " << clients.size() << " client(s):\n";
    for (const auto& client : clients) {
        std::cout << "    - " << client.name << " (PID: " << client.pid << ")\n";
    }

    DllInjector injector(dllPath);
    int successCount = 0;

    for (const auto& client : clients) {
        std::cout << "\n[*] Injecting into " << client.name << "...\n";
        
        InjectionResult result = injector.Inject(client.pid);
        
        switch (result) {
            case InjectionResult::Success:
                std::cout << "[+] Success!\n";
                Logger::Log(LogLevel::Info, "Injected into " + client.name);
                successCount++;
                break;
            case InjectionResult::ProcessNotFound:
                std::cerr << "[!] Process not found.\n";
                Logger::Log(LogLevel::Error, "Process not found: " + client.name);
                break;
            case InjectionResult::AccessDenied:
                std::cerr << "[!] Access denied. Run as administrator.\n";
                Logger::Log(LogLevel::Error, "Access denied: " + client.name);
                break;
            case InjectionResult::DllNotFound:
                std::cerr << "[!] DLL not found: " << dllPath << "\n";
                Logger::Log(LogLevel::Error, "DLL not found");
                return 2;
            case InjectionResult::InjectionFailed:
                std::cerr << "[!] Injection failed.\n";
                Logger::Log(LogLevel::Error, "Injection failed: " + client.name);
                break;
        }
    }

    std::cout << "\n[*] Injected into " << successCount << "/" << clients.size() << " clients.\n";
    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    
    return (successCount > 0) ? 0 : 3;
}
