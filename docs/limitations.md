# Current Limitations

1. `ArchicadApiShim` still provides fallback behavior for environments where Archicad runtime/DevKit integration points are unavailable.
2. Palette UI in this repository is a lightweight skeleton; production-grade Archicad palette controls/resources still need final binding and resource IDs from DevKit.
3. SQLite queries are implemented for common tables, but EnergyPlus schema variants may require query tuning depending on version/report settings.
4. Process cancellation works for local process termination, but long-running external child tools launched by EnergyPlus may need extra cleanup rules.
5. Geometry sanitization is intentionally conservative and does not yet triangulate complex concave polygons.
