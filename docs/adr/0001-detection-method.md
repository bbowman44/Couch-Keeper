# ADR 0001: Detection method (BLE collar tag + IR presence)

- **Status:** Accepted. The IR/PIR choice is **superseded by [ADR 0006](0006-mmwave-radar-detection.md)** (mmWave radar); the BLE tag decision still stands
- **Date:** 2026-12-03

## Context
We need to detect that **the dog** (large, 50+ lb) is **on or at** a big L-shaped sectional: a chaise, a 2-cushion section and a 3-cushion section, with 6–6.5" cushions. The detection has to:
- not fire when a person sits down,
- be modular (not depend on covering every square inch of the couch),
- teach common embedded interfaces.

The device is armed mainly at bedtime.

## Options considered
| Option | Verdict | Reason |
|---|---|---|
| Pressure mats under every cushion | Rejected | Too much surface to cover on a 6-cushion sectional, not modular, can't tell dog from person, durability concerns |
| LF (125 kHz) / HF (13.56 MHz) RFID | Rejected | Read range is 2–10 cm, which can't get through 6" cushions to a collar |
| UHF passive RFID | Rejected | Expensive readers, body detuning, fuzzy read-zone edge |
| Collar magnet + magnetometer | Rejected | The field falls off with distance cubed, so it can't be detected through cushions across a big couch |
| Load cells (weight) | Rejected | A 50+ lb dog overlaps with children and light adults; heavy wiring |
| mmWave radar | Not chosen | Can't tell dog from person by itself; adds a UART device we don't need yet |
| **BLE beacon tag on the collar** | **Chosen** | Identifies *the dog*, cheap, coin cell lasts a long time, on-chip radio |
| **STHS34PF80 IR presence (I²C)** | **Chosen** | Detects a warm body *still or moving* in an aimed zone; configurable thresholds; I²C |
| **Panasonic EKMC PIR (GPIO)** | **Chosen, secondary** | Second approach angle; the project's single GPIO sensor, kept for learning interrupts |

## Decision
Combine the signals in a **FUSION** rule: tag RSSI above a threshold **and** IR presence or motion in the couch zone, while armed. The modes `BLE_ONLY`, `IR_ONLY` and `ANY` stay available for tuning or fallback.

## Consequences
- **Plus:**
  - People without the tag never trigger it.
  - Nothing needs to go under the cushions.
  - The sensors mount in 1–2 spots.
- **Minus:**
  - BLE RSSI is noisy, so it needs filtering, hysteresis and calibration.
  - The tag battery has to be maintained (alerts cover this).
  - Wi-Fi and BLE share one radio, so coexistence has to be tuned.
- **Fallback:** if RSSI can't separate "near the couch" from "elsewhere", lean on IR plus a tighter zone, or add a second scanner node.
