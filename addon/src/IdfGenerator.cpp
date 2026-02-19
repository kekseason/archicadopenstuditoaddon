#include "IdfGenerator.h"

#include <fstream>
#include <sstream>

namespace aepr {

namespace {
std::string SurfaceTypeToIdf(SurfaceType t) {
    switch (t) {
        case SurfaceType::Wall: return "Wall";
        case SurfaceType::Roof: return "Roof";
        case SurfaceType::Floor: return "Floor";
        default: return "Wall";
    }
}
}

bool IdfGenerator::ParseEpwHeader(const std::filesystem::path& epwPath, EpwSiteInfo& outInfo, std::string& outError) const {
    std::ifstream f(epwPath);
    if (!f.is_open()) {
        outError = "Could not open EPW file.";
        return false;
    }
    std::string line;
    if (!std::getline(f, line)) {
        outError = "EPW file is empty.";
        return false;
    }

    std::stringstream ss(line);
    std::string token;
    std::vector<std::string> tokens;
    while (std::getline(ss, token, ',')) tokens.push_back(token);
    if (tokens.size() >= 10 && tokens[0] == "LOCATION") {
        outInfo.city = tokens[1];
        outInfo.country = tokens[3];
        outInfo.latitude = std::stod(tokens[6]);
        outInfo.longitude = std::stod(tokens[7]);
        outInfo.timezone = std::stod(tokens[8]);
        outInfo.elevation = std::stod(tokens[9]);
    }
    return true;
}

bool IdfGenerator::Generate(const EnergyModel& model, const EpwSiteInfo& siteInfo, const std::filesystem::path& idfPath, std::string& outError) const {
    std::ofstream out(idfPath, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        outError = "Unable to create IDF file.";
        return false;
    }

    out << "Version, 24.2;\n";
    out << "Building, ArchicadExport, 0.0, City, 0.04, 0.4, FullExterior, 25;\n";
    out << "Timestep, 6;\nSimulationControl, Yes,Yes,No,No,Yes;\n";
    out << "RunPeriod, Annual,1,1,12,31,UseWeatherFile,Yes,Yes,No,Yes,Yes;\n";
    out << "Site:Location," << siteInfo.city << ',' << siteInfo.country << ',' << siteInfo.latitude << ',' << siteInfo.longitude << ',' << siteInfo.timezone << ',' << siteInfo.elevation << ";\n";
    out << "ScheduleTypeLimits, Any Number;\nSchedule:Compact, AlwaysOn, Any Number, Through: 12/31, For: AllDays, Until: 24:00, 1;\n";
    out << "Material, StdMat, MediumRough, 0.2, 0.8, 1800, 900;\n";
    out << "Construction, StdWall, StdMat;\n";

    for (const auto& zone : model.zones) {
        out << "Zone," << zone.name << ",0,0," << zone.elevationM << ",1,1,autocalculate," << zone.volumeM3 << ";\n";
        out << "ZoneHVAC:IdealLoadsAirSystem, Ideal_" << zone.id << ";\n";
        out << "ZoneHVAC:EquipmentConnections," << zone.name << "," << zone.name << " EqList," << zone.name << " Inlet," << zone.name << " Exhaust,," << zone.name << " ZoneAirNode;\n";

        for (const auto& s : zone.surfaces) {
            out << "BuildingSurface:Detailed," << s.id << ',' << SurfaceTypeToIdf(s.type) << ",StdWall," << zone.name << ",Outdoors,,SunExposed,WindExposed,0.5," << s.vertices.size();
            for (const auto& v : s.vertices) out << ',' << v.x << ',' << v.y << ',' << v.z;
            out << ";\n";
        }

        for (const auto& o : zone.openings) {
            out << "FenestrationSurface:Detailed," << o.id << ",Window,StdWall," << o.parentSurfaceId << ",,0.5," << o.vertices.size();
            for (const auto& v : o.vertices) out << ',' << v.x << ',' << v.y << ',' << v.z;
            out << ";\n";
        }

        out << "People, People_" << zone.id << ',' << zone.name << ",AlwaysOn,People/Area,,0.05,,,,;\n";
        out << "Lights, Lights_" << zone.id << ',' << zone.name << ",AlwaysOn,LightingLevel,,10,,,,;\n";
        out << "ElectricEquipment, Equip_" << zone.id << ',' << zone.name << ",AlwaysOn,EquipmentLevel,,8,,,,;\n";
    }

    out << "Output:SQLite, SimpleAndTabular;\n";
    out << "Output:Variable,*,Zone Ideal Loads Supply Air Total Heating Energy,Monthly;\n";
    out << "Output:Variable,*,Zone Ideal Loads Supply Air Total Cooling Energy,Monthly;\n";
    return true;
}

}  // namespace aepr
