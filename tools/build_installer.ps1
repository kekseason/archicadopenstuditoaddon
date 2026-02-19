param(
    [string]$DevKitDir = "C:/Graphisoft/Archicad29/DevKit",
    [string]$Config = "Release"
)

cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DARCHICAD_VERSION=29 `
  -DARCHICAD_DEVKIT_DIR="$DevKitDir" `
  -DBUILD_INSTALLER=ON
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build build --config $Config
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cpack --config build/CPackConfig.cmake -C $Config
exit $LASTEXITCODE
