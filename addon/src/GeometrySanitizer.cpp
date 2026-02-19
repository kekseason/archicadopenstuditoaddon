#include "GeometrySanitizer.h"

#include <algorithm>

namespace aepr {

bool GeometrySanitizer::Sanitize(EnergyModel& ioModel, std::string& outMessage) const {
    for (auto& zone : ioModel.zones) {
        for (auto& surface : zone.surfaces) {
            if (surface.vertices.size() < 3) {
                outMessage = "Found a surface with fewer than 3 vertices.";
                return false;
            }
            surface.vertices.erase(std::unique(surface.vertices.begin(), surface.vertices.end(), [](const Vec3& a, const Vec3& b) {
                return a.x == b.x && a.y == b.y && a.z == b.z;
            }), surface.vertices.end());
            if (surface.vertices.size() < 3) {
                outMessage = "A surface collapsed while sanitizing duplicate vertices.";
                return false;
            }
        }
    }
    outMessage = "Geometry sanitized.";
    return true;
}

}  // namespace aepr
