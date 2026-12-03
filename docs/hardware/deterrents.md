# Deterrents: audio, vibration, servo flag

All three implement the `Deterrent` interface and are driven by the deterrent manager. Every one of them follows the welfare rules in [../sound-design.md](../sound-design.md).

## Power architecture
```
Mean Well GST25A05 (5 V 4 A) ──► DC jack terminal ──┬── 1000 µF bulk capacitor
                                                    ├── PCA9685 V+ (servo power)
                                                    ├── MAX98357A VIN
                                                    ├── DRV2605L VIN (motor power)
                                                    └── ESP32 DevKit 5V/VIN pin
All grounds tied together (star point at the terminal block).
I²C / I²S logic stays at 3.3 V (ESP32 side).
```
- **Never** power the servo or motor from the ESP32's 3.3 V regulator.
- Brown-out symptoms: random resets when the servo moves. Fixes: the bulk capacitor, short thick power wires, and the reset reason logged at boot.
- While developing on USB only, keep the servo and motor **disconnected**.
- Before plugging USB into the ESP32 while the external 5 V is also feeding its VIN pin, check the DOIT board's schematic for a protection diode between USB 5 V and VIN. If there isn't one, power the ESP32 from USB only during development. Keep the 5 V rail for the actuators and share only GND.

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

## Vibration: DRV2605L (I²C bus 1, 0x5A)
- ERM mode, with the Adafruit 10 mm vibrating disc motor on the motor terminals.
- Uses the built-in effect library, e.g. soft "strong click", "buzz" or "ramp up" effects. Exact IDs are chosen in v0.2.0.
- Mount the motor firmly against the inside wall of the enclosure so the whole box buzzes and rattles a little.
- Warning stage: one short soft pulse. Deter round: a ~0.5 s buzz sequence.

## Movement: PCA9685 + MG90D servo (I²C bus 1, 0x40)
- 50 Hz PWM; pulse width about 1.0–2.0 ms mapped to the servo angle (calibrate the end stops).
- A light flag or pinwheel on the horn pokes up through a slot in the enclosure.
- **Deter motion:** pop up (about 90° in ~150 ms), twitch ±15° twice, hold 0.5 s, retract.
- Limits enforced in firmware: maximum angle, maximum duty time per hour, and the flag always returns to rest.
- The flag must never be able to touch the dog. Check the clearance when mounting.

## Deter round (summary)
`chime (~1.5 s) → haptic rattle (~0.5 s) → flag pop-up + 2 twitches + retract → 3 s pause`. At most 3 rounds, at most ~6 events per hour, then a cooldown.
