#pragma once

#include "ModelTypes.h"

#include <filesystem>
#include <string>

namespace aepr {

class ResultsParser {
public:
    bool ParseSql(const std::filesystem::path& sqlPath, double totalAreaM2, SimulationSummary& outSummary, std::string& outError) const;
};

}  // namespace aepr
