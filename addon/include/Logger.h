#pragma once

#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

namespace aepr {

class Logger {
public:
    explicit Logger(const std::filesystem::path& filePath);
    void Info(const std::string& message);
    void Warn(const std::string& message);
    void Error(const std::string& message);

private:
    void Write(const char* level, const std::string& message);

    std::ofstream stream;
    std::mutex mutex;
};

}  // namespace aepr
