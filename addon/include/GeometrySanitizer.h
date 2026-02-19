#pragma once

#include "ModelTypes.h"

#include <string>

namespace aepr {

class GeometrySanitizer {
public:
    bool Sanitize(EnergyModel& ioModel, std::string& outMessage) const;
};

}  // namespace aepr
