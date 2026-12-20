# ADR 0007: Minimal hardware set

> **Update 2026-12-20:** the INA219, the warning-delay potentiometer and the status LEDs were dropped. The armed state shows on the OLED and the warning delay is a firmware setting. See [parts-list.md](../hardware/parts-list.md).

- **Status:** Accepted. Narrows [ADR 0006](0006-mmwave-radar-detection.md) (drops the C4001) and updates [ADR 0003](0003-bus-first-hardware.md) and [ADR 0004](0004-debug-display-and-power-monitoring.md).
- **Date:** 2026-12-05

## Context
Before ordering, the owner reviewed the parts list for redundancy and cost. The goal is the **smallest set of parts that does the job well**, still with quality parts and still covering I²C, I²S, SPI and UART for learning. Nothing had been ordered yet, so changing now costs nothing.

## Decision
| Area | Before | Now | Why |
|---|---|---|---|
| Couch sensing | LD2450 + C4001 | **LD2450 only** | The LD2450 gives position and zones. A **zone latch** (occupied until an exit is seen or the tag leaves) plus the BLE tag covers a dog lying still. The C4001 is the fallback if calibration shows otherwise |
| PIR | Considered as a cheap extra | **Dropped** | The radar already sees motion, with position |
| Movement deterrent | PCA9685 + MG90D servo flag | **Dropped** | Chime + vibration is enough; fewer moving parts and a smaller power budget |
| Power monitor | Adafruit INA260 | **INA219 breakout** (0.1 Ω shunt, ±3.2 A) | Cheap, common, available quickly; enough range for ~1.5 A worst case. Needs its calibration register programmed (extra I²C learning). An INA219 module was considered first and swapped for the INA219, whose standard shunt fits without checking markings |
| Debug display | Newhaven NHD-3.12 (SSD1322) | **2.08" 256×64 SH1122 SPI module** | Same resolution and grey levels, quicker to get, cheaper. Smaller text |
| I²C buses | Two (sensors / actuators) | **One** (INA219 0x40, DRV2605L 0x5A) | No address clash any more and few devices; GPIO 32/33 freed |
| Main supply | 5 V 4 A | **5 V ≥ 3 A** (the 4 A Mean Well is kept) | Worst case drops from ~2.6 A to ~1.5 A |
| 3.3 V aux regulator | Pololu D24V10F3 buck | **AMS1117-3.3 module** (fixed, linear) | Available on Amazon with the rest of the order; fixed output can't drift. Only ~320 mA worst case, so ~0.5 W of heat is acceptable. An adjustable LM2596 was rejected |
| Freeze button | Dedicated button until MQTT | **Freeze command** from a button, the serial console, then the ESP-NOW remote ([ADR 0008](0008-esp-now-remote.md)) | Test from across the room without walking into the radar's view |
| BLE tag | Commercial beacon | Commercial beacon (unchanged). **Not** the owner's Samsung SmartTag2 | SmartTags rotate their address and encrypt their broadcasts; power and interval aren't configurable |

## Consequences
- **Plus:** about $145–175 left to buy instead of ~$445–520; simpler wiring, power and firmware; one radar driver instead of two.
- **Minus:**
  - The still-dog case now rests on firmware (the zone latch), so it must be tested carefully in calibration.
  - The SH1122 needs its own driver, written from the SH1122 datasheet.
  - A clone INA219 board's accuracy depends on the seller; calibrate it against the multimeter.
- The C4001 (I²C 0x2A) and a second I²C bus on GPIO 32/33 remain open as upgrades without a redesign.
