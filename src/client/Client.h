#pragma once
#include <string>

class Client {
public:
    static Client& Get() {
        static Client instance;
        return instance;
    }

    void Init();
    void Shutdown();

    const std::string& GetName()    const { return m_Name; }
    const std::string& GetVersion() const { return m_Version; }

private:
    Client() = default;

    std::string m_Name    = "Base";
    std::string m_Version = "1.0";
};
