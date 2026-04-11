#pragma once
#include "../detector/ProcessDetector.h"
#include "../injector/DllInjector.h"
#include "Logger.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <set>

class InjectorCore {
private:
    ProcessDetector detector;
    DllInjector injector;
    std::set<DWORD> injectedPids;

public:
    InjectorCore(const std::string& dllPath) : injector(dllPath) {}

    void RunInjectionLoop() {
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
                    HandleInjectionResult(result, client);
                    std::cout << "\n";
                }
            }

            CleanupDeadProcesses();
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }

private:
    void HandleInjectionResult(InjectionResult result, const ClientInfo& client) {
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
                std::cerr << "[!] DLL not found. Make sure client.dll is in the same folder.\n";
                Logger::Log(LogLevel::Error, "DLL not found");
                exit(2);
            case InjectionResult::InjectionFailed:
                std::cerr << "[!] Injection failed.\n";
                Logger::Log(LogLevel::Error, "Injection failed: " + client.name);
                break;
        }
    }

    void CleanupDeadProcesses() {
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
    }
};