# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2025-12-31
### Added
- **Auto Mode**: Added intelligent cycle that switches frequency patterns every 30 seconds.
- **Timer0 Logic**: Replaced approximate loop delays with 1ms interrupt-driven timer for high precision.
- **Safety**: Added Emergency Stop functionality and button debouncing.
- **Documentation**: Complete Architecture guide, BOM, and Data Sheet.

### Fixed
- **Timing Drift**: Fixed issue where seconds were running 60% slower than real-time due to incorrect prescaler calculation.
- **Display Flickering**: Implemented "Update Flag" logic to only refresh LCD when data changes, eliminating ghosting.
- **Code Structure**: Refactored spaghetti code with `goto` statements into a clean Finite State Machine.

### Changed
- **Renamed**: Source file from `Vacuum_Therapy_Machine.c` to `starvac.c`.
- **UI**: Improved LCD layout for better readability of "Time Remaining" and "Current Mode".
