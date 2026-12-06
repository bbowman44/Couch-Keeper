# Couch-Keeper — Project Plan

> An ESP32 device that keeps a large dog (50+ lb) off a 6-cushion sectional, mainly overnight.
> A BLE collar tag combined with one mmWave radar works out that **the dog** is **on the couch**.
> The device then plays gentle chimes and vibrates. It takes commands from a small ESP-NOW remote, and later reports to an Android phone over MQTT.
>
> This is also a learning and portfolio project for a move into embedded / IoT development, so it is built in small steps and handled like professional work:
> PRs, SemVer releases, CI, Architecture Decision Records (ADRs), unit tests, and a checkpoint log.

> ### 📚 Learning comes first
> The first goal is **the owner's understanding**. A finished device is the second goal.
> AI assistants (Claude, ChatGPT, Copilot, any other) are **teachers, not authors**. They must not write the project's code unless the owner **explicitly opts in** for a named scope.
> They explain concepts, **cite official docs and datasheets**, show generic examples or pseudocode, and review the owner's code.
> Every step follows the learning loop: **read → explain back → design → implement (owner) → review → reflect**.
> The rules are in **[docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md)**, and they apply to everything in this plan.

**Companion documents**

| Doc | What it holds |
|---|---|
| [docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md) | **How AI may help (teacher, not author)**: read this first |
| [docs/learning/resources.md](docs/learning/resources.md) | Reading list (official docs, datasheets, books) for every milestone |
| [docs/learning/journal.md](docs/learning/journal.md) | The owner's learning journal (one entry per step) |
| [CHECKPOINTS.md](CHECKPOINTS.md) | Progress checklist and session log. **This is where to resume.** |
| [CLAUDE.md](CLAUDE.md) | Rules for AI assistant sessions working in this repo |
| [docs/hardware/parts-list.md](docs/hardware/parts-list.md) | The minimal parts kit as a checklist (have / in cart / ordered) |
| [docs/adr/](docs/adr/) | Why each major decision was made |
| [docs/hardware/](docs/hardware/) | Per-subsystem hardware notes (BLE tag, mmWave radar, deterrents, **debug display**, **power budget**) |
| [docs/sound-design.md](docs/sound-design.md) | Chime catalogue and dog-welfare rules |
| [docs/couch-layout.md](docs/couch-layout.md) | Couch zones and sensor mounting spots |

---

## 1. Scope

**In scope**
- Detection by a **BLE collar tag** (identity + proximity) **plus** one **HLK-LD2450 mmWave radar** (X/Y position and couch zones).
- The device is armed at bedtime, from a button, from the **ESP-NOW remote**, or later from the phone.
- A two-stage response: a gentle **warning**, then a **deterrent** (chime + vibration rattle).
- A handheld **ESP-NOW remote** (a spare DevKit) for arm/disarm and display control.
- **MQTT** to a self-hosted broker, with an **Android** phone for alerts and arm/disarm.

**Out of scope:** everything not listed above. Keep this plan to what we actually build. The hardware is the **minimal set** in [ADR 0007](docs/adr/0007-minimal-hardware-set.md).

---

## 2. Toolchain

| Item | Choice |
|---|---|
| SDK | **ESP-IDF**, the latest stable release at install time. The exact version is pinned in README, CI and CHECKPOINTS. |
| IDE | **VS Code + ESP-IDF extension**. Also learn the `idf.py` CLI (`build`, `flash`, `monitor`, `menuconfig`). |
| USB driver | Silicon Labs CP210x or WCH CH340, depending on the USB chip on the DOIT board (check the chip markings) |
| Languages | **C++23** (`gnu++2b`, ESP-IDF default) for application code; **C17** where we wrap C APIs |
| C++ rules | No exceptions or RTTI (ESP-IDF defaults). Errors go through `esp_err_t` / `std::expected`. No dynamic allocation after start-up where practical. |
| Style | `.clang-format`, `.editorconfig`. clang-tidy is optional. |

---

## 3. How detection works

| Signal | Sensor | Tells us | Its weakness (covered by the other) |
|---|---|---|---|
| **Identity + proximity** | BLE beacon tag on the collar, scanned by the ESP32's on-chip radio (NimBLE) | *It's the dog*, and he's within ~1–2 m | RSSI is noisy and can't pinpoint the couch |
| **Position in the couch zones** | **HLK-LD2450** 24 GHz mmWave tracking radar (**UART**) facing the couch | *A body is inside a couch zone*: up to 3 targets with **X/Y position (mm) and speed**, about 6 m range, ±60° wide | Can't tell a dog from a person; may drop a target that lies completely still |

### Default rule: `FUSION`
`armed` **AND** `tag RSSI ≥ rssi_in` (filtered, with hysteresis) **AND** `couch zone occupied` (see the zone latch below).
- A person on the couch without the tag does **not** trigger it.
- The dog wandering elsewhere in the room does **not** trigger it.

Other modes (Kconfig default; later settable over MQTT and saved in NVS): `BLE_ONLY`, `RADAR_ONLY`, `ANY`.

### Range and zones
mmWave radar measures **distance and angle directly**, so the "couch area" is defined in software, not by aiming tricks:
- **Zones:** up to 3 rectangles in radar coordinates (X = left/right, Y = distance, in mm). That's one each for the **chaise (C1)**, **section A** and **section B**. The radar can filter them itself (zone-filter command), and the firmware also checks them with its own point-in-polygon test, which handles the L-shape exactly and teaches the geometry.
- **Zone latch (handles a dog lying still):** once a target **enters** a couch zone, the zone stays *occupied* even if the radar stops reporting him. It's released only when:
  - a target is seen **leaving** the zone (its track crosses the zone edge outward), **or**
  - the BLE tag goes **away** (below `rssi_out`, or absent), **or**
  - a long safety timeout expires (Kconfig, e.g. 10 min).
- **Hold time:** a short gap in reports (~3 s) never counts as "left", so radar flicker doesn't cancel a warning.
- **BLE:** the RSSI threshold sets how close the tag has to be.

All of these are tuned in a **calibration mode** with live X/Y and RSSI on the debug display.

### Why one mmWave radar
- PIR sees only *motion*, and IR presence sensors only report "warm body in the cone". mmWave gives **position, distance and speed** with nothing under the cushions, and it's unaffected by sunlight or room temperature ([ADR 0006](docs/adr/0006-mmwave-radar-detection.md)).
- One radar plus the zone latch and the BLE tag is enough ([ADR 0007](docs/adr/0007-minimal-hardware-set.md)).
- **Fallback:** if calibration shows the LD2450 losing a still dog in ways the latch can't cover, a DFRobot C4001 still-presence radar can be added on the I²C bus without a redesign.

---

## 4. System architecture

```
 BleTagSource (NimBLE scan) ─────────┐
 ZoneRadarSource (LD2450, UART2) ────┴──► PresenceEvent queue ──► Aggregator ──► Detector FSM
                                          {source, zone, x, y,    (FUSION | BLE_ONLY |   │
                                           rssi, timestamp}        RADAR_ONLY | ANY)     │
 Commands: arm button · ESP-NOW remote · (later) MQTT ─► command queue ────────────────►│
 UI: status LED · warning-delay knob (ADC) ────────────────────────────────────────────►│
                                                                                       ▼
       Deterrent manager ──► Audio (I²S · MAX98357A) · Haptic (I²C · DRV2605L)
       Net task: Wi-Fi + MQTT (events/state out, commands in) · SNTP time
       Telemetry snapshot (all live values) ──► Display task (SPI · 2.08" 256×64 SH1122 OLED) ◄── freeze command
       Power monitor (I²C · INA219 on the 5 V rail) ──► telemetry snapshot
```

- Arm/disarm, freeze and page changes are **commands** with a source (button, remote, MQTT), all going through one command queue, so adding the remote or the phone doesn't change the detector.
- Every sensor implements a `PresenceSource` interface, and every actuator implements a `Deterrent` interface, so parts can be swapped, mocked and tested on their own.
- The **aggregator** and **detector** are pure logic with no hardware calls, so they are covered by host (PC) unit tests.
- FreeRTOS tasks talk **only through queues and event groups**, with no shared mutable globals.

---

## 5. Detector state machine

| State | What happens | Leaves when |
|---|---|---|
| `DISARMED` | Idle; status LED off | arm (button / MQTT / optional bedtime schedule) → `ARMED_IDLE` + arm chime |
| `ARMED_IDLE` | Watching; LED on | fused presence → `SUSPECT` |
| `SUSPECT` | Dwell timer (~1.5 s) ignores brief passes | presence gone first → `ARMED_IDLE`; dwell met → `WARNING` |
| `WARNING` | Soft chime blip + one gentle haptic pulse every ~1.5 s, for the **knob-set delay** | **presence ends (dog seen leaving the zone / tag away) → `ARMED_IDLE` + soft all-clear tick**; disarm command → `DISARMED`; delay expires → `DETER` |
| `DETER` | Round = Couch-Keeper chime (~1.5 s) → haptic rattle (~0.5 s); 3 s pause; **max 3 rounds** | presence ends → `COOLDOWN`; max rounds → `COOLDOWN` (stop actuators, notify only); disarm command → `DISARMED` |
| `COOLDOWN` | ~30 s quiet | → `ARMED_IDLE` |

- **Rate limit:** max ~6 `DETER` events per hour. After that, notify only.
- Every transition publishes an MQTT event.

---

## 6. Warning-delay knob

- A 10 kΩ linear pot. The wiper goes to **GPIO 34 (ADC1_CH6)**, and the two ends go to 3.3 V and GND.
  **It has to be ADC1:** ADC2 can't be used while Wi-Fi is on.
- It's read with the `esp_adc` oneshot driver and calibration scheme, about every 200 ms, then smoothed.
- The reading maps to **8 detents: 3, 5, 8, 10, 15, 20, 25, 30 s**, with hysteresis so the value doesn't jitter between steps.
- **Feedback:** when the step changes, the device plays N soft ticks (N = step number), logs the value, and publishes it in MQTT `state`.

---

## 7. Deterrents

Details: [docs/hardware/deterrents.md](docs/hardware/deterrents.md)

| Actuator | Part | Interface | Notes |
|---|---|---|---|
| Gentle tones | **MAX98357A** I²S class-D amp + enclosed 3 W 4 Ω speaker | **I²S** | Soft synthesized chimes, much gentler than a piezo. Volume is capped in software. |
| Vibration / rattle | **DRV2605L** haptic driver + ERM vibration motor | **I²C** | Has a built-in effect library (soft buzz, ramps). The motor is pressed against the enclosure wall so it buzzes and rattles. |

**Power:** the actuators never draw from the ESP32's own 3.3 V regulator. See **§12 Power budget** and [docs/hardware/power.md](docs/hardware/power.md).

**Dog-welfare rules** (these are non-negotiable):
- Never continuous. Never harsh or ultrasonic.
- Rounds are capped, events are rate-limited, and there's a cooldown.
- Nothing on the collar except the passive BLE tag.
- Pair the device with positive training (reward on his own bed).

---

## 8. Sound design

Details: [docs/sound-design.md](docs/sound-design.md)

- Melodies are data (`struct Note { uint16_t hz; uint16_t ms; }` + `std::span`). They're synthesized as sine or soft-square waves with attack/release envelopes and streamed into I²S DMA buffers. Later, they can become WAV clips in a LittleFS partition.
- **Catalogue:**
  - **Arm:** rising 2 notes.
  - **Disarm:** falling 2 notes.
  - **Warning blip.**
  - **All-clear tick.**
  - **Couch-Keeper chime:** our own 4–6 note jingle.
  - **Knob ticks.**
  - **Tag-missing / low-battery:** quiet double beep, daytime only.

---

## 9. BLE collar tag

Details: [docs/hardware/ble-tag.md](docs/hardware/ble-tag.md)

- **Tag:** a commercial iBeacon/Eddystone beacon with a replaceable coin cell, **configurable advertising interval and TX power**, a **static address**, and an **IP67** or better rating.
  Not AirTag, Tile or SmartTag: their addresses rotate and their payloads are encrypted.
- **ESP32 side:**
  - **NimBLE** host in the observer role: passive scan, duplicate filter off, filter on iBeacon UUID/major/minor.
  - Release Classic-BT controller memory.
  - Enable Wi-Fi/BLE software coexistence and tune the scan window and interval.
- **Filtering:**
  - median of the last 5 RSSI readings → EMA → **hysteresis** (`rssi_in` / `rssi_out`);
  - the tag counts as absent after 5 s with no packets.
- **Calibration mode:** streams RSSI while the dog is on each section, beside the couch, at 1 m, at 2 m, and across the room. Thresholds are saved in NVS and can be edited over MQTT.
- **Battery:** life depends on the interval and TX power; plan on 1+ year at about 500 ms. MQTT alerts fire for `tag_missing` (not seen for 24 h) and for low battery (from Eddystone-TLM, if the tag sends it).

---

## 10. mmWave radar: range and zone detection

Details: [docs/hardware/mmwave-radar.md](docs/hardware/mmwave-radar.md)

- **HLK-LD2450** (Hi-Link), the zone tracker:
  - 24 GHz; tracks up to **3 targets** with X/Y position and speed;
  - about **6 m** range, **±60°** azimuth, ±35° pitch (Hi-Link manual);
  - **UART** at 256000 baud, 8N1, on **UART2** (RX GPIO 16, TX GPIO 17). 5 V supply, 3.3 V TTL logic;
  - **zone filtering:** 3 rectangular zones, include or exclude, set by a UART command. Our zones map to the chaise, section A and section B;
  - it also has **Bluetooth**, and Hi-Link's phone app shows targets live, which helps map the zones before our own code exists (check the manual for how to enable/disable it);
  - parsing its binary frames (header, target records, footer) is a core UART learning task.
- **Mounting:** about 1–1.5 m high on the wall facing the couch, tilted slightly down so all three sections fit inside ±60°. Keep the ceiling fan, swaying plants and curtains out of the beam (moving objects make radar targets) or use exclusion zones.
- **Still dog:** handled by the zone latch in §3. Calibration includes a "dog lying still for 5 minutes" test; the C4001 is the fallback if it fails.

---

## 11. Arm / disarm

- A **momentary** panel button (GPIO 4) toggles armed/disarmed (the ESP-NOW remote sends the same command), and the state is saved in NVS. An external status LED (GPIO 19) is mirrored on the onboard LED (GPIO 2).
  A latching toggle switch was rejected because it could disagree with the state set from the phone ([ADR 0002](docs/adr/0002-arm-control.md)).
- Pressing the button (or the remote's arm button) during `WARNING` or `DETER` disarms immediately.
- **Later:** arm/disarm from the phone over MQTT, and an optional **bedtime auto-arm schedule** using SNTP time.

---

## 11a. Debug display and freeze command

Details: [docs/hardware/display.md](docs/hardware/display.md)

- **Display:** a **2.08" 256×64 OLED module with an SH1122 controller**, 16 grey levels, driven over **SPI** (VSPI, 7-pin module).
  - With a 6×8 font it shows **8 lines × 42 characters**, enough for a dense, live dashboard (small text; read it up close).
  - It also teaches the third bus: SPI.
- **Pages:**
  - **Overview:** the most important value from every subsystem, so it fits on one screen.
  - Detail pages: **BLE**, **Radar** (LD2450 targets X/Y + zone hits + latch state), **Detector**, **Power**, **Network/Remote**.
  - Page 1 is the default.
- **Freeze command:** the screen holds the current snapshot and shows a `FROZEN` banner with the snapshot's timestamp, while detection and logging keep running underneath. A **next page** command moves through the pages. Both commands can come from:
  1. a **local tactile button** on GPIO 39 (external 10 kΩ pull-up; input-only pins have no internal pull-ups): short press = freeze, long press (>1 s) = next page. Used for bring-up;
  2. the **serial console** (`freeze`, `page`) typed into the `idf.py monitor` session;
  3. the **ESP-NOW remote** (v0.7.0). Once it works, the local button is removed;
  4. later, **MQTT**.
- **Data flow:** each task publishes its latest values into one **telemetry snapshot** (a mutex-protected struct, copied out). The display task copies the snapshot at about 4 Hz and draws it. It never calls other tasks directly.
- **Night use:** the display dims after 30 s of no interaction and turns off when armed at night (settable). This stops OLED burn-in and keeps light off the dog's couch.

---

## 11b. ESP-NOW remote

Details: [ADR 0008](docs/adr/0008-esp-now-remote.md)

- A **spare DOIT DevKit** becomes a handheld remote, so tuning and testing can happen from across the room without walking into the radar's view.
- **Buttons:** arm/disarm, freeze, next page (and later, e.g., "mark" to log a calibration point). A status LED blinks on a delivered command.
- **Protocol:** **ESP-NOW** (Espressif's connectionless Wi-Fi-frame protocol): the two boards are paired by MAC address, messages are small structs with a version and a sequence number, and the link is **encrypted** (PMK/LMK) so only the paired remote is accepted.
- **Delivery:** the send callback reports whether the frame was acknowledged; the remote retries a few times and shows success or failure on its LED. Couch-Keeper ignores repeated sequence numbers.
- **Coexistence:** ESP-NOW uses the Wi-Fi radio. Once Couch-Keeper also joins Wi-Fi for MQTT (v0.8.0), both boards must use the **same channel** as the router; the remote then follows the channel (scan or fixed setting). BLE scanning keeps running alongside.
- **Power:** USB power bank first. A battery remote with deep sleep is a later upgrade.
- **Code:** the remote is its own small ESP-IDF app in `remote/` that shares the message definitions with the main firmware.

---

## 12. Power budget

Details: [docs/hardware/power.md](docs/hardware/power.md)

**Rails**

| Rail | Source | Feeds |
|---|---|---|
| **5 V main** | Mean Well 5 V **≥ 3 A** supply, measured by an **INA219** | ESP32 DevKit VIN, **LD2450 radar**, MAX98357A, 3.3 V aux regulator |
| **3.3 V MCU** | The DevKit's own AMS1117 LDO | **The ESP32 only**, plus the INA219 logic (<1 mA) |
| **3.3 V aux** | **AMS1117-3.3 module** (fixed linear regulator, 800 mA rating) | OLED display, DRV2605L + vibration motor |

**Worst-case current**

| Load | Rail | Typical | Worst case |
|---|---|---|---|
| ESP32 (Wi-Fi + BLE active, TX peaks) | 3.3 V MCU | ~130 mA | ~400 mA peaks |
| INA219 | 3.3 V MCU | <1 mA | <1 mA |
| LD2450 mmWave radar (third-party figures 90–120 mA; measure it) | 5 V | ~90 mA | ~120 mA |
| OLED 2.08" SH1122 (no figure from the seller; budgeted, **measure it**) | 3.3 V aux | ~40 mA (text is mostly dark pixels) | ~200 mA (budget) |
| DRV2605L + ERM motor | 3.3 V aux | 0 (idle) | ~120 mA |
| **3.3 V aux total** → the same ~320 mA drawn from 5 V (linear regulator; ~0.54 W of heat at worst) | 5 V | | **~320 mA** |
| MAX98357A + speaker (volume capped) | 5 V | ~20 mA | ~650 mA (3 W full scale) |
| **5 V total** (ESP32 + aux + LD2450 + amp, worst case all at once) | 5 V | **~0.3 A** | **~1.5 A (50 % of 3 A)** |

**Rules that keep the ESP32 from being a bottleneck**
1. The DevKit's **3.3 V pin powers only the ESP32 and sensors drawing well under 50 mA**. Its AMS1117 runs hot above ~500 mA.
2. **GPIO pins never power anything.** They carry signals only (ESP32 limit about 20 mA per pin; the LED uses ~5 mA through 330 Ω).
3. Deter rounds are **sequential** (chime → rattle), so the amp and motor peaks never stack. The firmware enforces this.
4. 100 µF near the amp and the radar, 10 µF + 0.1 µF at the aux regulator, and short, thick 5 V wiring with all grounds tied at one point.
5. Brown-out detector on. The reset reason, brown-out count, and INA219 voltage/current (min, max, average) show on the display's **Power** page and are published over MQTT.
6. **Re-check the budget at every milestone** that adds hardware. It's a line item in the PR template.

---

## 12b. MQTT and phone

| Topic (`ck/<device-id>/…`) | Dir | QoS / retain | Payload |
|---|---|---|---|
| `availability` | out | 1, retained, LWT | `online` / `offline` |
| `state` | out | 1, retained | JSON: armed, mode, warning_delay_s, rssi thresholds, fw version |
| `event` | out | 1 | JSON: type (`warning`, `cancelled`, `deterred`, `cleared`, `tag_missing`, `tag_battery_low`), source, rssi, timestamp |
| `telemetry` | out | 0 | JSON copy of the display's telemetry snapshot (RSSI, radar targets/zones/distance, detector state, power), every ~2 s while debugging, otherwise every ~60 s |
| `cmd/arm`, `cmd/mode`, `cmd/calibrate` | in | 1 | The device confirms by re-publishing `state`. These go through the same command queue as the button and the ESP-NOW remote |

- `<device-id>` = `couchkeeper-` + the last 3 bytes of the MAC.
- **Security:** the broker uses a username and password. Secrets live in a git-ignored Kconfig fragment (`sdkconfig.secrets`), later in NVS via provisioning. TLS to the broker comes in v1.0.
- **Android:** an MQTT dashboard app with notifications (IoT MQTT Panel, to be confirmed at setup). It shows an arm toggle, current state, an event list, and notifications on `event`. When away from home, the phone reaches the broker through **Tailscale**, so no router ports need to be opened.

---

## 13. Broker host

- **Raspberry Pi 4 Model B (4 GB)**: about 3 W idle, roughly $4/year to run. A Pi 5 is fine if it's priced close to the Pi 4.
- **OS and services:** Raspberry Pi OS Lite or Debian, plus **Docker Compose** running:
  - **Mosquitto**;
  - **Tailscale**;
  - optionally, an event-history service (a small SQLite logger, or Grafana + InfluxDB).
- The `server/` folder in this repo holds `docker-compose.yml` and `mosquitto.conf`, with **no secrets**.
- Until the host arrives, development runs Mosquitto on the PC.
- **Not bought yet:** the host is decided when v0.8.0 starts; a Pi 4 is the current plan.

---

## 14. Pin and bus map (DOIT ESP32 DevKit V1)

| Function | Pins | Notes |
|---|---|---|
| **I²C bus 0:** INA219 power monitor (0x40), DRV2605L haptic (0x5A) | SDA **21**, SCL **22** | 400 kHz. One bus is enough now; the C4001 fallback (0x2A) would join it |
| **I²S** to the MAX98357A | BCLK **26**, LRC/WS **25**, DIN **27** | I2S0 |
| **SPI (VSPI)** to the OLED display | SCLK **18**, MOSI **23**, CS **5**, D/C **14**, RST **13** | Write-only, so MISO is unused; 10 MHz to start. GPIO 5 is VSPI's native CS and idles high, which is what this strapping pin needs at boot |
| **UART2** to the LD2450 radar | RX **16** (← radar TX), TX **17** (→ radar RX) | 256000 baud 8N1; the DevKit labels these RX2/TX2 |
| Warning-delay knob | **34** | ADC1_CH6 |
| Arm button | **4** | Internal pull-up, active LOW |
| Freeze/page button (removed once the remote works, v0.7.0) | **39** | Input-only: **external 10 kΩ pull-up** to 3.3 V, active LOW |
| Status LED, external / onboard | **19** / **2** | 330 Ω series resistor (~5 mA) |
| Spare | 32, 33, 35, 36 (input-only), 15 | 32/33 can become a second I²C bus if ever needed |
| **Avoid** | 0, 12 (strapping, never drive at boot), 6–11 (flash) | 2, 5 and 15 are also strapping pins: 2 (LED) and 5 (idle-high CS) are safe as used; leave 15 for last |

- UART0 is the USB console and log (and the serial `freeze`/`page` commands).
- **I²C pull-ups:** each breakout has its own. With several boards on one bus, check the combined pull-up value and cut extra pull-up jumpers if it falls below about 2 kΩ.
- **The remote** uses its own DevKit: three buttons with internal pull-ups (e.g. GPIO 4, 18, 19) and the onboard LED (GPIO 2). Pins are fixed when v0.7.0 starts.

---

## 15. Code structure

```
Couch-Keeper/
  CMakeLists.txt  sdkconfig.defaults  partitions.csv   (custom: 2 OTA slots + LittleFS for audio)
  main/app_main.cpp            startup + wiring only
  components/
    bus/          I²C master bus (i2c_master driver), I²S channel setup
    presence/     PresenceSource, PresenceEvent, Aggregator (pure)
    ble_tag/      NimBLE scan, RSSI filter, calibration
    radar_zone/   LD2450 UART frame parser, zone config commands, point-in-polygon zones
    detector/     state machine + zone latch (pure)
    command/      Command type + queue; sources: button, serial console, ESP-NOW, MQTT
    deterrent/    Deterrent interface + manager; audio (I²S), haptic (DRV2605L)
    ui/           buttons, LEDs, knob
    telemetry/    shared snapshot of all live values (mutex-protected)
    display/      SH1122 SPI driver, font, dashboard pages, freeze logic
    power/        INA219 driver, brown-out/reset-reason tracking
    storage/      NVS settings
    espnow_link/  ESP-NOW receiver: pairing, decryption, sequence check → command queue
    net/          Wi-Fi, MQTT, SNTP, schedule
  remote/         the ESP-NOW remote: its own small ESP-IDF app (shares the message header)
  test/host/      detector, zone latch, aggregator, RSSI filter, knob mapping, melody synth, remote message codec
  server/         docker-compose.yml, mosquitto.conf
  docs/           adr/, hardware/, sound-design.md, couch-layout.md
  .github/        workflows/, PULL_REQUEST_TEMPLATE.md, ISSUE_TEMPLATE/
```

- **Tasks:**
  - the NimBLE host task + `ble_task`, `radar_zone_task` (UART event queue), `espnow` receive callback → command queue;
  - `detector_task`, `deterrent_task`, `audio_task` (feeds I²S DMA), `ui_task`, `display_task` (~4 Hz), `power_task` (~10 Hz);
  - `net_task` (the MQTT client runs its own task).
  - The task watchdog stays on.
- **Drivers:** we write our own small register-level drivers for the LD2450 (UART protocol), DRV2605L, INA219 and SH1122 to learn UART, I²C and SPI properly. Check the ESP Component Registry first and record in an ADR whether we used a component or wrote our own.
- **Flash:** the 4 MB part needs a custom partition table once Wi-Fi + NimBLE + MQTT/TLS + OTA + audio are all in, because the default 1 MB OTA slots are too small.

---

## 16. Git workflow, releases, CI

- **GitHub flow:** `main` is protected. Work happens on `feat/…`, `fix/…`, `docs/…`, `ci/…`, `chore/…` branches and lands as **squash-merged PRs**.
- **[Conventional Commits](https://www.conventionalcommits.org/)**, e.g. `feat(deterrent): add haptic rattle`.
- **SemVer** tag per milestone (`v0.1.0` …), a `CHANGELOG.md`, and a GitHub Release with the firmware `.bin` attached.
- **Tracking:** GitHub Issues + Project board, with one GitHub Milestone per roadmap row.
- **PR template:** what/why, how it was tested on hardware, and a checklist:
  - builds and is formatted;
  - docs updated;
  - **power budget re-checked** if hardware was added;
  - **CHECKPOINTS.md updated**;
  - **journal entry written**;
  - **no AI-generated code, or it's disclosed** (`AI-Generated: <scope>` trailer) per [LEARNING-POLICY.md](docs/LEARNING-POLICY.md).
- **CI** (GitHub Actions): `espressif/esp-idf-ci-action` firmware build (pinned version), a clang-format check, and host unit tests.

---

## 17. Roadmap

Each row is one or more PRs and ends with a tag. Work through them in order, and keep [CHECKPOINTS.md](CHECKPOINTS.md) up to date.
Every milestone starts with its reading list in [docs/learning/resources.md](docs/learning/resources.md) and ends with a journal entry. **The owner writes the code**; AI teaches and reviews ([policy](docs/LEARNING-POLICY.md)).

| Step | Milestone | You learn |
|---|---|---|
| **Step 0** | Planning docs committed on `docs/planning`, pushed, PR merged | Git / PR workflow |
| **v0.0.1** | ESP-IDF installed, `blink` flashed, project skeleton, CI build, formatting | Toolchain, flashing, CI |
| **v0.1.0** | I²S audio: melody synth + full chime catalogue, triggered by the BOOT button | I²S, DMA, first FreeRTOS task |
| **v0.2.0** | **Power rails + debug display:** 5 V main + 3.3 V aux regulator, INA219 power monitor, SPI OLED dashboard, freeze/page button + serial commands, telemetry snapshot | Power design, SPI, I²C, display drivers |
| **v0.3.0** | DRV2605L haptic + deterrent manager (power checked on the display) | I²C drivers, actuators |
| **v0.4.0** | mmWave radar: LD2450 UART frame parser + couch zones (radar-side filter + own polygon check); calibration with live X/Y on the display | UART protocols, binary parsing, geometry, sensor tuning |
| **v0.5.0** | BLE tag: NimBLE scan, RSSI filter, calibration mode (RSSI live on the display) | BLE, signal processing |
| **v0.6.0** | Aggregator + detector FSM (fusion, zone latch, warning, stand-up cancel, deter rounds, rate limit); command queue; arm button, LED, knob, NVS; host tests. **The basics are done here** | State machines, ADC, NVS, unit testing |
| **v0.7.0** | **ESP-NOW remote:** spare DevKit with arm / freeze / page buttons, encrypted pairing, acks and retries; **remove the freeze button** | Wireless protocols, a second firmware app, message design |
| **v0.8.0** | Broker host (decided at this step) + Tailscale; device Wi-Fi + MQTT (availability, state, events, commands, **telemetry**); ESP-NOW on the Wi-Fi channel | Networking, MQTT, secrets, radio coexistence |
| **v0.9.0** | Android dashboard + notifications, SNTP, bedtime schedule, event history, enclosure v1 | End-to-end IoT |
| **v1.0.0** | OTA, Wi-Fi provisioning, MQTT TLS, watchdog/brown-out review, final enclosure, demo docs | Production hardening |

---

## 18. Shopping list (summary)

The checklist (have / in cart / ordered) is **[docs/hardware/parts-list.md](docs/hardware/parts-list.md)**.

| Needed by | Parts |
|---|---|
| v0.0.1 | ESP32 DOIT DevKit ×3 (have) · breadboard, jumpers, multimeter, capacitor and resistor kits (have) · soldering iron (if needed) |
| v0.1.0 | Adafruit MAX98357A I²S amp · Adafruit 3 W 4 Ω enclosed speaker |
| v0.2.0 | Mean Well 5 V ≥ 3 A supply + DC jack terminal · AMS1117-3.3 module · INA219 breakout (0.1 Ω shunt, ±3.2 A) · 2.08" SH1122 256×64 SPI OLED · tactile button |
| v0.3.0 | Adafruit DRV2605L · vibration motors |
| v0.4.0 | Hi-Link HLK-LD2450 mmWave radar · wall mount / bracket |
| v0.5.0 | IP67 BLE beacon tag (+ spare coin cell; collar holder have) |
| v0.6.0 | Panel-mount momentary arm button, LED + bezel, 10 kΩ linear panel pot + knob |
| v0.7.0 | Spare DevKit (have) · tactile buttons · USB power bank |
| v0.8.0 | Broker host (decided then) |
| v0.9.0 | ABS project enclosure, screws/standoffs |
| Optional | Logic analyzer |

---

## 19. Risks and open questions

| Risk | Mitigation |
|---|---|
| BLE RSSI too noisy near the couch | Filtering + hysteresis + fusion with radar; calibration data; optional 2nd scanner later |
| Radar zone catches the floor beside the couch | Tight zone rectangles/polygons from calibration data; FUSION requires the tag as well |
| Ceiling fan, curtains or plants show up as radar targets | Mount so they're out of the beam; exclusion zones; ignore targets with no BLE tag nearby |
| LD2450 drops a dog lying still | Zone latch (released only on a seen exit or the tag leaving) + hold time; test it in calibration; C4001 as the fallback |
| Wi-Fi/BLE radio coexistence drops scan packets | Coexistence enabled, scan window tuning, longer RSSI window |
| Amp/motor peaks brown out the ESP32 | Separate 5 V rail, 3.3 V aux regulator, bulk capacitors, sequential actuators, INA219 monitoring, brown-out logging |
| DevKit 3.3 V regulator overloaded | Only the ESP32 and µA-level sensors use it; display and haptic run from the aux regulator |
| OLED burn-in or light at night | Dims after 30 s, turns off when armed at night; mostly-dark text layout |
| Dog habituates to the deterrent | Vary chimes, keep rounds short, pair with training; review event history |
| Zone latch gets stuck "occupied" (missed exit) | Release on tag away and on a safety timeout; latch state shown on the display |
| ESP-NOW and Wi-Fi on different channels | Remote follows the router's channel; tested in v0.8.0 |
| Flash space on the 4 MB module | Custom partition table, NimBLE instead of Bluedroid, size reports in CI |
