#pragma once

#include "ModelTypes.h"

#include <string>

namespace aepr {

class ArchicadModelExtractor {
public:
    bool Extract(EnergyModel& outModel, std::string& outMessage) const;
};

}  // namespace aepr
