#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Module.h"

class ModuleManager {
public:
    static ModuleManager& Get() {
        static ModuleManager instance;
        return instance;
    }

    void Init();
    void Shutdown();

    void OnUpdate();
    void OnRender();
    void OnKey(int key);

    Module* GetModule(const std::string& name);

    const std::vector<std::unique_ptr<Module>>& GetModules() const { return m_Modules; }

private:
    ModuleManager() = default;

    template<typename T, typename... Args>
    void Register(Args&&... args) {
        m_Modules.push_back(std::make_unique<T>(std::forward<Args>(args)...));
    }

    std::vector<std::unique_ptr<Module>> m_Modules;
};
