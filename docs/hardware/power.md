# Power Architecture and Budget

> **Update 2026-12-20:** the INA219 was dropped from the plan (owned; optional diagnostic). Rows below that mention it are kept for reference. Brown-outs are caught by the ESP32's brown-out detector and the reset reason logged at boot.

Goal: every part gets clean power, and **the ESP32 never becomes the bottleneck**: no overloaded onboard regulator, no GPIO used as a power source, and no brown-outs when the amp or motor kicks in.

## Rails
```
 Mean Well 5 V ≥ 3 A desktop supply
        │
   DC jack → screw terminal ── INA219 shunt (high-side, measures the whole 5 V feed)
        │
        ├── 100 µF ─────────── MAX98357A VIN ── speaker
        ├── 100 µF ─────────── HLK-LD2450 radar (5 V)
        ├── ESP32 DevKit VIN ── (onboard AMS1117) ── 3.3 V MCU: ESP32 + INA219 logic
        └── AMS1117-3.3 module (fixed 3.3 V linear regulator)
                 └── 3.3 V aux: OLED (SH1122) · DRV2605L + motor
 All GND tied at one star point at the terminal block.
```

## Budget (update this at every hardware milestone)
| Load | Rail | Typical | Worst case | Source of figure |
|---|---|---|---|---|
| ESP32 (Wi-Fi + BLE) | 3.3 V MCU | ~130 mA | ~400 mA peaks | ESP32 datasheet (TX peaks) |
| INA219 | 3.3 V MCU | <1 mA | <1 mA | TI datasheet |
| **3.3 V MCU total** | DevKit AMS1117 | ~131 mA | ~401 mA | |
| OLED 2.08" SH1122 | 3.3 V aux | ~40 mA (mostly-dark text) | ~200 mA (budget) | No seller figure: **measure** |
| DRV2605L + ERM motor | 3.3 V aux | 0 | ~120 mA | Motor rating |
| **3.3 V aux total** | AMS1117 module (800 mA rating) | ~40 mA | **~320 mA** (≈ 0.54 W of heat at worst; ~0.07 W typical) | |
| HLK-LD2450 radar | 5 V | ~90 mA | ~120 mA | Third-party figures: **measure** |
| MAX98357A + 4 Ω speaker | 5 V | ~20 mA | ~650 mA at 3 W (volume is capped well below) | Maxim datasheet |
| **5 V total** (incl. ~320 mA for aux at worst: a linear regulator draws the same current it supplies, ~400 mA for the DevKit, ~120 mA LD2450) | Supply 3 A | **~0.3 A** | **~1.5 A (50 %)** | |

These are estimates. **Measure them** with the INA219 on the display's Power page and with the multimeter, then replace the "typical" column with real numbers.

## Rules
1. **Heat:** a linear regulator burns (5 V − 3.3 V) × current. The aux AMS1117 is a separate part from the DevKit's own one and carries only the OLED and haptic driver, so it stays well within limits; give it some air in the enclosure.
2. **The DevKit 3V3 pin feeds only the ESP32 and µA-level parts.** Its AMS1117 linear regulator drops 1.7 V, so at 400 mA it dissipates ~0.7 W and gets hot. Don't add to it.
3. **GPIO pins never power anything.** They carry signals only. Keep each pin under 20 mA (the LED is ~5 mA through 330 Ω).
4. **Actuators run one at a time:** chime → rattle. Amp and motor peaks never overlap.
5. **Decoupling:** 100 µF at the amp and at the radar, 10 µF + 0.1 µF at the AMS1117 input and output (it needs an output capacitor to stay stable; most modules include one), short thick 5 V wires (22 AWG or heavier).
6. **USB vs. external 5 V:** check whether the DOIT board has a diode between USB 5 V and VIN. If it doesn't, don't connect both at once while developing. Power the ESP32 from USB and share only GND with the 5 V rail.
7. **I²C pull-ups go to 3.3 V only.** Every I²C board must be powered from a 3.3 V rail so its pull-ups don't put 5 V on the ESP32 pins. The MAX98357A's I²S inputs have no pull-ups, so 5 V VIN is safe there.
8. **INA219 shunt:** the usual breakout has a **0.1 Ω (R100)** shunt. The INA219 reads up to ±320 mV across it (PGA ÷8 range), so full scale is **±3.2 A**, about double our worst case ([TI INA219 datasheet](https://www.ti.com/product/INA219)). Its bus-voltage input tops out at 26 V, far above our 5 V.
9. **Monitoring:** brown-out detector enabled. Reset reason and brown-out count are stored in NVS. INA219 min/max/average current shows on the display and in MQTT `telemetry`.
10. **Re-check at every milestone** that adds hardware (PR template checkbox).

## Bring-up order (v0.2.0)
1. Power supply → terminal. Measure 5.0 V with the multimeter, no load.
2. Add the AMS1117-3.3 module. Measure 3.3 V. Touch-test its temperature later under load.
3. Add the INA219 in the 5 V feed. Program its calibration register, read voltage and current over I²C, and compare with the multimeter.
4. Add the OLED on 3.3 V aux. Watch the current change as more pixels light.
5. Only then connect actuators (v0.3.0), one at a time, watching the Power page.
