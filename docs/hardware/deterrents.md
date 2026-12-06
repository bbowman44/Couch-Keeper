# Deterrents: audio and vibration

Both implement the `Deterrent` interface and are driven by the deterrent manager. Both follow the welfare rules in [../sound-design.md](../sound-design.md). The servo flag was dropped ([ADR 0007](../adr/0007-minimal-hardware-set.md)): chime + vibration is enough.

## Power
The full architecture and current budget are in **[power.md](power.md)**. In short:
- **5 V main** (Mean Well, measured by the INA219) feeds the MAX98357A VIN and the ESP32 DevKit VIN.
- **3.3 V aux** (AMS1117-3.3 regulator) feeds the DRV2605L and its motor, and the OLED. The DRV2605L's I²C pull-ups then sit at 3.3 V, which is safe for the ESP32.
- **Never** power the motor from the ESP32's 3.3 V regulator or a GPIO pin.
- Brown-out symptoms: random resets when the amp or motor kicks in. Fixes: decoupling capacitors, short thick power wires, and the reset reason logged at boot.
- Before plugging USB into the ESP32 while the external 5 V is also feeding its VIN pin, check the DOIT board's schematic for a protection diode between USB 5 V and VIN. If there isn't one, power the ESP32 from USB only during development, keep the 5 V rail for the other parts, and share only GND.

## Audio: MAX98357A (I²S)
| Amp pin | ESP32 |
|---|---|
| BCLK | GPIO 26 |
| LRC (WS) | GPIO 25 |
| DIN | GPIO 27 |
| VIN / GND | 5 V / GND |
| GAIN | Leave floating (9 dB). Lower it later if needed |
| SD | Leave floating (mono L+R average) |
- ESP-IDF `i2s_std` driver, TX, 16-bit mono, 16 kHz (enough for chimes).
- Volume is capped in software (sample scaling) and never above the configured maximum.

## Vibration: DRV2605L (I²C bus 0, 0x5A)
- ERM mode, with the Adafruit 10 mm vibrating disc motor on the motor terminals.
- Uses the built-in effect library, e.g. soft "strong click", "buzz" or "ramp up" effects. Exact IDs are chosen in v0.3.0.
- Mount the motor firmly against the inside wall of the enclosure so the whole box buzzes and rattles a little.
- Warning stage: one short soft pulse. Deter round: a ~0.5 s buzz sequence.

## Deter round (summary)
`chime (~1.5 s) → haptic rattle (~0.5 s) → 3 s pause`. At most 3 rounds, at most ~6 events per hour, then a cooldown.
