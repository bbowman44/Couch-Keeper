# IR Presence Sensing

## STHS34PF80: the main IR sensor (I²C bus 0)
- Board: SparkFun Human Presence and Motion Sensor – STHS34PF80 (Qwiic), SEN-22494.
- I²C address **0x5A** (fixed). It runs on the 3.3 V Qwiic bus.
- Outputs: **presence** flag (a still warm body), **motion** flag, **ambient-shock** flag (fast ambient changes, e.g. a heater turning on), and object/ambient temperature data.
- Configurable: output data rate, averaging, presence/motion thresholds and hysteresis, low-pass filters.
- Field of view is about 80°. Range depends on the size of the warm body. Expect a few metres for a large dog; measure it during v0.4.0.

### Bring-up checklist (v0.4.0)
1. Run an I²C scan on bus 0 and confirm 0x5A answers.
2. Read the `WHO_AM_I` register and check it against the datasheet value.
3. Configure the ODR (start at 1–4 Hz) and averaging. Enable embedded functions (presence, motion).
4. Poll the status/function-status registers and log the flags plus raw TPRESENCE/TMOTION values.
5. Tune the thresholds with the dog on the couch, on the floor beside it, and absent.
6. Optional: route the INT pin to a spare GPIO for interrupt-driven reads. This is an interrupt *line*, not an extra sensor.

## Panasonic EKMC PIR: the one GPIO sensor
- Board: SparkFun PIR Breakout – 170 µA (EKMC4607112K), SEN-17372. Up to **5 m**, 90°×90°.
- Wire it to **GPIO 35** (input-only). The PIR drives the output, so no pull-up is needed. Power it from 3.3 V.
- Firmware: a GPIO interrupt on both edges sends the event to a queue, and `PirSource` emits a `PresenceEvent`.
- **Motion only:** the output drops when the dog lies still. Treat it as an "approach" signal, not "still there".
- **Narrowing the cone:** put opaque tape over part of the Fresnel lens so it only sees the approach path.

## Placement
See [../couch-layout.md](../couch-layout.md).
- **STHS34PF80:** on the console table behind the couch or low on a side wall, aimed **across the seats**, angled slightly down so the floor in front of the couch is outside the cone.
- **PIR:** at the chaise end, covering the approach from that side.
- Keep both sensors away from heater vents, direct sunlight from the windows, and the ceiling-fan airflow. These cause false triggers.

## Expansion
Need full coverage of the L-shape? Add a second STHS34PF80 behind an **Adafruit TCA9548A** I²C mux (0x70) on bus 0, since both sensors are fixed at 0x5A.
