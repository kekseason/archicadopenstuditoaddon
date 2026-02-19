#include "ArchicadApiShim.h"
#include "PaletteController.h"

#include <iostream>

int main() {
    std::string message;
    aepr::ArchicadApiShim::RegisterMenuAndPalette(message);
    std::cout << message << '\n';

    aepr::PaletteController palette;
    palette.Open();
    return 0;
}
