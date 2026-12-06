# ADR 0008: ESP-NOW handheld remote

- **Status:** Accepted
- **Date:** 2026-12-05

## Context
Tuning happens at the couch, and walking up to the device to press "freeze" or "arm" puts a person in the radar's view, which spoils the very readings being tuned. The owner has spare ESP32 DOIT DevKits. MQTT and the phone come later (v0.8.0+), and a remote is useful before then.

## Options
| Option | Verdict | Reason |
|---|---|---|
| 433 MHz relay receiver + key fob (e.g. QIACHIP 12 V) | Rejected | Needs a 12 V supply; a mechanical relay just to imitate a button; no acknowledgement; teaches little |
| Wait for MQTT + phone | Rejected as the only path | Comes late in the roadmap; depends on Wi-Fi and a broker |
| **Spare DevKit as an ESP-NOW remote** | **Chosen** | Uses hardware already owned; no router needed; encrypted pairing; acknowledgements; a second firmware app and a real wireless protocol to learn |

## Decision
- Milestone **v0.7.0**, after the basics (v0.6.0) and before the broker and MQTT (v0.8.0).
- The remote sends small versioned messages (`{version, seq, command}`) over **ESP-NOW** with encryption (PMK/LMK), paired by MAC. Commands: arm/disarm toggle, freeze, next page.
- Couch-Keeper feeds received commands into the **same command queue** as the arm button, the serial console and (later) MQTT.
- Once the remote works, the local freeze button is removed.

## Consequences
- Requires a `command/` abstraction in the firmware from v0.6.0 onwards, which also makes MQTT commands simple later.
- ESP-NOW shares the Wi-Fi radio: when Couch-Keeper joins the router in v0.8.0, both boards must be on the router's channel. This is tested then.
- A second app (`remote/`) to build, flash and version; CI builds both.
