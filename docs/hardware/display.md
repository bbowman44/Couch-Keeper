# Debug Display and Freeze Command

> **Update 2026-12-20:** simplified. The OLED is one data readout (armed state, tone data, radar and BLE values, what the code is doing). The freeze button toggles: press to freeze, press again to unfreeze. Multiple pages, the Power page (INA219 dropped), dimming and the serial-console commands are no longer planned.

## Why
Tuning the BLE RSSI thresholds, the radar zones and zone latch, and the detector timings means watching live values **at the couch**, away from the PC's serial monitor. The display shows every live value at once, and the freeze command (button, serial console or remote) holds the screen still long enough to read a fast-changing edge case.

## Display: 2.08" 256×64 SH1122 OLED module
| Spec | Value |
|---|---|
| Size / resolution | 2.08" diagonal, **256 × 64** pixels, 16 grey levels |
| Controller | **SH1122** (Sino Wealth) |
| Interface | **4-wire SPI**, 7-pin module: GND, VCC, SCL (SCK), SDA (MOSI), RES, DC, CS |
| Supply | 3.3 V from the aux regulator (AMS1117). Current isn't published by the seller: **measure it** (budgeted ~200 mA worst case) |
| Text capacity | 6×8 font: **8 lines × 42 chars** (small on a 2.08" panel; read it up close). 8×16 font: 4 lines × 32 chars |

**Before wiring:**
- Check the seller's page or the silkscreen: some SH1122 modules can be set to I²C or SPI with solder jumpers or resistors. Make sure yours is in **4-wire SPI** mode.
- Check whether VCC accepts only 3.3 V or 3.3–5 V. Power it from the **3.3 V aux regulator** either way, never from the DevKit's 3V3 pin.
- Get the **SH1122 datasheet** (command table, display RAM layout, grey-scale) and treat it as the source of truth ([resources](../learning/resources.md#v020-power-rails-and-debug-display)).

## Wiring (VSPI)
| Display | ESP32 | Note |
|---|---|---|
| SCL / SCK | GPIO 18 | |
| SDA / MOSI | GPIO 23 | |
| CS | GPIO 5 | VSPI native CS; idles high, which this strapping pin needs at boot |
| DC | GPIO 14 | Data/command select |
| RES | GPIO 13 | Reset, active LOW |
| VCC / GND | 3.3 V aux / GND | |

Start with the SPI clock at 10 MHz (check the SH1122's maximum in its datasheet). One full 256×64×4-bit frame is 8 KB, about 6.5 ms at 10 MHz.

## Freeze and page commands
"Freeze" and "next page" are **commands**, so they can come from several places ([PLANNING.md §8](../../PLANNING.md#8-debug-display)):
- **Local tactile button on GPIO 39** (bring-up). GPIO 39 is input-only with **no internal pull-up**: add an external **10 kΩ pull-up to 3.3 V**; the button pulls it to GND. Short press = freeze, long press (> 1 s) = next page.
- **Serial console:** type `freeze` or `page` in the `idf.py monitor` session.
- **ESP-NOW remote** (v0.7.0, [ADR 0008](../adr/0008-esp-now-remote.md)). Once it works, the local button is removed.
- **MQTT** (v0.8.0).

While frozen, the screen holds the last snapshot and shows `FROZEN @ hh:mm:ss`. Sensors, detector and logging keep running.

## Pages (256×64, 6×8 font)
**1. Overview** (default)
```
ARMED  FUSION  WARNING  4.0/10s      23:14:05
BLE  raw -58  filt -61  in-60 out-66   NEAR
RAD  T1 x-420 y1830 v0  zone A   hold 2.1s
LAT  zone A  occupied 42s  exit? no  knob 10s
DET  rnd 0/3  ev/h 2/6  cooldown --
NET  RMT ok seq 112  WiFi -62dBm  MQTT ok
PWR  5V 5.02V 0.41A  max 1.9A  BO 0
up 03:12:44   fw v0.2.0          [p1/6]
```
**2. BLE:** raw and filtered RSSI history sparkline, packets/s, last seen, thresholds, tag battery
**3. Radar:** LD2450 targets 1–3 (X/Y mm, speed, zone hit), a small top-down plot of targets over the zone outlines, zone-latch state and why it was last released, frame rate and parse errors
**4. Detector:** state, time in state, dwell/delay timers, last 3 transitions with reasons
**5. Power:** INA219 bus voltage, current, power (now/min/max/avg), brown-out count, last reset reason, free heap
**6. Network / remote:** ESP-NOW last command, sequence, missed/rejected count; later Wi-Fi RSSI, IP, MQTT state, publish/fail counts, uptime

## Firmware design
- `telemetry/`: one `TelemetrySnapshot` struct. Each task writes its own fields under a mutex. Readers copy the whole struct out.
- `display/`: own SH1122 driver (init sequence, column/row window, 4-bit grey framebuffer, DMA SPI transfer), a small bitmap font, page renderers.
- `display_task`: runs at ~4 Hz. If not frozen, copies the snapshot, renders and flushes the active page.
- **Burn-in and night light:** dims after 30 s without a command; turns off while armed at night (Kconfig / MQTT setting); any command wakes it.
