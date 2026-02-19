#include "ArchicadModelExtractor.h"
#include "GeometrySanitizer.h"
#include "IdfGenerator.h"

#include <filesystem>
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: aepr_smoke_test <path-to-epw>\n";
        return 1;
    }

    aepr::ArchicadModelExtractor extractor;
    aepr::EnergyModel model;
    std::string msg;
    if (!extractor.Extract(model, msg)) {
        std::cerr << msg << '\n';
        return 2;
    }

    aepr::GeometrySanitizer sanitizer;
    if (!sanitizer.Sanitize(model, msg)) {
        std::cerr << msg << '\n';
        return 3;
    }

    aepr::IdfGenerator gen;
    aepr::EpwSiteInfo site;
    gen.ParseEpwHeader(argv[1], site, msg);
    const auto out = std::filesystem::current_path() / "smoke_out.idf";
    if (!gen.Generate(model, site, out, msg)) {
        std::cerr << msg << '\n';
        return 4;
    }

    std::cout << "Generated: " << out.string() << '\n';
    return 0;
}
