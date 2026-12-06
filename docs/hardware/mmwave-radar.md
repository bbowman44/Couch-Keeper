# mmWave Radar: Range and Zone Detection

One 24 GHz radar, the **HLK-LD2450**, does the couch sensing ([ADR 0006](../adr/0006-mmwave-radar-detection.md), [ADR 0007](../adr/0007-minimal-hardware-set.md)). The BLE tag ([ble-tag.md](ble-tag.md)) says *it's the dog*. The radar says *where* he is, and the zone latch remembers that he's still there.

| | **HLK-LD2450** (zone tracker) |
|---|---|
| Job | X/Y position and speed of up to 3 targets, zone hits |
| Range / field | ~6 m, azimuth ±60°, pitch ±35° (Hi-Link manual; some sellers claim 8 m) |
| Interface | **UART** 256000 baud, 8N1, binary frames. Also Bluetooth for Hi-Link's phone app |
| Supply | 5 V (logic 3.3 V TTL) |
| Current | ~90–120 mA (third-party figures; **measure it**) |
| ESP32 side | UART2: RX **GPIO 16** ← radar TX, TX **GPIO 17** → radar RX |

> Specs come from vendor pages and manuals found in Dec 2026. Before writing the driver, download the **official manual / serial protocol document** and treat it as the source of truth (see [../learning/resources.md](../learning/resources.md#v040-mmwave-radar)).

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
- **Zone latch:** once a target enters a couch zone, the zone stays *occupied* until a target is seen **leaving** it, the BLE tag goes **away**, or a long safety timeout expires. This covers a dog that lies so still the radar stops reporting him.
- **Hold time:** a gap of up to ~3 s in target reports never counts as an exit, so radar flicker doesn't cancel a warning.

## Bring-up checklist (v0.4.0)
**LD2450 (UART)**
1. First, look at it with Hi-Link's **phone app over the radar's Bluetooth** (see the manual) to see targets live and understand the coordinate system. Sketch rough zone corners while the dog and a person sit on each section.
2. Wire: 5 V, GND, radar TX → GPIO 16, radar RX ← GPIO 17. Configure UART2 at 256000 8N1 with an RX ring buffer and the UART **event queue**.
3. Capture raw bytes and identify the **frame header, 3 target records and footer** from the protocol doc. Decode X/Y (sign-magnitude encoding) and speed.
4. Write a frame parser that resyncs on the header after garbage bytes. Unit-test it on the host with captured frames.
5. Send the **zone-filter** command (enter config mode → set zones → exit). Read the zones back to verify.
6. Firmware polygons + hold time + zone latch (host-tested). Show targets, zone hits and the latch state on the display's Radar page.

**If a still dog is lost (fallback)**
If the "dog lying still 5 min" row shows the latch releasing wrongly and tuning can't fix it, add a DFRobot C4001 (SEN0610) still-presence radar on I²C bus 0 (0x2A, 3.3 V aux). That's a new ADR and a power-budget update.

**Calibration (with the dog and with a person)**

| Position | LD2450 X/Y (mm) | Zone hit | Latch held? | BLE RSSI |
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
- Radar passes through thin plastic, so the radar can sit inside an enclosure with a plastic window (no metal in front of it).
