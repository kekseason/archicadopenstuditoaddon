#include "Logger.h"

#include <chrono>
#include <iomanip>

namespace aepr {

Logger::Logger(const std::filesystem::path& filePath) {
    std::filesystem::create_directories(filePath.parent_path());
    stream.open(filePath, std::ios::out | std::ios::app);
}

void Logger::Info(const std::string& message) { Write("INFO", message); }
void Logger::Warn(const std::string& message) { Write("WARN", message); }
void Logger::Error(const std::string& message) { Write("ERROR", message); }

void Logger::Write(const char* level, const std::string& message) {
    std::scoped_lock lock(mutex);
    if (!stream.is_open()) {
        return;
    }
    const auto now = std::chrono::system_clock::now();
    const auto tt = std::chrono::system_clock::to_time_t(now);
    stream << std::put_time(std::localtime(&tt), "%Y-%m-%d %H:%M:%S") << " [" << level << "] " << message << '\n';
    stream.flush();
}

}  // namespace aepr
