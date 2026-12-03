# Couch-Keeper: Checkpoints

> **Start here (people and AI sessions alike):**
> 1. Read [CLAUDE.md](CLAUDE.md), then [PLANNING.md](PLANNING.md), then this file.
> 2. Work on the **first unchecked item** in the current milestone.
> 3. When you finish an item, tick it and add `(YYYY-MM-DD, branch, PR #, short SHA)` where relevant.
> 4. Update **Current status** and add a row to the **Session log** before you stop.
>
> This file is the single source of truth for progress. If it disagrees with memory, this file wins.

## Current status

| Field | Value |
|---|---|
| Current milestone | **Step 0**: planning docs |
| Next action | Open and merge the `docs/planning` PR on GitHub, then start **v0.0.1** (install ESP-IDF) |
| Blockers | None. Order the v0.0.1–v0.2.0 parts from [parts-list.md](docs/hardware/parts-list.md) |
| ESP-IDF version (pinned) | _not installed yet_ |
| Last updated | 2026-12-03 |

---

## Step 0: Planning docs
- [x] Decide detection approach: BLE collar tag + STHS34PF80 IR presence + PIR (ADR 0001) (2026-12-03)
- [x] Decide deterrents: I²S chimes + DRV2605L haptic + PCA9685 servo flag (2026-12-03)
- [x] Write PLANNING.md, CHECKPOINTS.md, CLAUDE.md, README.md, ADRs, hardware docs, parts list (2026-12-03, `docs/planning`)
- [x] Remove MSVC placeholder build artifacts; add `.gitignore` / `.gitattributes` (2026-12-03, `docs/planning`)
- [x] Push `docs/planning` (2026-12-03, commit 1e30003)
- [ ] Open the PR on GitHub (`gh` CLI not installed; use https://github.com/bbowman44/Couch-Keeper/pull/new/docs/planning)
- [ ] User reviews and **merges** the PR into `main`
- [ ] Optional: install GitHub CLI (`winget install GitHub.cli`) so future PRs can be opened from the terminal
- [ ] Enable branch protection on `main` (require PR; later, require CI)
- [ ] Create GitHub Milestones v0.0.1 … v1.0.0 and a Project board

## v0.0.1: Toolchain and skeleton
- [ ] Order parts for v0.0.1–v0.2.0
- [ ] Identify the USB-serial chip on the DOIT board (CP2102 vs CH340) and install its driver
- [ ] Install VS Code + ESP-IDF extension; install latest stable ESP-IDF; record the version above
- [ ] Build, flash and monitor `hello_world` (via the extension **and** via `idf.py`)
- [ ] Flash the `blink` example (GPIO 2)
- [ ] Create the project skeleton (`CMakeLists.txt`, `main/app_main.cpp`, `sdkconfig.defaults`), C++23 enabled
- [ ] Add `.clang-format`, `.editorconfig`
- [ ] GitHub Actions: firmware build with a pinned `espressif/esp-idf-ci-action`
- [ ] PR template + issue templates
- [ ] Tag `v0.0.1`, start `CHANGELOG.md`

## v0.1.0: I²S audio and chimes
- [ ] Wire the MAX98357A (BCLK 26, LRC 25, DIN 27, VIN 5 V) and speaker
- [ ] `bus/` component: I²S standard-mode TX channel
- [ ] Melody synth (sine / soft-square + envelope) in `deterrent/audio`, with a software volume cap
- [ ] Chime catalogue (arm, disarm, warning blip, all-clear, Couch-Keeper chime, knob tick, tag alert)
- [ ] `audio_task` fed by a command queue; BOOT button cycles chimes
- [ ] Host unit test for melody synth (sample counts, envelope bounds)
- [ ] Tag `v0.1.0`

## v0.2.0: Haptics, servo, power
- [ ] Build the 5 V rail (Mean Well supply → DC jack terminal → 1000 µF cap), common ground
- [ ] `bus/` I²C master bus 1 (SDA 32, SCL 33); I²C scan utility logs 0x40 and 0x5A
- [ ] DRV2605L driver (register-level): init, ERM mode, play effect
- [ ] PCA9685 driver: 50 Hz, servo angle → pulse width; flag pop-up + twitch + retract
- [ ] `Deterrent` interface + deterrent manager (warning pulse, deter round, max rounds)
- [ ] ADR 0004: own drivers vs ESP Component Registry
- [ ] Tag `v0.2.0`

## v0.3.0: IR presence
- [ ] I²C bus 0 (SDA 21, SCL 22); STHS34PF80 at 0x5A
- [ ] STHS34PF80 driver: init, ODR, presence/motion thresholds + hysteresis, read flags
- [ ] PIR on GPIO 35: ISR → queue (the one GPIO sensor)
- [ ] `PresenceSource` interface; IR and PIR sources emit `PresenceEvent`s
- [ ] Mount and aim per [couch-layout.md](docs/couch-layout.md); log raw data; tune thresholds; mask PIR lens
- [ ] Tag `v0.3.0`

## v0.4.0: BLE collar tag
- [ ] Configure the tag (interval ~500 ms, TX power, note UUID/major/minor) in the vendor app
- [ ] NimBLE observer: passive scan, filter by UUID/major/minor; release Classic BT memory
- [ ] RSSI filter (median 5 → EMA → hysteresis) + absence timeout, with host tests
- [ ] Calibration mode: log RSSI at each position (see [ble-tag.md](docs/hardware/ble-tag.md)); record results
- [ ] Tag `v0.4.0`

## v0.5.0: Detection logic and UI
- [ ] Aggregator with modes FUSION / BLE_ONLY / IR_ONLY / ANY (host tests)
- [ ] Detector FSM: dwell, warning, stand-up/step-away cancel, deter rounds, cooldown, rate limit (host tests)
- [ ] Arm button (GPIO 4) + status LEDs (19, 2); armed state in NVS
- [ ] Warning-delay knob on GPIO 34 (ADC1): detents + hysteresis + tick feedback
- [ ] Kconfig options for defaults (mode, thresholds, dwell, cooldown, max rounds)
- [ ] Whole-system test at the couch, armed overnight for a week; tune
- [ ] Tag `v0.5.0`

## v0.6.0: Broker and MQTT
- [ ] Raspberry Pi: OS, Docker Compose, Mosquitto (auth), Tailscale; `server/` files in repo (no secrets)
- [ ] Device Wi-Fi station with reconnect/backoff; secrets in git-ignored `sdkconfig.secrets`
- [ ] MQTT: availability + LWT, retained state, events, `cmd/arm`, `cmd/mode`, `cmd/calibrate`
- [ ] Verify Wi-Fi + BLE coexistence (scan packet rate before vs after Wi-Fi)
- [ ] Tag `v0.6.0`

## v0.7.0: Phone and polish
- [ ] Android MQTT dashboard: arm toggle, state, event list, notifications
- [ ] Remote access via Tailscale tested away from home
- [ ] SNTP time; bedtime auto-arm schedule
- [ ] Event history on the Pi
- [ ] Enclosure v1 (button, LED, knob, speaker, motor against wall, flag slot)
- [ ] Tag `v0.7.0`

## v1.0.0: Hardening
- [ ] Custom partition table (2 OTA slots + LittleFS); OTA update from the Pi
- [ ] Wi-Fi provisioning (no credentials in firmware)
- [ ] MQTT over TLS
- [ ] Watchdog and brown-out review; crash/reset reason reporting over MQTT
- [ ] Final enclosure, wiring diagram, photos, demo video, README polish
- [ ] Tag `v1.0.0` 🎉

---

## Session log

| Date | Session / model | What was done | Next |
|---|---|---|---|
| 2026-12-03 | Claude Code (Opus 5.5) | Planned the project across several revisions (mats → BLE + IR). Wrote all planning docs; removed build artifacts; pushed `docs/planning` | User opens + merges PR; start v0.0.1 |
