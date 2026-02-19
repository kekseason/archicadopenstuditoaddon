#pragma once

#include <string>

namespace aepr {

class EpwFileDialog {
public:
    static bool SelectEpw(std::string& ioLastPath, std::string& outSelectedPath, std::string& outError);
};

}  // namespace aepr
