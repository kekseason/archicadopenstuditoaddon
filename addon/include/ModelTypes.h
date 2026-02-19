#pragma once

#include <array>
#include <string>
#include <vector>

namespace aepr {

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

enum class SurfaceType {
    Wall,
    Roof,
    Floor,
    Window,
    Door,
    Unknown
};

struct Surface {
    std::string id;
    std::string zoneId;
    std::string parentSurfaceId;
    SurfaceType type = SurfaceType::Unknown;
    std::vector<Vec3> vertices;
};

struct Zone {
    std::string id;
    std::string name;
    double floorAreaM2 = 0.0;
    double volumeM3 = 0.0;
    Vec3 centroid;
    double elevationM = 0.0;
    std::vector<Surface> surfaces;
    std::vector<Surface> openings;
};

struct EnergyModel {
    std::vector<Zone> zones;
};

struct SimulationSummary {
    double annualTotalEnergyKWh = 0.0;
    double euiKWhM2Yr = 0.0;
    std::array<double, 12> monthlyHeatingKWh{};
    std::array<double, 12> monthlyCoolingKWh{};
    double peakHeatingW = 0.0;
    double peakCoolingW = 0.0;
    std::string note;
};

}  // namespace aepr
