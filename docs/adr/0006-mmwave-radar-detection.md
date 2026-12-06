# ADR 0006: mmWave radar for range and zone detection (replaces IR + PIR)

- **Status:** Accepted. Supersedes the IR/PIR part of [ADR 0001](0001-detection-method.md). **Narrowed by [ADR 0007](0007-minimal-hardware-set.md):** the C4001 was dropped; the LD2450 + a firmware zone latch remain
- **Date:** 2026-12-05

## Context
ADR 0001 paired the BLE collar tag with an STHS34PF80 IR presence sensor and a Panasonic PIR. Those can only say "a warm body is somewhere in the cone". Zones have to be faked with mounting angle and tape on the lens, and the PIR misses a dog lying still. The owner wants real **range and zone detection** across the whole L-shaped sectional.

## Options
| Option | Verdict | Reason |
|---|---|---|
| STHS34PF80 IR + PIR (previous) | Replaced | No position or distance; zones only by aiming; PIR is motion-only |
| HLK-LD2410C | Not chosen | Distance gates and still presence, but no left/right position, so it can't separate couch sections |
| **HLK-LD2450** | **Chosen: zone tracker** | X/Y + speed for up to 3 targets, ~6 m, ±60°, radar-side zone filter (3 rectangles), UART |
| **DFRobot C4001 (SEN0610)** | **Chosen: still presence + range window** | Detects sitting/sleeping presence, min/max range, I²C (teaches I²C), DFRobot docs |

## Decision
- The **LD2450** on UART2 provides target X/Y and couch-zone hits: chaise, section A, section B.
- The **C4001** on I²C bus 0 confirms still presence within a couch-depth range window.
- **FUSION** = armed AND BLE tag near AND (LD2450 target in a couch zone OR C4001 presence in the range window shortly after a zone entry), with a zone hold time.
- The STHS34PF80, PIR and TCA9548A are dropped. The project no longer has a dedicated GPIO *sensor*. GPIO interrupts are still learned through the arm and freeze buttons.

## Consequences
- **Plus:**
  - Real positions, distances and zones.
  - Still presence is handled.
  - Unaffected by sunlight and temperature.
  - Adds **UART binary-protocol parsing** and point-in-polygon geometry to the learning plan.
- **Minus:**
  - Moving objects (ceiling fan, curtains) create targets and must be kept out of the beam or excluded.
  - The radar must **face** the couch, so the device moves from the console table behind the couch to a spot facing it (see [couch-layout.md](../couch-layout.md)).
  - Higher current (LD2450 on 5 V).
- **Pins:** UART2 takes GPIO 16/17, so the OLED moves to CS 5 / RST 13 and the freeze button to GPIO 39 (external pull-up).
- **Power:** the budget is updated in [power.md](../hardware/power.md).
