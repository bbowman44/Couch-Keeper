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
| Next action | v0.1.0 journal entry and tag, then start v0.2.0 (power rail, buttons, OLED) |
| Blockers | None. Parts purchases are tracked in [parts-list.md](docs/hardware/parts-list.md) |
| ESP-IDF version (pinned) | **v6.1.1** (installed with the ESP-IDF Installation Manager to `E:\Repos\esp`) |
| Last updated | 2026-12-20 |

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
- [x] **Buy for v0.1.0** (≈ $67, ordered 2026-12-06): YIHUA 926 III soldering kit, Chip Quik CQ4LF flux pen, MAX98357A amp (2 pcs), CQRobot speakers. Mark them ordered/arrived in [parts-list.md](docs/hardware/parts-list.md)
- [x] Parts arrived; mark them in [parts-list.md](docs/hardware/parts-list.md) (2026-12-10)
- [x] Solder the header pins on the MAX98357A (first soldering) (2026-12-10)
- [x] Check whether the amp board has an SD_MODE pull-up (look for a resistor between SD and VIN, or measure the SD pin voltage with the amp powered; see the bring-up notes in [deterrents.md](docs/hardware/deterrents.md))
- [x] Wire the MAX98357A (BCLK 26, LRC 25, DIN 27) and speaker, powered from the DevKit's 5V/VIN pin (USB) until the v0.2.0 rail exists (2026-12-14, first sound played)
- [x] `bus/` component: I²S standard-mode TX channel: 16 kHz, 16-bit mono, Philips; plays a 1000 Hz tone for 2 s and a 500 Hz tone for 5 s, then disables the channel (2026-12-15, `feature/i2c-audio`, PR #15, 2137deb)
- [x] Command queue created in `app_main` (length 10, error logged on failure) (2026-12-19, PR #15, 2137deb)
- [ ] Journal entry for v0.1.0 (Claude writes the summary)
- [ ] Tag `v0.1.0`

## v0.2.0: Power rail, buttons and display
- [ ] **Buy for v0.2.0** (≈ $65 + wire): Mean Well GST25A05-P1J, StarTech C13 cord, DC jack adapters, AMS1117-3.3 modules, SH1122 OLED, 16 mm button pack, 22 AWG hookup wire. Mark them in [parts-list.md](docs/hardware/parts-list.md)
- [ ] 5 V rail: Mean Well → DC jack terminal adapter → breadboard; measure 5.0 V with the multimeter. Then the AMS1117-3.3 aux rail; measure 3.3 V. Check the DevKit's USB-to-VIN diode first, so USB and the rail can't fight (see "USB vs. external 5 V" in [power.md](docs/hardware/power.md))
- [ ] SH1122 OLED on SPI (SCLK 18, MOSI 23, CS 5, D/C 14, RST 13), 3.3 V aux: driver and a data readout. It shows the tone data first; BLE data and what the code is doing are added as those parts arrive
- [ ] Freeze button (GPIO 39, external 10 kΩ pull-up): press to freeze the display, press again to unfreeze
- [ ] Arm button (GPIO 4, internal pull-up): press to arm, press again to disarm; the OLED shows ARMED or DISARMED
- [ ] Button presses go onto the command queue; tasks receive from it and act on the current state (for example, the `audio_task` plays a tone)
- [ ] Journal entry for v0.2.0 (Claude writes the summary)
- [ ] Tag `v0.2.0`

## v0.3.0: Haptics
- [ ] **Buy for v0.3.0** (≈ $19): DRV2605L breakout, DIYables 1030 coin motors. Mark them in [parts-list.md](docs/hardware/parts-list.md)
- [ ] DRV2605L on I²C (SDA 21, SCL 22) and the 3.3 V aux rail; the I²C scan finds it at 0x5A
- [ ] DRV2605L driver: init, ERM mode, one vibration that runs for a set time
- [ ] Journal entry for v0.3.0 (Claude writes the summary)
- [ ] Tag `v0.3.0`

## v0.4.0: mmWave radar
- [ ] **Buy for v0.4.0** (≈ $14): HLK-LD2450 radar (check its connector/cable on the listing). Mark it in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Wire the LD2450 (5 V + 100 µF, UART2: RX 16 ← radar TX, TX 17 → radar RX, 256000 8N1) and read its frames: up to 3 targets with X/Y and speed
- [ ] Find the couch zone: view the targets in Hi-Link's phone app, sketch the zone, then set it on the radar (zone filter) and/or in firmware
- [ ] Calibrate at the couch per [couch-layout.md](docs/couch-layout.md) and [mmwave-radar.md](docs/hardware/mmwave-radar.md): dog, person, dog lying still. If a still dog gets lost, decide on the C4001 fallback
- [ ] "Someone is on the couch" goes onto the queue for the rest of the system
- [ ] Journal entry for v0.4.0 (Claude writes the summary)
- [ ] Tag `v0.4.0`

## v0.5.0: BLE collar tag
- [ ] **Buy for v0.5.0** (≈ $22): Blue Charm BC04P beacon. Mark it in [parts-list.md](docs/hardware/parts-list.md)
- [ ] Configure the tag in the vendor app (advertising interval, TX power; note its UUID/major/minor)
- [ ] NimBLE scan for the tag about every 30 s (owner's choice); "dog's tag nearby" goes onto the queue and shows on the OLED
- [ ] Journal entry for v0.5.0 (Claude writes the summary)
- [ ] Tag `v0.5.0`

## v0.6.0: Finished product
Everything from v0.1.0–v0.5.0 works together as the finished device. Hardening (error handling, watchdog, reset reasons) happens along the way, not as a separate milestone.
- [ ] Detector: radar presence + tag nearby → warning → deter rounds (tone + vibration), then cooldown and rate limit
- [ ] Every welfare rule in [sound-design.md](docs/sound-design.md) is met (no continuous sound, no clicks, capped rounds, cooldown, escape works)
- [ ] Settings as firmware configuration (Kconfig): warning delay, cooldown, max rounds; armed state kept across reboots
- [ ] Final OLED readout: armed state, detector state, radar and BLE values
- [ ] Into the enclosure; whole-system test at the couch for a week
- [ ] README, wiring diagram, photos
- [ ] Journal entry for v0.6.0 (Claude writes the summary)
- [ ] Tag `v0.6.0`

## Optional later (not part of the finished product)
Extra features, done only if wanted. Each gets its own checklist when started.
- **ESP-NOW remote:** a spare DevKit with a few buttons (arm, freeze) talks to Couch-Keeper and gets an acknowledgement back
- **Broker and MQTT:** Wi-Fi, a broker (host decided then), device state and events over MQTT
- **Phone:** an Android dashboard and notifications through the broker
- **Hardening extras:** OTA updates, Wi-Fi provisioning, MQTT over TLS, CI build
- **Power monitor:** wire in the INA219 (owned) only if unexplained resets show up

---

## Session log

| Date | Session / model | What was done | Next |
|---|---|---|---|
| 2026-12-03 – 12-06 | Claude Code (Opus 5.5) | Planning phase: wrote all planning docs, ADRs 0001–0008 and the learning policy; moved detection from IR/PIR to mmWave and then to the minimal hardware set; built the parts checklist from the owner's Amazon cart; cleaned up the docs and README. AI help: docs only, no project code | Owner orders parts; start v0.0.1 |
| 2026-12-06 | Claude Code (Opus 5.5) | v0.0.1 toolchain: ESP-IDF v6.1.1 installed, CP2102 identified, hello_world and blink run on the board; Kconfig/menuconfig, build flow (CMake → Ninja → esptool) and VS Code flash method explained. AI help: explanations and doc pointers only, no project code | Owner writes the project skeleton |
| 2026-12-07 | Claude Code (Opus 5.5) | v0.0.1 concept check reviewed; skeleton finished (C++23 pin, `sdkconfig.defaults`, `sdkconfig` ignored); `.clang-format` and `.editorconfig`; CI deferred to v1.0.0; journal entries and CHANGELOG started. AI help: explanations, review, and opted-in config (C++23 line, `.clang-format`, `.editorconfig`, `.gitignore` line) | Merge the skeleton PR, PR/issue templates, tag v0.0.1 |
| 2026-12-10 – 12-15 | Claude Code (Opus 5.5) | v0.1.0 bring-up: amp soldered and wired; `bus/` component (CMake, namespace, includes) built; I²S TX channel plays a 1000 Hz 2 s and a 500 Hz 5 s tone, then disables. Decided: pure tones only, melody synth, chime catalogue and synth unit test dropped; fades and PCM clips optional. AI help: explanations, doc pointers and reviews; opted-in AI wave-table values (1000 Hz, 500 Hz, 80 Hz test) | v0.1.0 concept check, journal, tag |
| 2026-12-16 – 12-20 | Claude Code (Opus 5.5) | v0.1.0 finished in code (PR #15): queue created, ESP_LOGE and include reviews. Checklist simplified: no concept checks or explain-back items, Claude writes journal summaries, v0.2.0–v0.5.0 cut to the essentials, v0.6.0 is the finished product, later milestones optional; INA219, knob and LEDs dropped. AI help: explanations, reviews, docs; opted-in 500 Hz table at 10% amplitude (uncommitted) | v0.1.0 journal + tag, then v0.2.0 |
