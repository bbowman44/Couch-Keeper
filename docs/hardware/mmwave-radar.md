# mmWave Radar: Range and Zone Detection

Two 24 GHz radars do the couch sensing. The BLE tag ([ble-tag.md](ble-tag.md)) says *it's the dog*. The radars say *where* he is and *whether he's still there*.

| | **HLK-LD2450** (zone tracker) | **DFRobot C4001, SEN0610** (presence + range) |
|---|---|---|
| Job | X/Y position of up to 3 targets, zone hits | Still presence (sitting/sleeping) + distance in a range window |
| Range / field | ~6 m, azimuth ±60°, pitch ±35° (Hi-Link manual; some sellers claim 8 m) | Presence ~8 m, motion ~12 m, beam 100°×80° (DFRobot) |
| Interface | **UART** 256000 baud, 8N1, binary frames | **I²C** 0x2A (or UART 9600) |
| Supply | 5 V (logic 3.3 V TTL) | 3.3 V or 5 V. We use **3.3 V aux** so its I²C pull-ups stay at 3.3 V |
| Current | ~90–120 mA (third-party figures; **measure it**) | Not published in what we found; **measure it** (budgeted at ~100 mA) |
| ESP32 side | UART2: RX **GPIO 16** ← radar TX, TX **GPIO 17** → radar RX | I²C bus 0: SDA **21**, SCL **22** |

> Specs come from vendor pages and manuals found in Dec 2026. Before writing drivers, download each **official datasheet / protocol document** and treat it as the source of truth (see [../learning/resources.md](../learning/resources.md#v040-mmwave-radar)).

## How the zones map to the couch
```
                 radar on the wall facing the couch (≈1–1.5 m high, tilted slightly down)
                                   ▼   (X = left/right, Y = distance, mm)
   ┌──────────── Zone A ─────────────┬────────────── Zone B ───────────────┐
   │ A1      A2      (corner)        │  B1        B2        B3             │
   └───┬─────────────────────────────┴─────────────────────────────────────┘
       │ Zone C (chaise C1)
       └──
```
- **LD2450 radar-side filter:** 3 rectangles in include mode, one per section. The command for this is in the Hi-Link protocol doc.
- **Firmware zones (our own code):** the same areas stored as **polygons** in NVS. A point-in-polygon test runs on every target, so we can handle the L-shape exactly, log which zone was hit, and change zones without re-sending radar commands. This is a geometry learning task (ray-casting algorithm).
- **C4001 range window:** min/max distance set to just in front of and just behind the seats, so someone walking past behind the radar's view doesn't count.
- **Hold time:** a zone stays "occupied" for ~3 s after the last target report, so radar flicker doesn't cancel a warning. The C4001's still-presence and the BLE tag keep it occupied while the dog lies still.

## Bring-up checklist (v0.4.0)
**LD2450 (UART)**
1. Optional: first, look at it with the vendor's PC tool or phone app through a USB-to-TTL adapter, to see targets and understand the coordinate system.
2. Wire: 5 V, GND, radar TX → GPIO 16, radar RX ← GPIO 17. Configure UART2 at 256000 8N1 with an RX ring buffer and the UART **event queue**.
3. Capture raw bytes and identify the **frame header, 3 target records and footer** from the protocol doc. Decode X/Y (sign-magnitude encoding) and speed.
4. Write a frame parser that resyncs on the header after garbage bytes. Unit-test it on the host with captured frames.
5. Send the **zone-filter** command (enter config mode → set zones → exit). Read the zones back to verify.
6. Firmware polygons + hold time. Show targets and zone hits on the display's Radar page.

**C4001 (I²C)**
1. Run an I²C scan on bus 0 and confirm 0x2A answers.
2. From the DFRobot wiki/library docs, learn the register/command set for mode (presence vs speed/distance), detection range min/max, sensitivity and trigger delay.
3. Read presence + distance. Set the range window to couch depth. Check that it holds presence while someone sits still for 5 minutes.

**Calibration (with the dog and with a person)**

| Position | LD2450 X/Y (mm) | Zone hit | C4001 presence / distance | BLE RSSI |
|---|---|---|---|---|
| Dog on chaise (C1) | | | | |
| Dog on section A | | | | |
| Dog on section B | | | | |
| Dog lying still 5 min on couch | | | | |
| Dog on floor in front of couch | | | | |
| Person on couch (no tag) | | | | |
| Ceiling fan on, room empty | | | | |

## Mounting and interference
- Mount it on the wall **facing** the couch, roughly centred on the L, so all three sections fit inside ±60°. Pointing it through the couch back works worse (foam and frame absorb and reflect).
- **Moving things make radar targets:** the ceiling fan, curtains in HVAC airflow, plants, even the robot vacuum. Keep them out of the beam, or use exclusion zones. In FUSION mode they're ignored anyway unless the tag is near.
- Don't let the two radars stare straight at each other at close range. Mount them side by side, facing the same way.
- Radar passes through thin plastic, so the radars can sit inside an enclosure with a plastic window (no metal in front of them).
