# Developer Notes

- Keep Add-On interaction points isolated behind `ArchicadApiShim`.
- Core pipeline order in `PaletteController::RunSimulation`:
  1. Extract model
  2. Sanitize geometry
  3. Parse EPW header
  4. Generate IDF
  5. Run EnergyPlus
  6. Parse SQL and show summary
- Artifacts are emitted under `EnergyRuns/<timestamp>/`.
