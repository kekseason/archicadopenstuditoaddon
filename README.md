# ArchicadEnergyPlusRunner

Windows-only Archicad 29 Add-On prototype that extracts zones/spaces, writes an EnergyPlus IDF, executes EnergyPlus, and parses results.

## Repository layout

- `addon/` Add-On and core C++ implementation
- `engine/` Placeholder for local EnergyPlus runtime (`engine/EnergyPlus/energyplus.exe` expected)
- `docs/` Notes and limitations
- `tools/` Standalone smoke test entrypoint

## Build prerequisites

1. Windows 11 + Visual Studio 2022 (MSVC toolchain)
2. CMake 3.21+
3. Archicad 29 API DevKit (set `ARCHICAD_DEVKIT_DIR`)
4. Optional: SQLite3 dev package for full SQL parsing (`-DENABLE_SQLITE=ON`)

## Configure and build

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DARCHICAD_VERSION=29 `
  -DARCHICAD_DEVKIT_DIR="C:/Graphisoft/Archicad29/DevKit" `
  -DBUILD_SMOKE_TEST=ON
cmake --build build --config Release
```

## Tek EXE setup (installer)

Bu repo tek dosya kurulum EXE üretmek için NSIS/CPack desteği içerir:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DARCHICAD_VERSION=29 `
  -DARCHICAD_DEVKIT_DIR="C:/Graphisoft/Archicad29/DevKit" `
  -DBUILD_INSTALLER=ON
cmake --build build --config Release
cpack --config build/CPackConfig.cmake -C Release
```

Üretilen setup dosyası `build/` altında `ArchicadEnergyPlusRunner-<version>-win64.exe` benzeri bir isimde oluşur.

## Install Add-On into Archicad 29

1. Build `ArchicadEnergyPlusAddon`.
2. Copy binary to your Add-Ons folder.
3. In Archicad, use **Options > Add-On Manager** and load the built add-on.
4. Use menu path **Tools > EnergyPlus Runner > Open Palette**.

## EnergyPlus runtime modes

1. **Bundled mode**: place `energyplus.exe` at `engine/EnergyPlus/energyplus.exe` next to working directory.
2. **Configured mode**: set `%APPDATA%/ArchicadEnergyPlusRunner/settings.json` `enginePath` to explicit EnergyPlus executable.

## Smoke test mode

The `aepr_smoke_test` executable can validate IDF generation without Archicad:

```powershell
./build/Release/aepr_smoke_test C:/weather/USA_IL_Chicago-OHare.epw
```

It writes `smoke_out.idf` in the current directory.

## Notes

- Archicad gerçek menü/palette API bağlantıları DevKit sembollerine bağlıdır.
- EnergyPlus çıktılarından SQL metrik okuma `ENABLE_SQLITE=ON` ile aktif olur.
