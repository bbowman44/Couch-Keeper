# Couch-Keeper

An ESP32 device that keeps a large dog off the couch at night, using a BLE collar tag and a 24 GHz mmWave radar.

**Status:** planning complete; firmware development starting at v0.0.1. Progress is tracked in [CHECKPOINTS.md](CHECKPOINTS.md).

## Overview

When the device is armed, it watches the couch for the dog:

1. A **BLE beacon** on the collar identifies the dog and shows when he is nearby.
2. An **HLK-LD2450 mmWave radar** tracks positions in three couch zones, so a person sitting down does not trigger it.
3. When both agree, the device plays a **gentle warning chime**. If the dog stays, it moves to a short, capped deterrent: a chime and a **vibration rattle**.
4. A handheld **ESP-NOW remote** arms the device and controls the debug display. Events are later reported to an **Android phone over MQTT**.

All deterrents follow strict dog-welfare rules: no continuous or harsh sound, capped rounds, rate limits and a cooldown ([sound-design.md](docs/sound-design.md)).

## Hardware

| Function | Part | Interface |
|---|---|---|
| Microcontroller | ESP32 DOIT DevKit V1 (ESP32-WROOM-32) | — |
| Dog identification | Blue Charm BC04P BLE beacon | BLE (on-chip) |
| Couch zones | Hi-Link HLK-LD2450 24 GHz radar | UART |
| Chimes | MAX98357A amplifier + 3 W speaker | I²S |
| Vibration | DRV2605L haptic driver + ERM motor | I²C |
| Debug display | 2.08" 256×64 SH1122 OLED | SPI |
| Power monitoring | INA219 on the 5 V rail | I²C |
| Remote | Second ESP32 DevKit | ESP-NOW |

Full list: [docs/hardware/parts-list.md](docs/hardware/parts-list.md). Pin map and power budget: [PLANNING.md](PLANNING.md).

## Software

- **ESP-IDF** with FreeRTOS, written in **C++23** (C17 where C APIs are wrapped)
- Register-level drivers written for each peripheral, covering I²C, I²S, SPI and UART
- Pure-logic detector, zone latch and filters with host unit tests
- Conventional Commits, SemVer releases, CI builds and Architecture Decision Records

## Documentation

| Document | Contents |
|---|---|
| [PLANNING.md](PLANNING.md) | Design, architecture, pin map and roadmap |
| [CHECKPOINTS.md](CHECKPOINTS.md) | Progress and the next step |
| [docs/hardware/](docs/hardware/) | Radar, BLE tag, deterrents, display and power |
| [docs/adr/](docs/adr/) | Architecture Decision Records |
| [docs/learning/](docs/learning/) | Reading list and learning journal |
| [docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md) | How AI tools may be used in this project |

## Development approach

Couch-Keeper is a learning project for embedded and IoT development. All project code is written by the owner. AI assistants are used only to explain concepts, cite documentation and review code, as set out in the [learning policy](docs/LEARNING-POLICY.md).

## Building

Build instructions will be added in v0.0.1, together with the pinned ESP-IDF version.
