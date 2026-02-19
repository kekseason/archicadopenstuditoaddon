#pragma once

#include "Logger.h"

#include <atomic>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>

namespace aepr {

struct RunContext {
    std::filesystem::path engineExePath;
    std::filesystem::path epwPath;
    std::filesystem::path idfPath;
    std::filesystem::path runDirectory;
};

struct RunResult {
    bool success = false;
    int exitCode = -1;
    std::filesystem::path errPath;
    std::filesystem::path sqlPath;
    std::filesystem::path htmlPath;
    std::string message;
};

class EnergyPlusRunner {
public:
    using ProgressCb = std::function<void(const std::string&)>;

    RunResult Run(const RunContext& context, Logger& logger, std::atomic<bool>& cancelRequested, ProgressCb cb) const;
};

}  // namespace aepr
