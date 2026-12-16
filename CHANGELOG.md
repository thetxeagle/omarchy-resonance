# Changelog

## [Unreleased]

## [1.1.1] - 2026-12-15

### Fixed

- Verify the local renderer directory, ownership, permissions and build receipt before replacement, launch or removal. Leave unrecognized files intact.
- Fall back to the system saver when the shell status query times out. After upgrading, run `./setup build` and repeat `./setup default` if previously enabled.

## [1.1.0] - 2026-12-15

### Added

- Synchronized overlays on all active displays, including mixed resolutions, orientations and scales.
- Live display addition and removal, with one dismissal for the entire session.

### Changed

- Preview and idle launches support multiple outputs. Rebuild and rerun `./setup default` to upgrade an existing 1.0.0 default launcher.

## [1.0.0] - 2026-12-15

### Added

- Single-display Qt 6 screensaver with emerald facets, drifting filaments and intermittent lightning.
- Quickshell status and preview commands, a local build and an optional default launcher with stock fallback and restore.
