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
| Current milestone | **v0.1.0**: I²S audio tones |
| Next action | v0.1.0 concept check, then the journal entry and tag; refine the remaining checklist |
| Blockers | None. Parts purchases are tracked in [parts-list.md](docs/hardware/parts-list.md) |
| ESP-IDF version (pinned) | **v6.1.1** (installed with the ESP-IDF Installation Manager to `E:\Repos\esp`) |
| Last updated | 2026-12-15 |

---

## Step 0: Planning (complete)
- [x] Planning documents, ADRs 0001–0008, learning policy, reading list and journal (2026-12-03 to 2026-12-06; PRs #1–#3 and `docs/minimal-hardware`)
- [x] Repository set-up: branch protection, milestones, project board, About description; inline AI completion off (2026-12-05 to 2026-12-06)
- [x] Hardware settled on the minimal set (ADR 0007) with an ESP-NOW remote milestone (ADR 0008); purchases tracked in [parts-list.md](docs/hardware/parts-list.md)

## v0.0.1: Toolchain and skeleton (complete, tagged 2026-12-07)
- [x] Read the v0.0.1 list in [resources.md](docs/learning/resources.md) and explain the key concepts back: 12-question check done; gaps on components, `sdkconfig` vs `sdkconfig.defaults` and the config flow were reviewed (2026-12-07)
- Parts are bought **per milestone**: each milestone below starts with a **Buy** item. Nothing is needed for v0.0.1 beyond the DevKit
- [x] Identify the USB-serial chip on the DOIT board (CP2102 vs CH340) and install its driver: **CP2102**; chip is ESP32-D0WD-V3, silicon rev v3.1, **4 MB flash** (`esptool flash-id`; hello_world's "2MB" is only the config default) (2026-12-06)
- [x] Install VS Code + ESP-IDF extension; install latest stable ESP-IDF; record the version above: v6.1.1 (2026-12-06)
- [x] Build, flash and monitor `hello_world` (via the extension **and** via `idf.py`) (2026-12-06)
- [x] Flash the `blink` example (GPIO 2), GPIO changed through menuconfig (2026-12-06)
- [x] Create the project skeleton (`CMakeLists.txt`, `main/couch_keeper_main.cpp`, `sdkconfig.defaults` with 4 MB flash), C++23 pinned project-wide; `sdkconfig` git-ignored (2026-12-07, PR #10, 6a68c2b)
- [x] Add `.clang-format`, `.editorconfig` (4 spaces, 120 columns, close to ESP-IDF's style) (2026-12-07)
- Deferred: GitHub Actions firmware build. The owner decided CI isn't worth it while this is a one-person project (2026-12-07); moved to v1.0.0
- [x] Journal entry for v0.0.1 in [journal.md](docs/learning/journal.md) (2026-12-07)
- [x] Tag `v0.0.1` and GitHub Release, start `CHANGELOG.md` (2026-12-07, 6a68c2b)

## v0.1.0: I²S audio tones
- [x] **Buy for v0.1.0** (≈ $67, ordered 2026-12-06): YIHUA 926 III soldering kit, Chip Quik CQ4LF flux pen, MAX98357A amp (2 pcs), CQRobot speakers. Use the kit's solder first; the Chip Quik SAC305 spool is optional. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.1.0 list in [resources.md](docs/learning/resources.md) and answer its concept check
- [x] Parts arrived; mark them in [parts-list.md](docs/hardware/parts-list.md) (2026-12-10)
- [x] Solder the header pins on the MAX98357A (first soldering) (2026-12-10)
- [x] Check whether the amp board has an SD_MODE pull-up (look for a resistor between SD and VIN, or measure the SD pin voltage with the amp powered; see the bring-up notes in [deterrents.md](docs/hardware/deterrents.md))
- [x] Wire the MAX98357A (BCLK 26, LRC 25, DIN 27) and speaker. Until the v0.2.0 rails exist, power it from the DevKit's 5V/VIN pin (USB) at low volume (2026-12-14, first sound played)
- [x] `bus/` component: I²S standard-mode TX channel: 16 kHz, 16-bit mono, Philips; plays a 1000 Hz tone for 2 s and a 500 Hz tone for 5 s, then disables the channel (2026-12-15, `feature/i2c-audio`, b359506 and 5b87a87; PR to come)
- ~~Melody synth (sine / soft-square + envelope) in `deterrent/audio`~~ **Dropped (2026-12-15):** the two pure tones are enough. The software volume cap is the tone amplitude (1000 of 32767)
- ~~Chime catalogue (arm, disarm, warning blip, all-clear, Couch-Keeper chime, knob tick, tag alert)~~ **Dropped for now (2026-12-15):** use the two tones; the catalogue in [sound-design.md](docs/sound-design.md) stays as an optional later idea
- [x] Command queue created in `app_main` (length 10, error logged on failure) (2026-12-19). The `audio_task` that receives from it moves to v0.2.0 with the first real button; no BOOT-button test
- ~~Host unit test for melody synth (sample counts, envelope bounds)~~ **Dropped (2026-12-15):** no synth to test; host unit tests start with later parsers and filters
- [ ] Journal entry for v0.1.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.1.0`

**Optional later (not needed for v0.1.0):**
- Fade in and fade out (~10 ms attack, ~30 ms release). Welfare rule 2 in [sound-design.md](docs/sound-design.md) requires it before the device is used on the dog, unless that rule is changed
- Embedded raw PCM clip (16 kHz, 16-bit mono) for a jingle, using `EMBED_FILES` (see the ESP-IDF `i2s_es8311` example)
- More sounds from the catalogue in [sound-design.md](docs/sound-design.md)

## v0.2.0: Power rails and debug display
- [ ] **Buy for v0.2.0** (≈ $72 + wire): Mean Well GST25A05-P1J, StarTech C13 cord, DC jack adapters, AMS1117-3.3 modules, INA219 (2 pcs), SH1122 OLED, 16 mm button pack (freeze button now; arm and remote buttons later), 22 AWG hookup wire if you have none. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.2.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Check whether the DOIT board has a USB-to-VIN diode (see "USB vs. external 5 V" in [power.md](docs/hardware/power.md))
- [ ] Build the 5 V main rail (Mean Well → DC jack terminal); measure 5.0 V with no load
- [ ] Add the AMS1117-3.3 aux regulator + decoupling; measure 3.3 V
- [ ] `bus/` I²C master bus 0 (SDA 21, SCL 22) + I²C scan utility
- [ ] INA219 driver (0x40): confirm the 0.1 Ω shunt, program the calibration register; bus voltage, current, power; min/max/avg; compare with the multimeter
- [ ] Brown-out detector on; reset reason + brown-out count stored in NVS
- [ ] Confirm the SH1122 module is in 4-wire SPI mode, wire to VSPI (SCLK 18, MOSI 23, CS 5, D/C 14, RST 13), power from 3.3 V aux
- [ ] SH1122 driver: init sequence, 4-bit framebuffer, DMA SPI flush; bitmap font
- [ ] `telemetry/` snapshot + `display_task` (~4 Hz) with the Overview and Power pages
- [ ] Freeze/page button on GPIO 39 (input-only, external 10 kΩ pull-up): short press = freeze with timestamp banner, long press = next page
- [ ] `audio_task` fed by the command queue (moved from v0.1.0): it waits on the queue and plays the requested tone; test it with the freeze/page button
- [ ] Serial console commands `freeze` and `page` (ESP-IDF console component)
- [ ] Dim after 30 s; display-off setting for night
- [ ] Fill in measured "typical" currents in [power.md](docs/hardware/power.md)
- [ ] Journal entry for v0.2.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.2.0`

## v0.3.0: Haptics
- [ ] **Buy for v0.3.0** (≈ $19): DRV2605L breakout, DIYables 1030 coin motors. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.3.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] DRV2605L on I²C bus 0; scan shows 0x40 (INA219) and 0x5A (DRV2605L)
- [ ] DRV2605L on 3.3 V aux. Driver (register-level): init, ERM mode, play effect
- [ ] `Deterrent` interface + deterrent manager (warning pulse, sequential deter round, max rounds)
- [ ] Watch the Power page during a full deter round; record peak current; no brown-outs
- [ ] ADR 0009: own drivers vs ESP Component Registry
- [ ] Journal entry for v0.3.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.3.0`

## v0.4.0: mmWave radar
- [ ] **Buy for v0.4.0** (≈ $14 + bracket): HLK-LD2450 radar (check its connector/cable on the listing), plus a small bracket for calibration. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.4.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] View the LD2450 with Hi-Link's phone app over its Bluetooth; understand its X/Y coordinate system; sketch rough zones
- [ ] LD2450 on 5 V (+100 µF), UART2 (RX 16 ← radar TX, TX 17 → radar RX), 256000 8N1 with the UART event queue; capture raw bytes
- [ ] LD2450 frame parser (header, 3 target records, footer, sign-magnitude X/Y, speed; resync on garbage) with host tests on captured frames
- [ ] LD2450 zone-filter command (config mode → set 3 zones → exit) and read-back
- [ ] Firmware couch polygons (point-in-polygon, ray casting) + ~3 s hold time + **zone latch** (released on seen exit / tag away / timeout), with host tests
- [ ] `PresenceSource` interface; `ZoneRadarSource` emits `PresenceEvent`s
- [ ] Radar display page (targets, top-down plot, latch state, frame rate, parse errors)
- [ ] Still test: someone sits still 5 minutes and the latch holds (dog test follows in calibration). If it fails, decide on the C4001 fallback
- [ ] Mount facing the couch per [couch-layout.md](docs/couch-layout.md); fill the calibration table in [mmwave-radar.md](docs/hardware/mmwave-radar.md) (dog, person, dog lying still, fan on)
- [ ] Update the measured LD2450 current in [power.md](docs/hardware/power.md)
- [ ] Journal entry for v0.4.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.4.0`

## v0.5.0: BLE collar tag
- [ ] **Buy for v0.5.0** (≈ $22): Blue Charm BC04P beacon. Spare CR2477 cells only if it doesn't ship with one. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.5.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Configure the tag (interval ~500 ms, TX power, note UUID/major/minor) in the vendor app
- [ ] NimBLE observer: passive scan, filter by UUID/major/minor; release Classic BT memory
- [ ] RSSI filter (median 5 → EMA → hysteresis) + absence timeout, with host tests
- [ ] BLE display page; calibration at each position (see [ble-tag.md](docs/hardware/ble-tag.md)); record results
- [ ] Journal entry for v0.5.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.5.0`

## v0.6.0: Detection logic and UI
- [ ] **Buy for v0.6.0** (≈ $18): TWTADE B10K potentiometers, LED assortment (skip if you already have LEDs). Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.6.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Aggregator with modes FUSION / BLE_ONLY / RADAR_ONLY / ANY (host tests)
- [ ] `command/` queue: arm/disarm, freeze, page from button and serial console (ready for the remote and MQTT)
- [ ] Detector FSM: dwell, warning, stand-up/step-away cancel, deter rounds, cooldown, rate limit (host tests)
- [ ] Arm button (GPIO 4) + status LEDs (19, 2); armed state in NVS
- [ ] Warning-delay knob on GPIO 34 (ADC1): detents + hysteresis + tick feedback
- [ ] Detector display page (state, timers, last transitions)
- [ ] Kconfig options for defaults (mode, thresholds, dwell, cooldown, max rounds)
- [ ] Whole-system test at the couch, armed overnight for a week; tune using freeze + display
- [ ] Journal entry for v0.6.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.6.0`

## v0.7.0: ESP-NOW remote
- [ ] **Buy for v0.7.0** (≈ $0–15): USB power bank + micro-USB cable, only if you don't own one. Buttons come from the v0.2.0 pack. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.7.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Remote hardware: spare DevKit + 3 buttons (arm, freeze, page) + onboard LED, powered from a USB power bank
- [ ] Message format `{version, seq, command}` shared by both apps; host test for encode/decode
- [ ] `remote/` app: ESP-NOW init, peer = Couch-Keeper MAC, encryption (PMK/LMK), send with ack + retries, LED shows success/failure
- [ ] Couch-Keeper `espnow_link/`: accept only the paired remote, reject repeated seq, push to the command queue
- [ ] Remote status on the display (last command, seq, rejected count)
- [ ] Range test across the room and through the couch; note results
- [ ] **Remove the freeze button**
- [ ] CI builds both apps
- [ ] Journal entry for v0.7.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.7.0`

## v0.8.0: Broker and MQTT
- [ ] Decide the broker host (Pi 4 or other); order it
- [ ] Read the v0.8.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Raspberry Pi: OS, Docker Compose, Mosquitto (auth), Tailscale; `server/` files in repo (no secrets)
- [ ] Device Wi-Fi station with reconnect/backoff; secrets in git-ignored `sdkconfig.secrets`
- [ ] MQTT: availability + LWT, retained state, events, `telemetry`, `cmd/arm`, `cmd/mode`, `cmd/calibrate`
- [ ] Verify Wi-Fi + BLE coexistence (scan packet rate before vs after Wi-Fi)
- [ ] ESP-NOW remote still works once Wi-Fi is up (same channel as the router)
- [ ] Network display page
- [ ] MQTT commands go through the same command queue
- [ ] Journal entry for v0.8.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.8.0`

## v0.9.0: Phone and polish
- [ ] **Buy for v0.9.0** (≈ $22): LMioEtool IP65 project box, M2/M3 screws and standoffs, optional cable gland. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Read the v0.9.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Android MQTT dashboard: arm toggle, state, event list, telemetry, notifications
- [ ] Remote access via Tailscale tested away from home
- [ ] SNTP time; bedtime auto-arm schedule
- [ ] Event history on the Pi
- [ ] Enclosure v1 (display window, radar window, button, LED, knob, speaker, motor against wall)
- [ ] Journal entry for v0.9.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v0.9.0`

## v1.0.0: Hardening
- [ ] Read the v1.0.0 list in [resources.md](docs/learning/resources.md) and explain the key concepts back
- [ ] Custom partition table (2 OTA slots + LittleFS); OTA update from the Pi
- [ ] Wi-Fi provisioning (no credentials in firmware)
- [ ] MQTT over TLS
- [ ] Watchdog and brown-out review; crash/reset reason reporting over MQTT
- [ ] Final enclosure, wiring diagram, photos, demo video, README polish
- [ ] GitHub Actions: firmware build with a pinned `espressif/esp-idf-ci-action` (deferred from v0.0.1)
- [ ] Journal entry for v1.0.0 in [journal.md](docs/learning/journal.md)
- [ ] Tag `v1.0.0`

---

## Session log

| Date | Session / model | What was done | Next |
|---|---|---|---|
| 2026-12-03 – 12-06 | Claude Code (Opus 5.5) | Planning phase: wrote all planning docs, ADRs 0001–0008 and the learning policy; moved detection from IR/PIR to mmWave and then to the minimal hardware set; built the parts checklist from the owner's Amazon cart; cleaned up the docs and README. AI help: docs only, no project code | Owner orders parts; start v0.0.1 |
| 2026-12-06 | Claude Code (Opus 5.5) | v0.0.1 toolchain: ESP-IDF v6.1.1 installed, CP2102 identified, hello_world and blink run on the board; Kconfig/menuconfig, build flow (CMake → Ninja → esptool) and VS Code flash method explained. AI help: explanations and doc pointers only, no project code | Owner writes the project skeleton |
| 2026-12-07 | Claude Code (Opus 5.5) | v0.0.1 concept check reviewed; skeleton finished (C++23 pin, `sdkconfig.defaults`, `sdkconfig` ignored); `.clang-format` and `.editorconfig`; CI deferred to v1.0.0; journal entries and CHANGELOG started. AI help: explanations, review, and opted-in config (C++23 line, `.clang-format`, `.editorconfig`, `.gitignore` line) | Merge the skeleton PR, PR/issue templates, tag v0.0.1 |
| 2026-12-10 – 12-15 | Claude Code (Opus 5.5) | v0.1.0 bring-up: amp soldered and wired; `bus/` component (CMake, namespace, includes) built; I²S TX channel plays a 1000 Hz 2 s and a 500 Hz 5 s tone, then disables. Decided: pure tones only, melody synth, chime catalogue and synth unit test dropped; fades and PCM clips optional. AI help: explanations, doc pointers and reviews; opted-in AI wave-table values (1000 Hz, 500 Hz, 80 Hz test) | v0.1.0 concept check, journal, tag |
