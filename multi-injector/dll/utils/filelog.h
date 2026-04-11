#pragma once
#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>

class FileLog {
public:
    static void Init(const std::string& filename = "error.log") {
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_File.open(filename, std::ios::app);
        if (s_File.is_open()) {
            s_File << "\n=== Session: " << GetTimestamp() << " ===\n";
            s_File.flush();
        }
    }

    static void Write(const std::string& message) {
        std::lock_guard<std::mutex> lock(s_Mutex);
        if (!s_File.is_open()) return;
        s_File << "[" << GetTimestamp() << "] " << message << "\n";
        s_File.flush();
    }

    static void Close() {
        std::lock_guard<std::mutex> lock(s_Mutex);
        if (s_File.is_open()) {
            s_File << "=== End session ===\n\n";
            s_File.close();
        }
    }

private:
    static std::string GetTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%H:%M:%S");
        return ss.str();
    }

    static std::ofstream s_File;
    static std::mutex s_Mutex;
};

inline std::ofstream FileLog::s_File;
inline std::mutex FileLog::s_Mutex;
