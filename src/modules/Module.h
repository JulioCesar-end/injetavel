#pragma once
#include <string>
#include <Windows.h>

enum class Category {
    Combat,
    Movement,
    Visual,
    Player,
    Misc
};

class Module {
public:
    Module(const std::string& name, const std::string& description, Category category, int key = 0)
        : m_Name(name), m_Description(description), m_Category(category), m_Key(key) {}

    virtual ~Module() = default;

    virtual void OnEnable()  {}
    virtual void OnDisable() {}
    virtual void OnUpdate()  {}
    virtual void OnRender()  {}
    virtual void OnKey(int key) {}

    void Toggle() {
        m_Enabled = !m_Enabled;
        m_Enabled ? OnEnable() : OnDisable();
    }

    void SetEnabled(bool state) {
        if (m_Enabled != state) Toggle();
    }

    bool IsEnabled()                   const { return m_Enabled; }
    const std::string& GetName()       const { return m_Name; }
    const std::string& GetDescription()const { return m_Description; }
    Category GetCategory()             const { return m_Category; }
    int GetKey()                       const { return m_Key; }
    void SetKey(int key)                     { m_Key = key; }

protected:
    std::string m_Name;
    std::string m_Description;
    Category    m_Category;
    int         m_Key;
    bool        m_Enabled = false;
};
