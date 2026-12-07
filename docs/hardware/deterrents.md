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
| GAIN | Floating = 9 dB. Lower it later if needed (see the GAIN table in the datasheet) |
| SD (SD_MODE) | Selects the channel. Adafruit's board has a 1 MΩ pull-up that makes it play the (L+R)/2 mix; **check whether this clone has it** |
- ESP-IDF `i2s_std` driver, TX, 16-bit mono, 16 kHz (enough for chimes).
- Volume is capped in software (sample scaling) and never above the configured maximum.

### Bring-up notes (v0.1.0)
- **Solder the header pins first** (your first soldering): flux on the pads, iron at ~350 °C, heat pad and pin together for 2–3 s, feed solder into the joint, not onto the iron. Check each joint is shiny and cone-shaped, with no bridges between pins.
- **Speaker:** the CQRobot speaker has a JST PH2.0 plug. Cut it off and strip the wires for the amp's screw terminal, or use a matching JST socket.
- **Power until v0.2.0:** amp VIN from the DevKit's **VIN** pin (USB 5 V) and GND to GND. Keep the volume low; USB can supply only ~500 mA.
- **If there's no sound:** check SD_MODE first. Per the datasheet's SD_MODE table, a low voltage on that pin means **shutdown**. On a board without the pull-up, tie SD to VIN through a ~1 MΩ resistor for the (L+R)/2 mix, as Adafruit does. Then check BCLK/LRC/DIN pin numbers and that the TX channel is enabled.
- **ESP32 mono quirk:** with 16-bit mono data the original ESP32 swaps every two samples on the line (see the note under the mono tables in the ESP-IDF I2S docs). A tone may still sound fine, but know where to look if a melody sounds wrong.
- **GPIO 25 and 26** are also the ESP32's DAC pins; that doesn't matter here because the I2S driver takes them over.

## Vibration: DRV2605L (I²C bus 0, 0x5A)
- ERM mode, with a DIYables 1030 coin motor (10 × 3 mm, 3 V) on the motor terminals.
- Uses the built-in effect library, e.g. soft "strong click", "buzz" or "ramp up" effects. Exact IDs are chosen in v0.3.0.
- Mount the motor firmly against the inside wall of the enclosure so the whole box buzzes and rattles a little.
- Warning stage: one short soft pulse. Deter round: a ~0.5 s buzz sequence.

## Deter round (summary)
`chime (~1.5 s) → haptic rattle (~0.5 s) → 3 s pause`. At most 3 rounds, at most ~6 events per hour, then a cooldown.
