#pragma once

#include "ModelTypes.h"
#include "SettingsManager.h"

#include <atomic>
#include <filesystem>
#include <optional>
#include <string>

namespace aepr {

class PaletteController {
public:
    void Open();

private:
    bool RunSimulation();
    std::filesystem::path ResolveEnginePath(const Settings& settings) const;
    void PrintSummary(const SimulationSummary& summary) const;

    SettingsManager settingsManager;
    Settings settings;
    std::atomic<bool> cancelRequested{false};
};

}  // namespace aepr
