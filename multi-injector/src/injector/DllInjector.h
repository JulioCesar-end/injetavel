#pragma once
#include <Windows.h>
#include <string>

enum class InjectionResult {
    Success,
    ProcessNotFound,
    AccessDenied,
    DllNotFound,
    InjectionFailed
};

class DllInjector {
public:
    explicit DllInjector(const std::string& dllPath);
    InjectionResult Inject(DWORD pid);

private:
    bool ValidateDll();
    std::string GetAbsolutePath(const std::string& relativePath);
    InjectionResult InjectViaLoadLibrary(HANDLE hProcess);
    InjectionResult InjectViaNtCreateThreadEx(HANDLE hProcess);

    std::string m_DllPath;
};
