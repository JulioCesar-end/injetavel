#include "Client.h"
#include "../hooks/Hooks.h"
#include "../modules/ModuleManager.h"
#include "../utils/Logger.h"

void Client::Init() {
    Logger::CreateConsole();
    Logger::Log("[%s v%s] Initializing...", m_Name.c_str(), m_Version.c_str());

    Hooks::Init();
    ModuleManager::Get().Init();

    Logger::Log("[%s] Ready.", m_Name.c_str());
}

void Client::Shutdown() {
    Hooks::Shutdown();
    ModuleManager::Get().Shutdown();
}
