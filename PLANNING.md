# Couch-Keeper — Project Plan (12-3-2026 creation date)

> An ESP32 device that keeps a large dog (50+ lb) off a 6-cushion sectional, mainly overnight.
> A BLE collar tag combined with an infrared presence sensor works out that **the dog** is **at the couch**.
> The device then plays gentle chimes, vibrates, pops up a flag, and reports to an Android phone over MQTT.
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
| [docs/hardware/parts-list.md](docs/hardware/parts-list.md) | Exact parts to buy, with part numbers and links |
| [docs/adr/](docs/adr/) | Why each major decision was made |
| [docs/hardware/](docs/hardware/) | Per-subsystem hardware notes (BLE tag, IR presence, deterrents, **debug display**, **power budget**) |
| [docs/sound-design.md](docs/sound-design.md) | Chime catalogue and dog-welfare rules |
| [docs/couch-layout.md](docs/couch-layout.md) | Couch zones and sensor mounting spots |

---

## 1. Scope

**In scope**
- Detection by a **BLE collar tag** (identity + proximity) **plus** an **IR presence sensor** (a warm body in the couch zone).
- The device is armed at bedtime, or on demand from a button or the phone.
- A two-stage response: a gentle **warning**, then a **deterrent** (chime + vibration rattle + servo pop-up flag).
- **MQTT** to a self-hosted broker on a Raspberry Pi, with an **Android** phone for alerts and arm/disarm.

**Out of scope:** everything not listed above. Keep this plan to what we actually build.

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
| **Presence in the couch zone** | **STHS34PF80** IR presence + motion sensor (I²C) aimed across the seats | *A warm body is in the zone*, moving **or lying still** | Can't tell a dog from a person |
| **Second approach angle** (the project's one GPIO sensor) | **Panasonic EKMC PIR** (digital output → GPIO interrupt) | Motion from another direction, e.g. the chaise end | Motion only; on/off only |

### Default rule: `FUSION`
`armed` **AND** `tag RSSI ≥ rssi_in` (filtered, with hysteresis) **AND** `IR presence or motion in zone`.
- A person on the couch without the tag does **not** trigger it.
- The dog wandering elsewhere in the room does **not** trigger it.

Other modes (Kconfig default; later settable over MQTT and saved in NVS): `BLE_ONLY`, `IR_ONLY`, `ANY`.

### About "distance"
IR sensors don't measure distance. The zone is shaped by:
- **mounting position and angle**,
- **lens masking** on the PIR,
- **detection thresholds** (STHS34PF80 registers).

The BLE **RSSI threshold** sets how close the tag has to be. All of these are tuned in a **calibration mode**.

### Why not a plain PIR as the main sensor
A classic PIR only sees *motion*. A dog that jumps up and then lies still becomes invisible to it. The STHS34PF80 also reports **stationary presence**, so it's the primary IR sensor, and the PIR covers a second angle.

---

## 4. System architecture

```
 BleTagSource (NimBLE scan) ───────┐
 IrPresenceSource (STHS34PF80, I²C)├──► PresenceEvent queue ──► Aggregator ──► Detector FSM
 PirSource (GPIO interrupt) ───────┘    {source, present,        (FUSION | BLE_ONLY |   │
                                         rssi, timestamp}         IR_ONLY | ANY)       │
 UI: arm button · status LED · warning-delay knob (ADC) ──────────────────────────────►│
                                                                                       ▼
       Deterrent manager ──► Audio (I²S · MAX98357A) · Haptic (I²C · DRV2605L) · Servo flag (I²C · PCA9685)
       Net task: Wi-Fi + MQTT (events/state out, commands in) · SNTP time
       Telemetry snapshot (all live values) ──► Display task (SPI · 3.12" 256×64 OLED) ◄── freeze button
       Power monitor (I²C · INA260 on the 5 V rail) ──► telemetry snapshot
```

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
| `WARNING` | Soft chime blip + one gentle haptic pulse every ~1.5 s, for the **knob-set delay** | **presence ends (dog walks away / person stands up) → `ARMED_IDLE` + soft all-clear tick**; button → `DISARMED`; delay expires → `DETER` |
| `DETER` | Round = Couch-Keeper chime (~1.5 s) → haptic rattle (~0.5 s) → flag pops up and twitches twice, then lowers; 3 s pause; **max 3 rounds** | presence ends → `COOLDOWN`; max rounds → `COOLDOWN` (stop actuators, notify only); button → `DISARMED` |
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
| Movement | **PCA9685** 16-ch PWM driver + **MG90D** metal-gear micro servo with a light flag/pinwheel | **I²C** | Quick pop-up and twitch, then retract. Travel and speed are limited. |

**Power:** the actuators never draw from the ESP32's own 3.3 V regulator. See **§12 Power budget** and [docs/hardware/power.md](docs/hardware/power.md).

**Dog-welfare rules** (these are non-negotiable):
- Never continuous. Never harsh or ultrasonic.
- Rounds are capped, events are rate-limited, and there's a cooldown.
- Nothing on the collar except the passive BLE tag.
- The flag never touches the dog.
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

## 10. IR presence

Details: [docs/hardware/ir-presence.md](docs/hardware/ir-presence.md)

- **STHS34PF80** (ST) on the SparkFun Qwiic breakout:
  - **I²C**, address 0x5A, ~80° field of view;
  - presence, motion and ambient-shock flags, with configurable thresholds and hysteresis;
  - low power.
  - Mounted low on the console table or wall, aimed across the seats.
  - Polled over I²C at first. Its INT pin is an optional later upgrade.
- **Panasonic EKMC4607112K PIR** on the SparkFun breakout:
  - 5 m range, 90°×90° field;
  - digital output on the project's **single GPIO sensor** input;
  - covers the second approach angle. Mask the lens with tape to narrow the cone.
- **Expansion:** the STHS34PF80 address is fixed, so a second one goes behind a **TCA9548A I²C multiplexer**.

---

## 11. Arm / disarm

- A **momentary** panel button (GPIO 4) toggles armed/disarmed, and the state is saved in NVS. An external status LED (GPIO 19) is mirrored on the onboard LED (GPIO 2).
  A latching toggle switch was rejected because it could disagree with the state set from the phone ([ADR 0002](docs/adr/0002-arm-control.md)).
- Pressing the button during `WARNING` or `DETER` disarms immediately.
- **Later:** arm/disarm from the phone over MQTT, and an optional **bedtime auto-arm schedule** using SNTP time.

---

## 11a. Debug display and freeze button

Details: [docs/hardware/display.md](docs/hardware/display.md)

- **Display:** **Newhaven NHD-3.12-25664UCY2**: a 3.12" **256×64** yellow OLED with an SSD1322 controller, driven over **SPI** (VSPI).
  - With a 6×8 font it shows **8 lines × 42 characters**, enough for a dense, live dashboard.
  - It also teaches the third bus: SPI.
  - Plug-and-play alternative: Adafruit 1.5" 128×128 grayscale SSD1327 (I²C/SPI).
- **Pages:**
  - **Overview:** the most important value from every subsystem, so it fits on one screen.
  - Detail pages: **BLE**, **IR/PIR**, **Detector**, **Power**, **Network**.
  - Page 1 is the default. A long press on the freeze button moves to the next page.
- **Freeze button** (momentary, GPIO 17):
  - Short press toggles **freeze**. The screen holds the current snapshot and shows a `FROZEN` banner with the snapshot's timestamp, while detection, logging and MQTT keep running underneath.
  - Long press (>1 s) moves to the next page.
- **Data flow:** each task publishes its latest values into one **telemetry snapshot** (a mutex-protected struct, copied out). The display task copies the snapshot at about 4 Hz and draws it. It never calls other tasks directly.
- **After MQTT is working (v0.7.0):**
  - **remove the freeze button** (the same telemetry is published over MQTT and can be viewed on the phone);
  - **keep the display** as a live status screen;
  - pages then auto-rotate every ~5 s, and a long press on the arm button moves to the next page.
- **Night use:** the display dims after 30 s of no interaction and turns off when armed at night (settable). This stops OLED burn-in and keeps light off the dog's couch.

---

## 12. Power budget

Details: [docs/hardware/power.md](docs/hardware/power.md)

**Rails**

| Rail | Source | Feeds |
|---|---|---|
| **5 V main** | Mean Well GST25A05 (5 V **4 A**), measured by an **INA260** | ESP32 DevKit VIN, MAX98357A, PCA9685 servo V+, 3.3 V aux regulator |
| **3.3 V MCU** | The DevKit's own AMS1117 LDO | **The ESP32 only**, plus tiny sensors (STHS34PF80, PIR, INA260: under 5 mA total) |
| **3.3 V aux** | **Pololu D24V10F3** buck (3.3 V, 1 A) | OLED display, DRV2605L + vibration motor, PCA9685 logic |

**Worst-case current**

| Load | Rail | Typical | Worst case |
|---|---|---|---|
| ESP32 (Wi-Fi + BLE active, TX peaks) | 3.3 V MCU | ~130 mA | ~400 mA peaks |
| Sensors (STHS34PF80, PIR, INA260) | 3.3 V MCU | <2 mA | <5 mA |
| OLED 256×64 (datasheet: ~146 mA at 50 % on, ≤255 mA at 100 % on) | 3.3 V aux | ~60 mA (text is mostly dark pixels) | 255 mA |
| DRV2605L + ERM motor | 3.3 V aux | 0 (idle) | ~120 mA |
| PCA9685 logic | 3.3 V aux | ~10 mA | ~10 mA |
| **3.3 V aux total** → ≈ 270 mA at 5 V after buck efficiency | 5 V | | **~385 mA (38 % of 1 A)** |
| MAX98357A + speaker (volume capped) | 5 V | ~20 mA | ~650 mA (3 W full scale) |
| MG90D servo | 5 V | ~10 mA | ~700 mA–1 A (stall) |
| **5 V total** (ESP32 + aux + amp + servo, worst case all at once) | 5 V | **~0.3 A** | **~2.4 A (60 % of 4 A)** |

**Rules that keep the ESP32 from being a bottleneck**
1. The DevKit's **3.3 V pin powers only the ESP32 and sensors drawing well under 50 mA**. Its AMS1117 runs hot above ~500 mA.
2. **GPIO pins never power anything.** They carry signals only (ESP32 limit about 20 mA per pin; the LED uses ~5 mA through 330 Ω).
3. Deter rounds are **sequential** (chime → rattle → flag), so the amp and servo peaks never stack. The firmware enforces this.
4. **1000 µF** bulk capacitor at the servo input, 100 µF near the amp, and short, thick 5 V wiring with all grounds tied at one point.
5. Brown-out detector on. The reset reason, brown-out count, and INA260 voltage/current (min, max, average) show on the display's **Power** page and are published over MQTT.
6. **Re-check the budget at every milestone** that adds hardware. It's a line item in the PR template.

---

## 12b. MQTT and phone

| Topic (`ck/<device-id>/…`) | Dir | QoS / retain | Payload |
|---|---|---|---|
| `availability` | out | 1, retained, LWT | `online` / `offline` |
| `state` | out | 1, retained | JSON: armed, mode, warning_delay_s, rssi thresholds, fw version |
| `event` | out | 1 | JSON: type (`warning`, `cancelled`, `deterred`, `cleared`, `tag_missing`, `tag_battery_low`), source, rssi, timestamp |
| `telemetry` | out | 0 | JSON copy of the display's telemetry snapshot (RSSI, IR values, detector state, power), every ~2 s while debugging, otherwise every ~60 s |
| `cmd/arm`, `cmd/mode`, `cmd/calibrate` | in | 1 | The device confirms by re-publishing `state` |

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
- Until the Pi arrives, development runs Mosquitto on the PC.

---

## 14. Pin and bus map (DOIT ESP32 DevKit V1)

| Function | Pins | Notes |
|---|---|---|
| **I²C bus 0, sensors:** STHS34PF80 (0x5A), INA260 power monitor (0x40), optional TCA9548A (0x70) | SDA **21**, SCL **22** | 400 kHz |
| **I²C bus 1, actuators:** DRV2605L (**0x5A**), PCA9685 (0x40) | SDA **32**, SCL **33** | Separate bus because the DRV2605L and STHS34PF80 share address 0x5A |
| **I²S** to the MAX98357A | BCLK **26**, LRC/WS **25**, DIN **27** | I2S0 |
| **SPI (VSPI)** to the OLED display | SCLK **18**, MOSI **23**, CS **13**, D/C **14**, RST **16** | Write-only, so MISO is unused; 10 MHz to start |
| PIR (the one GPIO sensor) | **35** | Input-only pin; the PIR drives the line |
| Warning-delay knob | **34** | ADC1_CH6 |
| Arm button | **4** | Internal pull-up, active LOW |
| Freeze/page button (removed in v0.7.0) | **17** | Internal pull-up, active LOW |
| Status LED, external / onboard | **19** / **2** | 330 Ω series resistor (~5 mA) |
| Spare | 36, 39 (input-only) | |
| **Avoid** | 0, 5, 12, 15 (strapping), 6–11 (flash) | |

- UART0 is the USB console and log.
- **I²C pull-ups:** each breakout has its own. With several boards on one bus, check the combined pull-up value and cut extra pull-up jumpers if it falls below about 2 kΩ.

---

## 15. Code structure

```
Couch-Keeper/
  CMakeLists.txt  sdkconfig.defaults  partitions.csv   (custom: 2 OTA slots + LittleFS for audio)
  main/app_main.cpp            startup + wiring only
  components/
    bus/          I²C master buses (i2c_master driver), I²S channel setup
    presence/     PresenceSource, PresenceEvent, Aggregator (pure)
    ble_tag/      NimBLE scan, RSSI filter, calibration
    ir_presence/  STHS34PF80 register-level driver
    pir/          GPIO ISR source
    detector/     state machine (pure)
    deterrent/    Deterrent interface + manager; audio (I²S), haptic (DRV2605L), servo (PCA9685)
    ui/           buttons, LEDs, knob
    telemetry/    shared snapshot of all live values (mutex-protected)
    display/      SSD1322 SPI driver, font, dashboard pages, freeze logic
    power/        INA260 driver, brown-out/reset-reason tracking
    storage/      NVS settings
    net/          Wi-Fi, MQTT, SNTP, schedule
  test/host/      detector, aggregator, RSSI filter, knob mapping, melody synth
  server/         docker-compose.yml, mosquitto.conf
  docs/           adr/, hardware/, sound-design.md, couch-layout.md
  .github/        workflows/, PULL_REQUEST_TEMPLATE.md, ISSUE_TEMPLATE/
```

- **Tasks:**
  - the NimBLE host task + `ble_task`, `ir_task`;
  - the PIR interrupt → queue;
  - `detector_task`, `deterrent_task`, `audio_task` (feeds I²S DMA), `ui_task`, `display_task` (~4 Hz), `power_task` (~10 Hz);
  - `net_task` (the MQTT client runs its own task).
  - The task watchdog stays on.
- **Drivers:** we write our own small register-level drivers for the STHS34PF80, DRV2605L, PCA9685, INA260 and SSD1322 to learn I²C and SPI properly. Check the ESP Component Registry first and record in an ADR whether we used a component or wrote our own.
- **Flash:** the 4 MB part needs a custom partition table once Wi-Fi + NimBLE + MQTT/TLS + OTA + audio are all in, because the default 1 MB OTA slots are too small.

---

## 16. Git workflow, releases, CI

- **GitHub flow:** `main` is protected. Work happens on `feat/…`, `fix/…`, `docs/…`, `ci/…`, `chore/…` branches and lands as **squash-merged PRs**.
- **[Conventional Commits](https://www.conventionalcommits.org/)**, e.g. `feat(deterrent): add servo flag twitch`.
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
| **v0.2.0** | **Power rails + debug display:** 5 V main + 3.3 V aux buck, INA260 power monitor, SPI OLED dashboard, freeze/page button, telemetry snapshot | Power design, SPI, I²C, display drivers |
| **v0.3.0** | DRV2605L haptic + PCA9685 servo flag + deterrent manager (power checked on the display) | I²C drivers, actuators |
| **v0.4.0** | IR presence: STHS34PF80 driver + PIR on GPIO; zone tuning with live values on the display | Registers, ISRs, sensor tuning |
| **v0.5.0** | BLE tag: NimBLE scan, RSSI filter, calibration mode (RSSI live on the display) | BLE, signal processing |
| **v0.6.0** | Aggregator + detector FSM (fusion, warning, stand-up cancel, deter rounds, rate limit); arm button, LED, knob, NVS; host tests | State machines, ADC, NVS, unit testing |
| **v0.7.0** | Raspberry Pi broker + Tailscale; device Wi-Fi + MQTT (availability, state, events, commands, **telemetry**); **remove freeze button**, display auto-rotates pages | Networking, MQTT, secrets |
| **v0.8.0** | Android dashboard + notifications, SNTP, bedtime schedule, event history, enclosure v1 | End-to-end IoT |
| **v1.0.0** | OTA, Wi-Fi provisioning, MQTT TLS, watchdog/brown-out review, final enclosure, demo docs | Production hardening |

---

## 18. Shopping list (summary)

The exact part numbers and links are in **[docs/hardware/parts-list.md](docs/hardware/parts-list.md)**.

| Needed by | Parts |
|---|---|
| v0.0.1 | ESP32 DevKit (have) · spare Espressif ESP32-DevKitC · quality breadboard + jumpers · Fluke multimeter |
| v0.1.0 | Adafruit MAX98357A I²S amp · Adafruit 3 W 4 Ω enclosed speaker |
| v0.2.0 | Mean Well 5 V 4 A supply + DC jack terminal · Pololu D24V10F3 3.3 V buck · Adafruit INA260 · Newhaven NHD-3.12-25664UCY2 OLED (+ 2.54 mm headers) · freeze/page pushbutton · capacitors · STEMMA QT/Qwiic cables |
| v0.3.0 | Adafruit DRV2605L · vibration motors · Adafruit PCA9685 · MG90D metal-gear servo |
| v0.4.0 | SparkFun STHS34PF80 Qwiic · SparkFun PIR Breakout (EKMC4607112K) |
| v0.5.0 | IP67 BLE beacon tag (+ spare coin cell, collar holder) |
| v0.6.0 | Panel-mount momentary arm button, LED + bezel, 10 kΩ linear panel pot + knob |
| v0.7.0 | Raspberry Pi 4 (4 GB) + official PSU + case + endurance microSD |
| v0.8.0 | ABS project enclosure, flag material |
| Optional | Logic analyzer · TCA9548A mux + 2nd STHS34PF80 |

---

## 19. Risks and open questions

| Risk | Mitigation |
|---|---|
| BLE RSSI too noisy near the couch | Filtering + hysteresis + fusion with IR; calibration data; optional 2nd scanner later |
| IR zone catches the floor beside the couch | Mounting angle, lens masking, STHS34PF80 thresholds; FUSION requires the tag as well |
| Wi-Fi/BLE radio coexistence drops scan packets | Coexistence enabled, scan window tuning, longer RSSI window |
| Servo/motor brown-out resets the ESP32 | Separate 5 V rail, 3.3 V aux buck, bulk capacitors, sequential actuators, INA260 monitoring, brown-out logging |
| DevKit 3.3 V regulator overloaded | Only the ESP32 and µA-level sensors use it; display, haptic and PCA9685 logic run from the Pololu buck |
| OLED burn-in or light at night | Dims after 30 s, turns off when armed at night; mostly-dark text layout |
| Dog habituates to the deterrent | Vary chimes, keep rounds short, pair with training; review event history |
| Flash space on the 4 MB module | Custom partition table, NimBLE instead of Bluedroid, size reports in CI |
