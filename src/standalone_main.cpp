#include "detector/ProcessDetector.h"
#include "injector/DllInjector.h"
#include "utils/Logger.h"
#include "utils/InjectorCore.h"
#include <iostream>
#include <Windows.h>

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

    InjectorCore core(dllPath);
    core.RunInjectionLoop();
    
    return 0;
}