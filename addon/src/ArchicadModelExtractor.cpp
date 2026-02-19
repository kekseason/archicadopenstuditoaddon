#include "ArchicadModelExtractor.h"

#include "ArchicadApiShim.h"

namespace aepr {

bool ArchicadModelExtractor::Extract(EnergyModel& outModel, std::string& outMessage) const {
    outModel = {};
    if (!ArchicadApiShim::ExtractFallbackModel(outModel, outMessage)) {
        outMessage = "No spaces/zones found. Please create at least one zone before simulation.";
        return false;
    }
    return true;
}

}  // namespace aepr
