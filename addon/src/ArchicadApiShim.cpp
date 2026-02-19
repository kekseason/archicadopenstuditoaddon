#include "ArchicadApiShim.h"

namespace aepr {

bool ArchicadApiShim::IsRunningInsideArchicad() { return false; }

bool ArchicadApiShim::RegisterMenuAndPalette(std::string& outMessage) {
    outMessage = "Archicad API shim active. Build with Archicad 29 DevKit to register real menu/palette handlers.";
    return true;
}

void ArchicadApiShim::ShowPalette() {}

bool ArchicadApiShim::ExtractFallbackModel(EnergyModel& outModel, std::string& outMessage) {
    Zone z;
    z.id = "Z1";
    z.name = "Zone_1";
    z.floorAreaM2 = 50.0;
    z.volumeM3 = 150.0;
    z.elevationM = 0.0;

    Surface wall;
    wall.id = "Z1_Wall_1";
    wall.zoneId = z.id;
    wall.type = SurfaceType::Wall;
    wall.vertices = {{0, 0, 0}, {0, 5, 0}, {0, 5, 3}, {0, 0, 3}};
    z.surfaces.push_back(wall);

    Surface floor;
    floor.id = "Z1_Floor_1";
    floor.zoneId = z.id;
    floor.type = SurfaceType::Floor;
    floor.vertices = {{0, 0, 0}, {5, 0, 0}, {5, 5, 0}, {0, 5, 0}};
    z.surfaces.push_back(floor);

    Surface roof;
    roof.id = "Z1_Roof_1";
    roof.zoneId = z.id;
    roof.type = SurfaceType::Roof;
    roof.vertices = {{0, 0, 3}, {0, 5, 3}, {5, 5, 3}, {5, 0, 3}};
    z.surfaces.push_back(roof);

    Surface win;
    win.id = "Z1_Win_1";
    win.zoneId = z.id;
    win.parentSurfaceId = wall.id;
    win.type = SurfaceType::Window;
    win.vertices = {{0, 1, 1}, {0, 2, 1}, {0, 2, 2}, {0, 1, 2}};
    z.openings.push_back(win);

    outModel.zones = {z};
    outMessage = "Using shim model with one default zone.";
    return true;
}

}  // namespace aepr
