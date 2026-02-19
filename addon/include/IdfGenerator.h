#pragma once

#include "ModelTypes.h"

#include <filesystem>
#include <string>

namespace aepr {

struct EpwSiteInfo {
    std::string city = "Unknown";
    std::string country = "Unknown";
    double latitude = 0.0;
    double longitude = 0.0;
    double timezone = 0.0;
    double elevation = 0.0;
};

class IdfGenerator {
public:
    bool ParseEpwHeader(const std::filesystem::path& epwPath, EpwSiteInfo& outInfo, std::string& outError) const;
    bool Generate(const EnergyModel& model, const EpwSiteInfo& siteInfo, const std::filesystem::path& idfPath, std::string& outError) const;
};

}  // namespace aepr
