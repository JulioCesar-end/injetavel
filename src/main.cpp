#include "detector/ProcessDetector.h"
#include "injector/DllInjector.h"
#include "utils/Logger.h"
#include "utils/InjectorCore.h"
#include <iostream>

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

    InjectorCore core(dllPath);
    core.RunInjectionLoop();
    
    return 0;
}
