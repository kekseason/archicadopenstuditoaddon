#include "EnergyPlusRunner.h"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

namespace aepr {

namespace {
std::string BuildCommand(const RunContext& context, const std::filesystem::path& stdoutLog, const std::filesystem::path& stderrLog) {
    return '"' + context.engineExePath.string() + '"' +
           " -w \"" + context.epwPath.string() + "\" -d \"" + context.runDirectory.string() + "\" \"" + context.idfPath.string() +
           "\" 1>\"" + stdoutLog.string() + "\" 2>\"" + stderrLog.string() + "\"";
}
}

RunResult EnergyPlusRunner::Run(const RunContext& context, Logger& logger, std::atomic<bool>& cancelRequested, ProgressCb cb) const {
    RunResult result;
    result.errPath = context.runDirectory / "eplusout.err";
    result.sqlPath = context.runDirectory / "eplusout.sql";
    result.htmlPath = context.runDirectory / "eplustbl.htm";

    std::filesystem::create_directories(context.runDirectory);
    const auto stdoutLog = context.runDirectory / "energyplus_stdout.log";
    const auto stderrLog = context.runDirectory / "energyplus_stderr.log";

    if (!std::filesystem::exists(context.engineExePath)) {
        result.message = "EnergyPlus executable not found: " + context.engineExePath.string();
        logger.Error(result.message);
        return result;
    }

    if (cancelRequested.load()) {
        result.message = "Simulation canceled before launch.";
        return result;
    }

    cb("Launching EnergyPlus...");
    const std::string command = BuildCommand(context, stdoutLog, stderrLog);
    logger.Info("Executing: " + command);

#ifdef _WIN32
    STARTUPINFOA si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof(si);
    std::string cmdLine = "cmd /C " + command;

    if (!CreateProcessA(nullptr, cmdLine.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        result.message = "CreateProcess failed for EnergyPlus.";
        logger.Error(result.message);
        return result;
    }

    auto lastProgress = std::chrono::steady_clock::now();
    while (true) {
        if (cancelRequested.load()) {
            TerminateProcess(pi.hProcess, 1);
            result.message = "Simulation canceled by user.";
            result.exitCode = 1;
            result.success = false;
            break;
        }

        DWORD waitCode = WaitForSingleObject(pi.hProcess, 500);
        if (waitCode == WAIT_TIMEOUT) {
            const auto now = std::chrono::steady_clock::now();
            if (now - lastProgress > std::chrono::seconds(2)) {
                cb("EnergyPlus running...");
                lastProgress = now;
            }
            continue;
        }

        DWORD exitCode = 1;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        result.exitCode = static_cast<int>(exitCode);
        result.success = (exitCode == 0) && std::filesystem::exists(result.sqlPath);
        result.message = result.success ? "EnergyPlus run completed." : "EnergyPlus run failed.";
        break;
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
#else
    const int rc = std::system(command.c_str());
    result.exitCode = rc;
    result.success = (rc == 0) && std::filesystem::exists(result.sqlPath);
    result.message = result.success ? "EnergyPlus run completed." : "EnergyPlus run failed.";
#endif

    cb(result.message);
    logger.Info(result.message);
    return result;
}

}  // namespace aepr
