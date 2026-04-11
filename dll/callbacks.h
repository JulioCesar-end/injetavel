#pragma once
#include <functional>
#include <string>
#include <map>

struct FrameData {
    int mode;
    int count;
    int type;
    const void* indices;
};

class HookCallbacks {
public:
    static HookCallbacks& Get() {
        static HookCallbacks instance;
        return instance;
    }

    using FrameCallback = std::function<bool(const FrameData&)>;
    using SwapCallback = std::function<void(void*)>;

    void RegisterFrameCallback(const std::string& name, FrameCallback cb) {
        m_FrameCallbacks[name] = cb;
    }

    void RegisterSwapCallback(const std::string& name, SwapCallback cb) {
        m_SwapCallbacks[name] = cb;
    }

    bool InvokeFrameCallbacks(const FrameData& data) {
        for (auto& [name, cb] : m_FrameCallbacks) {
            if (!cb(data)) return false;
        }
        return true;
    }

    void InvokeSwapCallbacks(void* hdc) {
        for (auto& [name, cb] : m_SwapCallbacks) {
            cb(hdc);
        }
    }

    void Clear() {
        m_FrameCallbacks.clear();
        m_SwapCallbacks.clear();
    }

private:
    HookCallbacks() = default;
    std::map<std::string, FrameCallback> m_FrameCallbacks;
    std::map<std::string, SwapCallback> m_SwapCallbacks;
};
