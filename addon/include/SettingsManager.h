#pragma once

#include <filesystem>
#include <string>

namespace aepr {

struct Settings {
    std::string enginePath;
    std::string lastEpwPath;
    std::string lastOutputDir;
    std::string units = "SI";
};

class SettingsManager {
public:
    SettingsManager();

    bool Load(Settings& outSettings, std::string& outError) const;
    bool Save(const Settings& settings, std::string& outError) const;
    const std::filesystem::path& GetSettingsPath() const;

private:
    std::filesystem::path settingsPath;
};

}  // namespace aepr
