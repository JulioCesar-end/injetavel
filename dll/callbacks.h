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

struct RenderData {
    float partialTicks;
    void* camera;
};

class HookCallbacks {
public:
    static HookCallbacks& Get() {
        static HookCallbacks instance;
        return instance;
    }

    using FrameCallback = std::function<bool(const FrameData&)>;
    using RenderCallback = std::function<void(const RenderData&)>;
    using SwapCallback = std::function<void(void*)>;

    void RegisterFrameCallback(const std::string& name, FrameCallback cb) {
        m_FrameCallbacks[name] = cb;
    }

    void RegisterRenderCallback(const std::string& name, RenderCallback cb) {
        m_RenderCallbacks[name] = cb;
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

    void InvokeRenderCallbacks(const RenderData& data) {
        for (auto& [name, cb] : m_RenderCallbacks) {
            cb(data);
        }
    }

    void InvokeSwapCallbacks(void* hdc) {
        for (auto& [name, cb] : m_SwapCallbacks) {
            cb(hdc);
        }
    }

    void Clear() {
        m_FrameCallbacks.clear();
        m_RenderCallbacks.clear();
        m_SwapCallbacks.clear();
    }

private:
    HookCallbacks() = default;
    std::map<std::string, FrameCallback> m_FrameCallbacks;
    std::map<std::string, RenderCallback> m_RenderCallbacks;
    std::map<std::string, SwapCallback> m_SwapCallbacks;
};
