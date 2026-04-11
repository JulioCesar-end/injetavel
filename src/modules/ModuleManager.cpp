#include "ModuleManager.h"
#include "../utils/Logger.h"

void ModuleManager::Init() {
    // Register your modules here:
    // Register<MyModule>();

    Logger::Log("[ModuleManager] %zu modules loaded.", m_Modules.size());
}

void ModuleManager::Shutdown() {
    m_Modules.clear();
}

void ModuleManager::OnUpdate() {
    for (auto& mod : m_Modules)
        if (mod->IsEnabled()) mod->OnUpdate();
}

void ModuleManager::OnRender() {
    for (auto& mod : m_Modules)
        if (mod->IsEnabled()) mod->OnRender();
}

void ModuleManager::OnKey(int key) {
    for (auto& mod : m_Modules) {
        if (mod->GetKey() == key)
            mod->Toggle();
        mod->OnKey(key);
    }
}

Module* ModuleManager::GetModule(const std::string& name) {
    for (auto& mod : m_Modules)
        if (mod->GetName() == name) return mod.get();
    return nullptr;
}
