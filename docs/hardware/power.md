# Power Architecture and Budget

Goal: every part gets clean power, and **the ESP32 never becomes the bottleneck**: no overloaded onboard regulator, no GPIO used as a power source, and no brown-outs when the servo moves.

## Rails
```
 Mean Well GST25A05 (5 V 4 A)
        │
   DC jack → screw terminal ── INA260 (high-side, measures the whole 5 V feed)
        │
        ├── 1000 µF bulk cap ── PCA9685 V+ ── MG90D servo
        ├── 100 µF ─────────── MAX98357A VIN ── speaker
        ├── 100 µF ─────────── HLK-LD2450 radar (5 V)
        ├── ESP32 DevKit VIN ── (onboard AMS1117) ── 3.3 V MCU: ESP32 + INA260 logic
        └── Pololu D24V10F3 ── 3.3 V aux (1 A): OLED · C4001 radar · DRV2605L + motor · PCA9685 logic
 All GND tied at one star point at the terminal block.
```

## Budget (update this at every hardware milestone)
| Load | Rail | Typical | Worst case | Source of figure |
|---|---|---|---|---|
| ESP32 (Wi-Fi + BLE) | 3.3 V MCU | ~130 mA | ~400 mA peaks | ESP32 datasheet (TX peaks) |
| INA260 | 3.3 V MCU | ~1 mA | ~1 mA | TI datasheet |
| **3.3 V MCU total** | DevKit AMS1117 | ~131 mA | ~401 mA | |
| OLED NHD-3.12 | 3.3 V aux | ~60 mA (mostly-dark text) | 255 mA | Newhaven datasheet |
| DFRobot C4001 radar | 3.3 V aux | ~70 mA (estimate) | ~100 mA (estimate) | Not published in what we found: **measure** |
| DRV2605L + ERM motor | 3.3 V aux | 0 | ~120 mA | Motor rating |
| PCA9685 logic | 3.3 V aux | ~10 mA | ~10 mA | NXP datasheet |
| **3.3 V aux total** | Pololu 1 A | ~140 mA | **~485 mA (49 %)** | |
| HLK-LD2450 radar | 5 V | ~90 mA | ~120 mA | Third-party figures: **measure** |
| MAX98357A + 4 Ω speaker | 5 V | ~20 mA | ~650 mA at 3 W (volume is capped well below) | Maxim datasheet |
| MG90D servo | 5 V | ~10 mA | ~700 mA–1 A stall | Typical micro servo |
| **5 V total** (incl. ~355 mA for aux at worst, ~400 mA for the DevKit, ~120 mA LD2450) | Mean Well 4 A | **~0.45 A** | **~2.6 A (65 %)** | |

These are estimates. **Measure them** with the INA260 on the display's Power page and with the multimeter, then replace the "typical" column with real numbers.

## Rules
1. **The DevKit 3V3 pin feeds only the ESP32 and µA-level sensors.** Its AMS1117 linear regulator drops 1.7 V, so at 400 mA it dissipates ~0.7 W and gets hot. Don't add to it.
2. **GPIO pins never power anything.** They carry signals only. Keep each pin under 20 mA (the LED is ~5 mA through 330 Ω).
3. **Actuators run one at a time:** chime → rattle → flag. Amp and servo peaks never overlap.
4. **Decoupling:** 1000 µF at the servo, 100 µF at the amp, 10 µF + 0.1 µF at the aux buck output, short thick 5 V wires (22 AWG or heavier).
5. **USB vs. external 5 V:** check whether the DOIT board has a diode between USB 5 V and VIN. If it doesn't, don't connect both at once while developing. Power the ESP32 from USB and share only GND with the 5 V rail.
6. **I²C pull-ups go to 3.3 V only.** Every I²C breakout must be powered from a 3.3 V rail so its pull-ups don't put 5 V on the ESP32 pins. The MAX98357A's I²S inputs have no pull-ups, so 5 V VIN is safe there.
7. **Monitoring:** brown-out detector enabled. Reset reason and brown-out count are stored in NVS. INA260 min/max/average current shows on the display and in MQTT `telemetry`.
8. **Re-check at every milestone** that adds hardware (PR template checkbox).

## Bring-up order (v0.2.0)
1. Power supply → terminal. Measure 5.0 V with the multimeter, no load.
2. Add the Pololu buck. Measure 3.3 V.
3. Add the INA260 in the 5 V feed. Read voltage and current over I²C; compare with the multimeter.
4. Add the OLED on 3.3 V aux. Watch the current change as more pixels light.
5. Only then connect actuators (v0.3.0), one at a time, watching the Power page.
