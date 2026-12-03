# ADR 0002: Arm/disarm control

- **Status:** Accepted
- **Date:** 2026-12-03

## Context
The device is armed at bedtime and disarmed during the day. Later it will also be armed and disarmed from the phone over MQTT, and possibly on a schedule.

## Options
- **Latching toggle switch:** its physical position *is* the state. Once the phone or the schedule can change the state too, the switch can be "on" while the device is disarmed, which is confusing.
- **Momentary button + status LED + state saved in NVS:** the button toggles, the LED shows the truth, and the phone and schedule change the same stored state.

## Decision
Use a momentary panel button on GPIO 4 with an external status LED (GPIO 19, mirrored on GPIO 2). The armed state is kept in NVS so it survives a reboot. Pressing the button during WARNING or DETER disarms immediately.

## Consequences
- There is one source of truth for the state, and any input can change it.
- Every state change gets an arm or disarm chime, so the change can be heard.
- We need a debounce routine, and maybe a long-press action later (for example, entering calibration mode).
