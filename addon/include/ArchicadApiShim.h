#pragma once

#include "ModelTypes.h"

#include <string>

namespace aepr {

class ArchicadApiShim {
public:
    static bool IsRunningInsideArchicad();
    static bool RegisterMenuAndPalette(std::string& outMessage);
    static void ShowPalette();
    static bool ExtractFallbackModel(EnergyModel& outModel, std::string& outMessage);
};

}  // namespace aepr
