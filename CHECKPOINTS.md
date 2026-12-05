# Couch-Keeper: Checkpoints

> **Start here (people and AI sessions alike):**
> 0. **Learning first:** read [docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md). The owner writes the code; AI teaches, cites sources, and reviews. AI-generated code only with the owner's explicit opt-in.
> 1. Read [CLAUDE.md](CLAUDE.md), then [PLANNING.md](PLANNING.md), then this file.
> 2. Work on the **first unchecked item** in the current milestone.
> 3. When you finish an item, tick it and add `(YYYY-MM-DD, branch, PR #, short SHA)` where relevant.
> 4. Update **Current status** and add a row to the **Session log** before you stop.
>
> This file is the single source of truth for progress. If it disagrees with memory, this file wins.

## Current status

| Field | Value |
|---|---|
| Current milestone | **v0.0.1**: toolchain and skeleton |
| Next action | v0.0.1 reading list, identify the board's USB-serial chip, install the ESP-IDF VS Code extension |
| Blockers | None (v0.0.1–v0.3.0 parts ordered; hello_world/blink need only the board) |
| ESP-IDF version (pinned) | _not installed yet_ |
| Last updated | 2026-12-05 |

---

## Step 0: Planning docs
- [x] Decide detection approach: BLE collar tag + STHS34PF80 IR presence + PIR (ADR 0001) (2026-12-03)
- [x] Decide deterrents: I²S chimes + DRV2605L haptic + PCA9685 servo flag (2026-12-03)
- [x] Write PLANNING.md, CHECKPOINTS.md, CLAUDE.md, README.md, ADRs, hardware docs, parts list (2026-12-03, `docs/planning`)
- [x] Remove MSVC placeholder build artifacts; add `.gitignore` / `.gitattributes` (2026-12-03, `docs/planning`)
- [x] Push `docs/planning` (2026-12-03, commit 1e30003)
- [x] Open the PR on GitHub (2026-12-03, PR #1)
- [x] Add the learning-first AI policy, reading list and journal (ADR 0005) (2026-12-03, `docs/planning`)
- [x] Turn off inline AI code completion in VS Code for this workspace (LEARNING-POLICY §6) (2026-12-05)
- [x] User reviews and **merges** the PR into `main` (2026-12-05, PR #1, merge b47fa7c)
- [ ] Optional: install GitHub CLI (`winget install GitHub.cli`) so future PRs can be opened from the terminal
- [x] Enable branch protection on `main` (require PR; later, require CI) (2026-12-05)
- [x] Create GitHub Milestones v0.0.1 … v1.0.0 and a Project board (2026-12-05)
- [ ] Set the repo About description and topics

## v0.0.1: Toolchain and skeleton
- [ ] 📚 Read the v0.0.1 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [x] Order parts for v0.0.1–v0.3.0 (2026-12-05)
- [ ] Identify the USB-serial chip on the DOIT board (CP2102 vs CH340) and install its driver
- [ ] Install VS Code + ESP-IDF extension; install latest stable ESP-IDF; record the version above
- [ ] Build, flash and monitor `hello_world` (via the extension **and** via `idf.py`)
- [ ] Flash the `blink` example (GPIO 2)
- [ ] Create the project skeleton (`CMakeLists.txt`, `main/app_main.cpp`, `sdkconfig.defaults`), C++23 enabled
- [ ] Add `.clang-format`, `.editorconfig`
- [ ] GitHub Actions: firmware build with a pinned `espressif/esp-idf-ci-action`
- [ ] PR template (with the AI-disclosure, journal and power-budget checkboxes) + issue templates
- [ ] ✍️ Journal entry(s) for v0.0.1 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.0.1`, start `CHANGELOG.md`

## v0.1.0: I²S audio and chimes
- [ ] 📚 Read the v0.1.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Wire the MAX98357A (BCLK 26, LRC 25, DIN 27) and speaker. Until the v0.2.0 rails exist, power it from the DevKit's 5V/VIN pin (USB) at low volume
- [ ] `bus/` component: I²S standard-mode TX channel
- [ ] Melody synth (sine / soft-square + envelope) in `deterrent/audio`, with a software volume cap
- [ ] Chime catalogue (arm, disarm, warning blip, all-clear, Couch-Keeper chime, knob tick, tag alert)
- [ ] `audio_task` fed by a command queue; BOOT button cycles chimes
- [ ] Host unit test for melody synth (sample counts, envelope bounds)
- [ ] ✍️ Journal entry(s) for v0.1.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.1.0`

## v0.2.0: Power rails and debug display
- [ ] 📚 Read the v0.2.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Check whether the DOIT board has a USB-to-VIN diode (see [power.md](docs/hardware/power.md) rule 5)
- [ ] Build the 5 V main rail (Mean Well → DC jack terminal); measure 5.0 V with no load
- [ ] Add the Pololu D24V10F3 3.3 V aux buck + decoupling; measure 3.3 V
- [ ] `bus/` I²C master bus 0 (SDA 21, SCL 22) + I²C scan utility
- [ ] INA260 driver (0x40): bus voltage, current, power; min/max/avg; compare with the multimeter
- [ ] Brown-out detector on; reset reason + brown-out count stored in NVS
- [ ] Set the NHD-3.12 OLED to 4-wire SPI (BS0/BS1), solder the header, wire to VSPI (18/23/13/14/16), power from 3.3 V aux
- [ ] SSD1322 driver: init sequence, 4-bit framebuffer, DMA SPI flush; bitmap font
- [ ] `telemetry/` snapshot + `display_task` (~4 Hz) with the Overview and Power pages
- [ ] Freeze/page button on GPIO 17: short press = freeze with timestamp banner, long press = next page
- [ ] Dim after 30 s; display-off setting for night
- [ ] Fill in measured "typical" currents in [power.md](docs/hardware/power.md)
- [ ] ✍️ Journal entry(s) for v0.2.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.2.0`

## v0.3.0: Haptics and servo
- [ ] 📚 Read the v0.3.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] `bus/` I²C master bus 1 (SDA 32, SCL 33); scan shows 0x40 (PCA9685) and 0x5A (DRV2605L)
- [ ] DRV2605L on 3.3 V aux. Driver (register-level): init, ERM mode, play effect
- [ ] PCA9685 (logic on 3.3 V aux, V+ on 5 V with 1000 µF): 50 Hz, angle → pulse width; flag pop-up + twitch + retract
- [ ] `Deterrent` interface + deterrent manager (warning pulse, sequential deter round, max rounds)
- [ ] Watch the Power page during a full deter round; record peak current; no brown-outs
- [ ] ADR 0006: own drivers vs ESP Component Registry
- [ ] ✍️ Journal entry(s) for v0.3.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.3.0`

## v0.4.0: IR presence
- [ ] 📚 Read the v0.4.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] STHS34PF80 at 0x5A on bus 0
- [ ] STHS34PF80 driver: init, ODR, presence/motion thresholds + hysteresis, read flags
- [ ] PIR on GPIO 35: ISR → queue (the one GPIO sensor)
- [ ] `PresenceSource` interface; IR and PIR sources emit `PresenceEvent`s
- [ ] IR/PIR display page; mount and aim per [couch-layout.md](docs/couch-layout.md); tune thresholds using freeze; mask PIR lens
- [ ] ✍️ Journal entry(s) for v0.4.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.4.0`

## v0.5.0: BLE collar tag
- [ ] 📚 Read the v0.5.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Configure the tag (interval ~500 ms, TX power, note UUID/major/minor) in the vendor app
- [ ] NimBLE observer: passive scan, filter by UUID/major/minor; release Classic BT memory
- [ ] RSSI filter (median 5 → EMA → hysteresis) + absence timeout, with host tests
- [ ] BLE display page; calibration at each position (see [ble-tag.md](docs/hardware/ble-tag.md)); record results
- [ ] ✍️ Journal entry(s) for v0.5.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.5.0`

## v0.6.0: Detection logic and UI
- [ ] 📚 Read the v0.6.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Aggregator with modes FUSION / BLE_ONLY / IR_ONLY / ANY (host tests)
- [ ] Detector FSM: dwell, warning, stand-up/step-away cancel, deter rounds, cooldown, rate limit (host tests)
- [ ] Arm button (GPIO 4) + status LEDs (19, 2); armed state in NVS
- [ ] Warning-delay knob on GPIO 34 (ADC1): detents + hysteresis + tick feedback
- [ ] Detector display page (state, timers, last transitions)
- [ ] Kconfig options for defaults (mode, thresholds, dwell, cooldown, max rounds)
- [ ] Whole-system test at the couch, armed overnight for a week; tune using freeze + display
- [ ] ✍️ Journal entry(s) for v0.6.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.6.0`

## v0.7.0: Broker and MQTT
- [ ] 📚 Read the v0.7.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Raspberry Pi: OS, Docker Compose, Mosquitto (auth), Tailscale; `server/` files in repo (no secrets)
- [ ] Device Wi-Fi station with reconnect/backoff; secrets in git-ignored `sdkconfig.secrets`
- [ ] MQTT: availability + LWT, retained state, events, `telemetry`, `cmd/arm`, `cmd/mode`, `cmd/calibrate`
- [ ] Verify Wi-Fi + BLE coexistence (scan packet rate before vs after Wi-Fi)
- [ ] Network display page
- [ ] **Remove the freeze button**; display auto-rotates pages; arm-button long press = next page
- [ ] ✍️ Journal entry(s) for v0.7.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.7.0`

## v0.8.0: Phone and polish
- [ ] 📚 Read the v0.8.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Android MQTT dashboard: arm toggle, state, event list, telemetry, notifications
- [ ] Remote access via Tailscale tested away from home
- [ ] SNTP time; bedtime auto-arm schedule
- [ ] Event history on the Pi
- [ ] Enclosure v1 (display window, button, LED, knob, speaker, motor against wall, flag slot)
- [ ] ✍️ Journal entry(s) for v0.8.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.8.0`

## v1.0.0: Hardening
- [ ] 📚 Read the v1.0.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Custom partition table (2 OTA slots + LittleFS); OTA update from the Pi
- [ ] Wi-Fi provisioning (no credentials in firmware)
- [ ] MQTT over TLS
- [ ] Watchdog and brown-out review; crash/reset reason reporting over MQTT
- [ ] Final enclosure, wiring diagram, photos, demo video, README polish
- [ ] ✍️ Journal entry(s) for v1.0.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v1.0.0` 🎉

---

## Session log

| Date | Session / model | What was done | Next |
|---|---|---|---|
| 2026-12-03 | Claude Code (Opus 5.5) | Planned the project across several revisions (mats → BLE + IR). Wrote all planning docs; removed build artifacts; pushed `docs/planning` | User opens + merges PR; start v0.0.1 |
| 2026-12-03 | Claude Code (Opus 5.5) | Added the debug OLED (SPI) + freeze/page button, the power architecture (3.3 V aux buck, INA260) and the budget; ADR 0004; renumbered milestones v0.2–v0.8; pushed | Same as above |
| 2026-12-03 | Claude Code (Opus 5.5) | Added the learning-first AI policy (AI as teacher, not author), reading lists per milestone, the journal, AGENTS.md + Copilot instructions, ADR 0005; pushed. AI help: wrote docs only, no project code | Same as above |
| 2026-12-05 | Claude Code (Opus 5.5) | Owner merged PR #1 and finished Step 0 housekeeping (branch protection, milestones, project board, inline AI off, parts ordered). Checkpoints updated. AI help: docs only | v0.0.1 toolchain |
