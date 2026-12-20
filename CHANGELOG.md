# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
[Semantic Versioning](https://semver.org/). Each roadmap milestone in
[PLANNING.md](PLANNING.md) is one release.

## [0.1.0] - 2026-12-20

### Added
- `bus` component with an I²S standard-mode TX channel for the MAX98357A amp
  (16 kHz, 16-bit mono, Philips; BCLK 26, LRC 25, DIN 27).
- Two pure tones: 1000 Hz for 2 s and 500 Hz for 5 s, played from a FreeRTOS task
  that disables the channel and deletes itself when done.
- Command queue created in `app_main`, with an error log if creation fails.

### Changed
- The plan is simplified: v0.6.0 is the finished product; the ESP-NOW remote, MQTT,
  phone and hardening extras are optional. No concept checks; one journal entry per milestone.
- The parts list drops the INA219 (kept as an optional diagnostic), the potentiometer and the LEDs.

### Removed
- Melody synth, chime catalogue and synth unit test from the plan (pure tones are enough).

## [0.0.1] - 2026-12-07

### Added
- ESP-IDF project skeleton: top-level `CMakeLists.txt`, `main` component and
  `couch_keeper_main.cpp` with `app_main`, built with ESP-IDF v6.1.1.
- C++23 pinned for every component (ESP-IDF v6.1 defaults to C++26).
- `sdkconfig.defaults` with the board's 4 MB flash size.
- `.clang-format` and `.editorconfig` (4-space indent, 120 columns, close to ESP-IDF's style).
- Planning and learning docs: PLANNING, CHECKPOINTS, ADRs 0001–0008, learning policy,
  hardware docs, parts list (bought per milestone), reading list and journal.

### Changed
- Generated `sdkconfig` is no longer tracked; `sdkconfig.defaults` holds the project's choices.
- The whole `.vscode/` folder is git-ignored (machine-specific ESP-IDF paths).

### Deferred
- GitHub Actions firmware build, moved to v1.0.0.
