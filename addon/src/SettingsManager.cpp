#include "SettingsManager.h"

#include <cstdlib>
#include <fstream>
#include <sstream>

namespace aepr {

namespace {
std::string ExtractString(const std::string& json, const std::string& key) {
    const auto keyToken = "\"" + key + "\"";
    const auto keyPos = json.find(keyToken);
    if (keyPos == std::string::npos) return {};
    const auto colon = json.find(':', keyPos + keyToken.size());
    if (colon == std::string::npos) return {};
    const auto firstQuote = json.find('"', colon + 1);
    if (firstQuote == std::string::npos) return {};
    const auto secondQuote = json.find('"', firstQuote + 1);
    if (secondQuote == std::string::npos) return {};
    return json.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}
}

SettingsManager::SettingsManager() {
    const char* appData = std::getenv("APPDATA");
    const std::filesystem::path base = appData ? appData : ".";
    settingsPath = base / "ArchicadEnergyPlusRunner" / "settings.json";
}

bool SettingsManager::Load(Settings& outSettings, std::string& outError) const {
    outSettings = {};
    if (!std::filesystem::exists(settingsPath)) return true;

    std::ifstream file(settingsPath);
    if (!file.is_open()) {
        outError = "Unable to open settings file.";
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    const std::string json = buffer.str();
    outSettings.enginePath = ExtractString(json, "enginePath");
    outSettings.lastEpwPath = ExtractString(json, "lastEpwPath");
    outSettings.lastOutputDir = ExtractString(json, "lastOutputDir");
    const auto units = ExtractString(json, "units");
    if (!units.empty()) outSettings.units = units;
    return true;
}

bool SettingsManager::Save(const Settings& settings, std::string& outError) const {
    std::filesystem::create_directories(settingsPath.parent_path());
    std::ofstream file(settingsPath, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        outError = "Unable to write settings file.";
        return false;
    }
    file << "{\n";
    file << "  \"enginePath\": \"" << settings.enginePath << "\",\n";
    file << "  \"lastEpwPath\": \"" << settings.lastEpwPath << "\",\n";
    file << "  \"lastOutputDir\": \"" << settings.lastOutputDir << "\",\n";
    file << "  \"units\": \"" << settings.units << "\"\n";
    file << "}\n";
    return true;
}

const std::filesystem::path& SettingsManager::GetSettingsPath() const { return settingsPath; }

}  // namespace aepr
