#include "EpwFileDialog.h"

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#endif

namespace aepr {

bool EpwFileDialog::SelectEpw(std::string& ioLastPath, std::string& outSelectedPath, std::string& outError) {
#ifdef _WIN32
    char fileBuffer[MAX_PATH] = {0};
    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = fileBuffer;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "EnergyPlus Weather (*.epw)\0*.epw\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    ofn.lpstrInitialDir = ioLastPath.empty() ? nullptr : ioLastPath.c_str();

    if (!GetOpenFileNameA(&ofn)) {
        outError = "EPW selection canceled or failed.";
        return false;
    }

    outSelectedPath = fileBuffer;
    ioLastPath = outSelectedPath;
    return true;
#else
    outError = "EPW file picker is only supported on Windows.";
    return false;
#endif
}

}  // namespace aepr
