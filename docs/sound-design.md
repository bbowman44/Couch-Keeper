# Sound Design and Dog-Welfare Rules

## Goals
The sounds should be **sudden enough to interrupt** the behaviour and **mild enough never to frighten or hurt**. They should also be distinctive, so the dog learns "couch, then that sound" and chooses his own bed instead.

## Welfare rules (mandatory)
1. **Never continuous.** All sounds are short phrases separated by silence.
2. **Nothing harsh, loud or ultrasonic.** Notes stay roughly within 400 Hz–3 kHz, with smooth attack and release envelopes (no clicks). Volume is capped in software.
3. **Capped:** at most 3 deter rounds per event, at most ~6 events per hour, then notifications only.
4. **Cooldown** of about 30 s after each event.
5. **Escape always works:** the moment he leaves the zone, the sound stops and the all-clear tick plays.
6. **Training:** pair the device with rewards on his own bed. The device interrupts; training teaches.
7. Review the event history weekly. If events don't drop over time, change the approach rather than escalating it.

## Implementation
- Melodies are data: `struct Note { uint16_t hz; uint16_t ms; };` with `0 Hz` meaning a rest.
- Synthesis: a sine or soft-square oscillator with a ~10 ms attack and ~30 ms release envelope, written into I²S DMA buffers (16 kHz, 16-bit mono).
- Later: optional WAV clips stored in a LittleFS partition.

## Catalogue (first draft; tune by ear in v0.1.0)
| Sound | When | Sketch |
|---|---|---|
| **Arm** | Armed | C6 → G6, 120 ms each (rising) |
| **Disarm** | Disarmed | G6 → C6, 120 ms each (falling) |
| **Warning blip** | Every ~1.5 s in WARNING | E6 80 ms, rest 40 ms, E6 80 ms, quiet |
| **All-clear** | Presence ended during WARNING | C6 60 ms, very quiet |
| **Couch-Keeper chime** | Each DETER round | Our own 4–6 note jingle, about 1.5 s, e.g. E6 C6 D6 G5 … G5 D6 E6 C6 |
| **Knob tick** | Delay knob step changed | One 20 ms tick per detent step |
| **Tag alert** | Tag missing or low battery (daytime only) | Two quiet low beeps |
