#pragma once
#include <string>
#include <fstream>
#include <mutex>

enum class LogLevel {
    Info,
    Warning,
    Error
};

class Logger {
public:
    static void Init(const std::string& filename);
    static void Log(LogLevel level, const std::string& message);
    static void Shutdown();

private:
    static std::ofstream s_LogFile;
    static std::mutex s_Mutex;
    static std::string GetTimestamp();
    static std::string LevelToString(LogLevel level);
};
