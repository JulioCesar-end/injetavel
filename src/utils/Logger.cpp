#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

std::ofstream Logger::s_LogFile;
std::mutex Logger::s_Mutex;

void Logger::Init(const std::string& filename) {
    std::lock_guard<std::mutex> lock(s_Mutex);
    s_LogFile.open(filename, std::ios::app);
    if (s_LogFile.is_open()) {
        s_LogFile << "\n=== Session started at " << GetTimestamp() << " ===\n";
    }
}

void Logger::Log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(s_Mutex);
    if (!s_LogFile.is_open()) return;

    s_LogFile << "[" << GetTimestamp() << "] "
              << "[" << LevelToString(level) << "] "
              << message << "\n";
    s_LogFile.flush();
}

void Logger::Shutdown() {
    std::lock_guard<std::mutex> lock(s_Mutex);
    if (s_LogFile.is_open()) {
        s_LogFile << "=== Session ended at " << GetTimestamp() << " ===\n\n";
        s_LogFile.close();
    }
}

std::string Logger::GetTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string Logger::LevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        default:                return "UNKNOWN";
    }
}
