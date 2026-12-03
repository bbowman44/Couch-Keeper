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
| Main enclosure (ESP32, power rails, amp, speaker, haptic motor, servo flag, OLED display, buttons, LED, knob) | Console table behind the couch, near the corner | Hidden; the power outlet is nearby; the flag pops up above the back line |
| STHS34PF80 | Console table, near the corner, aimed across A and B seats | Angle it slightly down so the floor in front of the couch stays out of view |
| PIR (EKMC) | Chaise end, low, aimed along the approach path | Mask the lens to narrow the cone |
| BLE scanner | The ESP32 itself (central position) | A second scanner node is optional if RSSI coverage is uneven |

Avoid aiming the IR sensors at the windows (sunlight), floor vents, or the ceiling-fan airflow.
