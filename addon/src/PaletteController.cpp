#include "PaletteController.h"

#include "ArchicadModelExtractor.h"
#include "EnergyPlusRunner.h"
#include "EpwFileDialog.h"
#include "GeometrySanitizer.h"
#include "IdfGenerator.h"
#include "Logger.h"
#include "ResultsParser.h"

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace aepr {

namespace {
std::string TimeStampNow() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &tt);
#else
    local = *std::localtime(&tt);
#endif
    std::ostringstream oss;
    oss << std::put_time(&local, "%Y%m%d_%H%M%S");
    return oss.str();
}
}

void PaletteController::Open() {
    std::string loadError;
    settingsManager.Load(settings, loadError);

    std::cout << "== Archicad EnergyPlus Runner ==\n";
    std::cout << "1) Select EPW\n2) Run Simulation\n";

    std::string epw;
    std::string dialogError;
    if (EpwFileDialog::SelectEpw(settings.lastEpwPath, epw, dialogError)) {
        settings.lastEpwPath = epw;
        std::cout << "Selected EPW: " << epw << '\n';
    } else {
        std::cout << "EPW picker status: " << dialogError << '\n';
    }

    RunSimulation();

    std::string saveError;
    settingsManager.Save(settings, saveError);
}

std::filesystem::path PaletteController::ResolveEnginePath(const Settings& s) const {
    if (!s.enginePath.empty()) return s.enginePath;
    const auto exePath = std::filesystem::current_path() / "engine" / "EnergyPlus" / "energyplus.exe";
    return exePath;
}

bool PaletteController::RunSimulation() {
    if (settings.lastEpwPath.empty()) {
        std::cerr << "No EPW file selected.\n";
        return false;
    }

    const auto runDir = std::filesystem::current_path() / "EnergyRuns" / TimeStampNow();
    Logger logger(runDir / "addon.log");
    logger.Info("Starting simulation run");

    ArchicadModelExtractor extractor;
    EnergyModel model;
    std::string msg;
    if (!extractor.Extract(model, msg)) {
        logger.Error(msg);
        return false;
    }

    GeometrySanitizer sanitizer;
    if (!sanitizer.Sanitize(model, msg)) {
        logger.Error(msg);
        return false;
    }

    IdfGenerator idf;
    EpwSiteInfo site;
    idf.ParseEpwHeader(settings.lastEpwPath, site, msg);

    const auto idfPath = runDir / "in.idf";
    if (!idf.Generate(model, site, idfPath, msg)) {
        logger.Error(msg);
        return false;
    }

    EnergyPlusRunner runner;
    RunContext ctx{ResolveEnginePath(settings), settings.lastEpwPath, idfPath, runDir};
    auto runResult = runner.Run(ctx, logger, cancelRequested, [](const std::string& status) {
        std::cout << status << '\n';
    });

    if (!runResult.success) {
        logger.Error(runResult.message);
        return false;
    }

    double area = 0.0;
    for (const auto& z : model.zones) area += z.floorAreaM2;

    ResultsParser parser;
    SimulationSummary summary;
    if (parser.ParseSql(runResult.sqlPath, area, summary, msg)) {
        PrintSummary(summary);
    } else {
        logger.Warn(msg);
    }

    settings.lastOutputDir = runDir.string();
    logger.Info("Simulation run finished");
    return true;
}

void PaletteController::PrintSummary(const SimulationSummary& summary) const {
    std::cout << "Annual Energy (kWh): " << summary.annualTotalEnergyKWh << '\n';
    std::cout << "EUI (kWh/m2-year): " << summary.euiKWhM2Yr << '\n';
    std::cout << "Peak heating (W): " << summary.peakHeatingW << '\n';
    std::cout << "Peak cooling (W): " << summary.peakCoolingW << '\n';
    if (!summary.note.empty()) {
        std::cout << "Note: " << summary.note << '\n';
    }
}

}  // namespace aepr
