# Couch Layout and Sensor Placement

## The couch
A large light-grey L/U-shaped sectional with 6 removable seat cushions (6–6.5" thick) and loose back pillows:

```
   window wall / console table behind
 ┌──────────────────────────┬─────────────────────────────┐
 │  Section A               │  Section B                  │
 │  [A1]   [A2]   (corner)  │  [B1]     [B2]     [B3]     │
 └────┬─────────────────────┴─────────────────────────────┘
      │ Chaise
      │ [C1]
      │
      └──  (open end, faces the room)
            coffee table in the middle
```

| Zone | Cushions |
|---|---|
| C1 | Chaise (1 long cushion) |
| A1–A2 | 2-cushion section |
| B1–B3 | 3-cushion section |

The dog doesn't use the back pillows, so only the seat area needs coverage.

## Device and sensor placement (initial; refine in v0.4.0)
| Item | Location | Notes |
|---|---|---|
| Main enclosure (ESP32, power rails, amp, speaker, haptic motor, servo flag, OLED display, buttons, LED, knob) **with both radars behind a plastic window** | On a shelf or wall mount **facing the couch**, roughly centred on the L, ~1–1.5 m high | The radars must face the couch; the flag and speaker face the dog too. Needs an outlet nearby |
| HLK-LD2450 (zones) | Inside the enclosure, front face, tilted slightly down | All three sections must fit inside ±60°; set zones from calibration |
| DFRobot C4001 (range) | Next to the LD2450, same direction | Range window = couch depth. Keep I²C wiring short (< 30 cm). If a radar must sit away from the board, use UART instead of I²C |
| BLE scanner | The ESP32 itself (central position) | A second scanner node is optional if RSSI coverage is uneven |

Keep the **ceiling fan**, curtains and plants out of the radar beam (moving objects become radar targets), or exclude them with zones.
