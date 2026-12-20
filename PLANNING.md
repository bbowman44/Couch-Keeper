# Couch-Keeper: Project Plan

An ESP32 device that keeps a large dog (50+ lb) off a 6-cushion sectional, mainly overnight. A BLE collar tag and one mmWave radar work out that **the dog** is **on the couch**. The device then plays gentle chimes and vibrates. A small ESP-NOW remote controls it during testing, and later it reports to an Android phone over MQTT.

This is also a learning and portfolio project for embedded / IoT development, so it is built in small steps and run like professional work: pull requests, SemVer releases, CI, Architecture Decision Records (ADRs), unit tests and a checkpoint log. **The owner writes the code; AI assistants teach and review** ([docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md)).

This file is the overview. Each subsystem's details live in one place, linked from the sections below.

| Document | Contents |
|---|---|
| [CHECKPOINTS.md](CHECKPOINTS.md) | Progress checklist and session log: **where to resume** |
| [docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md) | How AI may help (teacher, not author) |
| [docs/learning/resources.md](docs/learning/resources.md) | Reading list for every milestone |
| [docs/learning/journal.md](docs/learning/journal.md) | The owner's learning journal |
| [docs/hardware/parts-list.md](docs/hardware/parts-list.md) | Parts checklist (have / in cart / ordered) |
| [docs/hardware/](docs/hardware/) | Radar, BLE tag, deterrents, display, power budget |
| [docs/sound-design.md](docs/sound-design.md) | Tones, optional chime catalogue and **dog-welfare rules** |
| [docs/couch-layout.md](docs/couch-layout.md) | Couch zones and mounting positions |
| [docs/adr/](docs/adr/) | Why each major decision was made |

---

## 1. Scope

- **Detection:** a BLE collar tag (identity and proximity) plus one HLK-LD2450 mmWave radar (position and couch zones).
- **Response:** a gentle warning, then a short deterrent (chime and vibration), with strict welfare limits.
- **Control:** an arm button, an ESP-NOW handheld remote, and later an Android phone over MQTT with a self-hosted broker.
- **Hardware:** the minimal set in [ADR 0007](docs/adr/0007-minimal-hardware-set.md). Nothing outside this list is in scope.

## 2. Toolchain

| Item | Choice |
|---|---|
| SDK | ESP-IDF, latest stable release at install time; the version is pinned in README, CI and CHECKPOINTS |
| IDE | VS Code with the ESP-IDF extension, plus the `idf.py` CLI (`build`, `flash`, `monitor`, `menuconfig`) |
| USB driver | Silicon Labs CP210x or WCH CH340, depending on the DOIT board's USB chip |
| Languages | C++23 (`gnu++2b`) for application code; C17 where C APIs are wrapped |
| C++ rules | No exceptions or RTTI (ESP-IDF defaults); errors via `esp_err_t` / `std::expected`; no dynamic allocation after start-up where practical |
| Style | `.clang-format`, `.editorconfig`; clang-tidy optional |

## 3. Detection

| Signal | Sensor | Tells us | Limitation |
|---|---|---|---|
| Identity and proximity | BLE beacon on the collar, scanned by the ESP32 (NimBLE) | *It's the dog*, within ~1–2 m | RSSI is noisy and can't pinpoint the couch |
| Position | HLK-LD2450 24 GHz radar (UART) facing the couch | A body is inside a couch zone: up to 3 targets with X/Y (mm) and speed, ~6 m, ±60° | Can't tell a dog from a person; may drop a target that lies completely still |

**Default rule (`FUSION`):** armed **and** tag RSSI ≥ `rssi_in` (filtered, with hysteresis) **and** a couch zone is occupied. A person without the tag, or the dog elsewhere in the room, does not trigger it. Other modes for tuning: `BLE_ONLY`, `RADAR_ONLY`, `ANY`.

**Zones and the zone latch**
- **Zones:** one each for the chaise (C1), section A and section B, defined in radar coordinates. The radar filters them itself, and the firmware re-checks them with its own point-in-polygon test, which handles the L-shape exactly.
- **Zone latch:** once a target enters a zone, the zone stays *occupied* even if the radar stops reporting it. It is released only when a target is seen **leaving** the zone, the tag goes **away**, or a long safety timeout expires. This covers a dog lying still.
- **Hold time:** a gap of up to ~3 s in reports never counts as leaving.
- **Calibration:** zones, thresholds and timings are tuned with live values on the debug display.
- **Fallback:** if the latch can't cover a still dog, a DFRobot C4001 presence radar can be added on the I²C bus without a redesign.

Details: [mmwave-radar.md](docs/hardware/mmwave-radar.md) · [ble-tag.md](docs/hardware/ble-tag.md) · [ADR 0006](docs/adr/0006-mmwave-radar-detection.md) · [ADR 0007](docs/adr/0007-minimal-hardware-set.md)

## 4. Architecture

```
 BleTagSource (NimBLE scan) ─────────┐
 ZoneRadarSource (LD2450, UART2) ────┴──► PresenceEvent queue ──► Aggregator ──► Detector FSM
                                                                  (FUSION | BLE_ONLY |   │
                                                                   RADAR_ONLY | ANY)     │
 Commands: arm button · serial console · ESP-NOW remote · MQTT ─► command queue ───────►│
 Inputs: warning-delay knob (ADC) · status LED ────────────────────────────────────────►│
                                                                                       ▼
       Deterrent manager ──► Audio (I²S, MAX98357A) · Haptic (I²C, DRV2605L)
       Net: Wi-Fi + MQTT (events and state out, commands in) · SNTP
       Telemetry snapshot ──► Display task (SPI, SH1122 OLED)
       Power monitor (I²C, INA219 on the 5 V rail) ──► telemetry snapshot
```

- **Commands** (arm/disarm, freeze, next page) carry their source and go through one queue, so adding the remote or the phone doesn't change the detector.
- Sensors implement `PresenceSource`; actuators implement `Deterrent`. Each can be swapped, mocked and tested alone.
- The aggregator, detector and zone latch are pure logic covered by host (PC) unit tests.
- FreeRTOS tasks communicate only through queues and event groups. Live values for the display and MQTT go through one mutex-protected **telemetry snapshot**.

## 5. Detector state machine

| State | Behaviour | Exits |
|---|---|---|
| `DISARMED` | Idle, LED off | Arm command → `ARMED_IDLE` (arm chime) |
| `ARMED_IDLE` | Watching, LED on | Fused presence → `SUSPECT` |
| `SUSPECT` | ~1.5 s dwell ignores brief passes | Presence gone → `ARMED_IDLE`; dwell met → `WARNING` |
| `WARNING` | Soft chime blip and a gentle haptic pulse every ~1.5 s, for the knob-set delay | Dog leaves / tag away → `ARMED_IDLE` (all-clear tick); disarm → `DISARMED`; delay expires → `DETER` |
| `DETER` | Round: chime (~1.5 s) → haptic rattle (~0.5 s) → 3 s pause; max 3 rounds | Presence ends or max rounds → `COOLDOWN`; disarm → `DISARMED` |
| `COOLDOWN` | ~30 s quiet | → `ARMED_IDLE` |

At most ~6 deter events per hour, then notifications only. Every transition is published as an MQTT event. Welfare rules: [sound-design.md](docs/sound-design.md).

## 6. Controls

- **Arm button** (GPIO 4, momentary): toggles armed/disarmed; the state is stored in NVS. Pressing it during `WARNING` or `DETER` disarms immediately. A latching switch was rejected because it could disagree with the phone ([ADR 0002](docs/adr/0002-arm-control.md)).
- **Status LED:** external on GPIO 19, mirrored on the onboard LED (GPIO 2).
- **Warning-delay knob:** 10 kΩ linear pot on GPIO 34 (ADC1; ADC2 is unusable with Wi-Fi on). Read with the `esp_adc` oneshot driver and mapped to 8 detents (3, 5, 8, 10, 15, 20, 25, 30 s) with hysteresis. A step change plays N soft ticks.
- **Later:** arm/disarm from the phone and an optional bedtime auto-arm schedule (SNTP).

## 7. Deterrents

| Output | Part | Bus |
|---|---|---|
| Gentle chimes | MAX98357A I²S amplifier + enclosed 3 W 4 Ω speaker | I²S |
| Vibration rattle | DRV2605L haptic driver + ERM coin motor pressed against the enclosure wall | I²C |

Sounds are pure sine tones written into I²S DMA buffers, with a software volume cap; jingles (embedded PCM clips) are optional later. Details: [deterrents.md](docs/hardware/deterrents.md) · [sound-design.md](docs/sound-design.md)

## 8. Debug display

A 2.08" 256×64 SH1122 OLED over SPI shows live values for tuning: an overview page plus BLE, Radar, Detector, Power and Network/Remote pages (8 lines × 42 characters). **Freeze** and **next page** are commands from a local button (GPIO 39, removed once the remote works), the serial console, the ESP-NOW remote, or MQTT. The display dims after 30 s and turns off when armed at night. Details: [display.md](docs/hardware/display.md) · [ADR 0004](docs/adr/0004-debug-display-and-power-monitoring.md)

## 9. ESP-NOW remote

A spare DevKit becomes a handheld remote with arm/disarm, freeze and next-page buttons, so testing happens without walking into the radar's view.
- Paired by MAC address, **encrypted** (PMK/LMK); messages are small versioned structs with a sequence number.
- The remote retries until acknowledged and shows the result on its LED. Couch-Keeper ignores repeated sequence numbers.
- ESP-NOW shares the Wi-Fi radio: once Couch-Keeper joins the router (v0.8.0), both boards must use the router's channel.
- Powered from a USB power bank; it is its own small app in `remote/`.

Details: [ADR 0008](docs/adr/0008-esp-now-remote.md)

## 10. Power

| Rail | Source | Feeds |
|---|---|---|
| 5 V main | Mean Well 5 V 4 A supply, measured by an INA219 | DevKit VIN, LD2450, MAX98357A, 3.3 V aux regulator |
| 3.3 V MCU | DevKit's onboard regulator | The ESP32 only (plus INA219 logic) |
| 3.3 V aux | AMS1117-3.3 module | OLED, DRV2605L + motor |

Worst case is about **1.5 A** on 5 V and **~320 mA** on 3.3 V aux. GPIO pins never power anything, actuators run one at a time, and the budget is re-checked at every hardware milestone. Details and rules: [power.md](docs/hardware/power.md)

## 11. MQTT and phone

| Topic (`ck/<device-id>/…`) | Dir | QoS / retain | Payload |
|---|---|---|---|
| `availability` | out | 1, retained, LWT | `online` / `offline` |
| `state` | out | 1, retained | JSON: armed, mode, warning delay, thresholds, firmware version |
| `event` | out | 1 | JSON: `warning`, `cancelled`, `deterred`, `cleared`, `tag_missing`, `tag_battery_low`; source; timestamp |
| `telemetry` | out | 0 | The telemetry snapshot: every ~2 s while debugging, otherwise ~60 s |
| `cmd/arm`, `cmd/mode`, `cmd/calibrate` | in | 1 | Routed through the command queue; confirmed by re-publishing `state` |

- `<device-id>` is `couchkeeper-` plus the last 3 bytes of the MAC.
- Broker credentials live in a git-ignored `sdkconfig.secrets`, later in NVS via provisioning; TLS arrives in v1.0.
- Android: an MQTT dashboard app with notifications (to be chosen at v0.9.0), reached remotely through Tailscale with no open router ports.

## 12. Broker host

Decided when v0.8.0 starts. Current plan: a Raspberry Pi 4 (4 GB, ~3 W idle) running Docker Compose with Mosquitto, Tailscale and optional event history. The `server/` folder will hold `docker-compose.yml` and `mosquitto.conf` with no secrets. Until then, Mosquitto runs on the PC.

## 13. Pin map (DOIT ESP32 DevKit V1)

| Function | Pins | Notes |
|---|---|---|
| I²C bus 0: INA219 (0x40), DRV2605L (0x5A) | SDA 21, SCL 22 | 400 kHz |
| I²S to MAX98357A | BCLK 26, LRC 25, DIN 27 | I2S0 |
| SPI (VSPI) to OLED | SCLK 18, MOSI 23, CS 5, D/C 14, RST 13 | Write-only; 10 MHz to start |
| UART2 to LD2450 | RX 16 (← radar TX), TX 17 (→ radar RX) | 256000 baud 8N1 |
| Warning-delay knob | 34 | ADC1_CH6 |
| Arm button | 4 | Internal pull-up, active LOW |
| Freeze/page button | 39 | Input-only: external 10 kΩ pull-up; removed in v0.7.0 |
| Status LED (external / onboard) | 19 / 2 | 330 Ω series resistor |
| Spare | 32, 33, 35, 36, 15 | 32/33 can form a second I²C bus |
| Avoid | 0, 12, 6–11 | Strapping and flash pins; 2, 5 and 15 are strapping pins that are safe as used |

UART0 is the USB console. With several boards on one I²C bus, check the combined pull-up value and remove extras if it falls below ~2 kΩ.

## 14. Code structure

```
Couch-Keeper/
  CMakeLists.txt  sdkconfig.defaults  partitions.csv
  main/app_main.cpp     start-up and wiring only
  components/
    bus/          I²C master bus, I²S channel setup
    presence/     PresenceSource, PresenceEvent, aggregator (pure)
    ble_tag/      NimBLE scan, RSSI filter, calibration
    radar_zone/   LD2450 frame parser, zone commands, point-in-polygon
    detector/     state machine and zone latch (pure)
    command/      command type and queue
    deterrent/    Deterrent interface and manager; audio, haptic
    ui/           buttons, LEDs, knob
    telemetry/    shared snapshot of live values
    display/      SH1122 driver, font, pages
    power/        INA219 driver, brown-out and reset-reason tracking
    storage/      NVS settings
    espnow_link/  ESP-NOW receiver → command queue
    net/          Wi-Fi, MQTT, SNTP, schedule
  remote/         the ESP-NOW remote app
  test/host/      host unit tests
  server/         broker configuration (no secrets)
  docs/  .github/
```

- We write our own small drivers for the LD2450, DRV2605L, INA219 and SH1122 to learn UART, I²C and SPI. The ESP Component Registry is checked first, and the choice is recorded in an ADR.
- The task watchdog stays on. A custom partition table is needed once Wi-Fi, NimBLE, MQTT/TLS, OTA and audio are all in.

## 15. Git workflow and CI

- `main` is protected. Work happens on `feat/`, `fix/`, `docs/`, `ci/` and `chore/` branches and lands as squash-merged PRs.
- [Conventional Commits](https://www.conventionalcommits.org/); a SemVer tag per milestone, a `CHANGELOG.md`, and a GitHub Release with the firmware binary.
- GitHub Issues, a Project board and one Milestone per roadmap row.
- PR template checklist: builds and is formatted; docs updated; power budget re-checked if hardware changed; CHECKPOINTS updated; journal entry written; no AI-generated code, or it is disclosed.
- CI: ESP-IDF firmware build (pinned version), clang-format check, host unit tests. Deferred to v1.0.0 while this is a one-person project (owner decision, 2026-12-07); until then, builds and format checks run locally.

## 16. Roadmap

Each milestone starts with its reading list and ends with a journal entry and a tag. Progress is tracked in [CHECKPOINTS.md](CHECKPOINTS.md).

| Version | Milestone | Main skills |
|---|---|---|
| Step 0 | Planning documents | Git and PR workflow |
| v0.0.1 | ESP-IDF installed, `blink` flashed, project skeleton, formatting (CI deferred to v1.0.0) | Toolchain, flashing, build system |
| v0.1.0 | I²S audio: pure tones from a FreeRTOS task; command queue created | I²S, DMA, first FreeRTOS task |
| v0.2.0 | Power rails, INA219, SH1122 debug display, freeze commands, telemetry snapshot | Power design, SPI, I²C, display drivers |
| v0.3.0 | DRV2605L haptics and the deterrent manager | I²C drivers, actuators |
| v0.4.0 | LD2450 frame parser, couch zones, zone latch, calibration | UART protocols, binary parsing, geometry |
| v0.5.0 | BLE tag: NimBLE scan, RSSI filter, calibration | BLE, signal processing |
| v0.6.0 | Aggregator, detector FSM, command queue, arm button, LED, knob, NVS (**basics complete**) | State machines, ADC, NVS, unit testing |
| v0.7.0 | ESP-NOW remote; freeze button removed | Wireless protocols, a second app, message design |
| v0.8.0 | Broker host, Wi-Fi and MQTT, ESP-NOW on the Wi-Fi channel | Networking, MQTT, radio coexistence |
| v0.9.0 | Android dashboard, SNTP, bedtime schedule, event history, enclosure | End-to-end IoT |
| v1.0.0 | OTA, provisioning, MQTT TLS, watchdog review, final enclosure, demo | Production hardening |

## 17. Risks

| Risk | Mitigation |
|---|---|
| BLE RSSI too noisy near the couch | Filtering, hysteresis, fusion with the radar, calibration; optional second scanner |
| Radar zone catches the floor beside the couch | Tight zones from calibration data; FUSION also requires the tag |
| Ceiling fan, curtains or plants appear as targets | Mount them out of the beam, use exclusion zones; ignore targets with no tag nearby |
| Radar drops a dog lying still | Zone latch and hold time; still test during calibration; C4001 as fallback |
| Zone latch stuck "occupied" | Release on tag away and on a safety timeout; latch state on the display |
| Wi-Fi and BLE share the radio | Coexistence enabled, scan-window tuning, longer RSSI window |
| ESP-NOW and Wi-Fi on different channels | Remote follows the router's channel; tested in v0.8.0 |
| Amp or motor peaks brown out the ESP32 | Separate rails, decoupling, sequential actuators, INA219 monitoring, brown-out logging |
| OLED burn-in or light at night | Dims after 30 s, off when armed at night |
| Dog habituates to the deterrent | Vary chimes, short rounds, pair with training, review event history |
| Flash space on the 4 MB module | Custom partition table, NimBLE, size reports in CI |
