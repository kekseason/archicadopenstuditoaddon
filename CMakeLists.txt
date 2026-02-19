cmake_minimum_required(VERSION 3.21)
project(ArchicadEnergyPlusRunner VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SMOKE_TEST "Build standalone smoke-test executable" ON)
option(ENABLE_SQLITE "Enable SQLite parsing support" OFF)
option(BUILD_INSTALLER "Enable CPack installer generation" ON)

set(ARCHICAD_VERSION "29" CACHE STRING "Target Archicad major version")
set(ARCHICAD_DEVKIT_DIR "" CACHE PATH "Path to Archicad ${ARCHICAD_VERSION} DevKit")

add_library(ArchicadEnergyPlusCore STATIC
    addon/src/Logger.cpp
    addon/src/SettingsManager.cpp
    addon/src/EpwFileDialogWin.cpp
    addon/src/ArchicadModelExtractor.cpp
    addon/src/GeometrySanitizer.cpp
    addon/src/IdfGenerator.cpp
    addon/src/EnergyPlusRunner.cpp
    addon/src/ResultsParser.cpp
    addon/src/ArchicadApiShim.cpp
)

target_include_directories(ArchicadEnergyPlusCore PUBLIC addon/include)
target_compile_definitions(ArchicadEnergyPlusCore PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN)

if(ENABLE_SQLITE)
    find_package(SQLite3 REQUIRED)
    target_link_libraries(ArchicadEnergyPlusCore PUBLIC SQLite::SQLite3)
    target_compile_definitions(ArchicadEnergyPlusCore PUBLIC AEPR_ENABLE_SQLITE=1)
else()
    target_compile_definitions(ArchicadEnergyPlusCore PUBLIC AEPR_ENABLE_SQLITE=0)
endif()

if(MSVC)
    target_compile_options(ArchicadEnergyPlusCore PRIVATE /W4 /permissive-)
else()
    target_compile_options(ArchicadEnergyPlusCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(ArchicadEnergyPlusAddon
    addon/src/AddonMain.cpp
    addon/src/PaletteController.cpp
)
target_link_libraries(ArchicadEnergyPlusAddon PRIVATE ArchicadEnergyPlusCore)

if(ARCHICAD_DEVKIT_DIR)
    target_compile_definitions(ArchicadEnergyPlusAddon PRIVATE AEPR_HAS_ARCHICAD_DEVKIT=1)
    target_include_directories(ArchicadEnergyPlusAddon PRIVATE
        "${ARCHICAD_DEVKIT_DIR}/Support/Modules"
        "${ARCHICAD_DEVKIT_DIR}/Support/Inc"
        "${ARCHICAD_DEVKIT_DIR}/Frameworks"
    )
else()
    target_compile_definitions(ArchicadEnergyPlusAddon PRIVATE AEPR_HAS_ARCHICAD_DEVKIT=0)
endif()

if(BUILD_SMOKE_TEST)
    add_executable(aepr_smoke_test tools/smoke_test_main.cpp)
    target_link_libraries(aepr_smoke_test PRIVATE ArchicadEnergyPlusCore)
endif()

install(TARGETS ArchicadEnergyPlusAddon RUNTIME DESTINATION addon)
install(FILES README.md docs/limitations.md docs/developer_notes.md DESTINATION .)
install(DIRECTORY engine/ DESTINATION engine)

if(BUILD_INSTALLER)
    set(CPACK_PACKAGE_NAME "ArchicadEnergyPlusRunner")
    set(CPACK_PACKAGE_VENDOR "AEPR")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "ArchicadEnergyPlusRunner")
    set(CPACK_PACKAGE_CONTACT "support@example.com")
    if(WIN32)
        set(CPACK_GENERATOR "NSIS")
        set(CPACK_NSIS_DISPLAY_NAME "Archicad EnergyPlus Runner")
        set(CPACK_NSIS_MODIFY_PATH ON)
    endif()
    include(CPack)
endif()
