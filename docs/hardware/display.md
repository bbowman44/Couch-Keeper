# Debug Display and Freeze Button

## Why
Tuning the BLE RSSI thresholds, the radar zones and range windows, and the detector timings means watching live values **at the couch**, away from the PC's serial monitor. The display shows every live value at once, and the freeze button holds the screen still long enough to read a fast-changing edge case.

## Display: Newhaven NHD-3.12-25664UCY2
| Spec | Value |
|---|---|
| Size / resolution | 3.12" diagonal, **256 × 64** pixels, yellow, 16 grey levels |
| Controller | SSD1322 |
| Interface | **4-wire SPI** (the module also supports parallel modes, which we don't use) |
| Supply | 3.0–3.3 V. Display current ~146 mA typical at 50 % pixels on, ≤ 255 mA max at 100 % on; logic ~5 mA (datasheet) |
| Text capacity | 6×8 font: **8 lines × 42 chars**. 8×16 font: 4 lines × 32 chars |

**Before wiring:**
- Check the datasheet's interface-selection section and set the module's **BS0/BS1** jumpers or resistors for **4-wire SPI**. Some units ship set for parallel.
- Solder a 2.54 mm header to the 20-pin connector.
- Power the module from the **3.3 V aux buck**, never from the DevKit's 3V3 pin. At up to ~255 mA it would overload the DevKit regulator together with the ESP32's own draw.

**Plug-and-play alternative:** the [Adafruit Grayscale 1.5" 128×128 OLED, SSD1327, STEMMA QT, PID 4741](https://www.adafruit.com/products/4741). It's smaller (16 lines × 21 chars) and has I²C/SPI with no jumper work. If you use it, drive it over SPI, because full-frame updates over I²C slow down the sensor bus.

## Wiring (VSPI)
| Display | ESP32 | Note |
|---|---|---|
| SCLK | GPIO 18 | |
| SDIN (MOSI) | GPIO 23 | |
| CS | GPIO 5 | VSPI native CS; idles high, which this strapping pin needs at boot |
| D/C | GPIO 14 | Data/command select |
| RES | GPIO 13 | Reset, active LOW |
| VDD / VSS | 3.3 V aux / GND | |

Start with the SPI clock at 10 MHz. One full 256×64×4-bit frame is 8 KB, about 6.5 ms at 10 MHz.

## Freeze / page button (GPIO 39)
- GPIO 39 is input-only with **no internal pull-up**: add an external **10 kΩ pull-up to 3.3 V**. The button pulls it to GND.
- **Short press:** toggles freeze. The screen holds the last snapshot and shows `FROZEN @ hh:mm:ss`. Sensors, detector, logging and MQTT keep running.
- **Long press (> 1 s):** moves to the next page.
- **Removed in v0.7.0**, once MQTT carries the same telemetry. After that, pages auto-rotate every ~5 s, and a long press on the arm button moves to the next page.

## Pages (256×64, 6×8 font)
**1. Overview** (default)
```
ARMED  FUSION  WARNING  4.0/10s      23:14:05
BLE  raw -58  filt -61  in-60 out-66   NEAR
RAD  T1 x-420 y1830 v0  zone A   hold 2.1s
C40  pres 1  dist 1.9m  win 1.2-2.6m knob 10s
DET  rnd 0/3  ev/h 2/6  cooldown --
NET  WiFi -62dBm  MQTT ok  192.168.1.42
PWR  5V 5.02V 0.41A  max 1.9A  BO 0
up 03:12:44   fw v0.2.0          [p1/6]
```
**2. BLE:** raw and filtered RSSI history sparkline, packets/s, last seen, thresholds, tag battery
**3. Radar:** LD2450 targets 1–3 (X/Y mm, speed, zone hit), a small top-down plot of targets over the zone outlines, frame rate and parse errors; C4001 presence, distance and range window
**4. Detector:** state, time in state, dwell/delay timers, last 3 transitions with reasons
**5. Power:** INA260 bus voltage, current, power (now/min/max/avg), brown-out count, last reset reason, free heap
**6. Network:** Wi-Fi RSSI, IP, MQTT state, publish/fail counts, uptime

## Firmware design
- `telemetry/`: one `TelemetrySnapshot` struct. Each task writes its own fields under a mutex. Readers copy the whole struct out.
- `display/`: own SSD1322 driver (init sequence, column/row window, 4-bit grey framebuffer, DMA SPI transfer), a small bitmap font, page renderers.
- `display_task`: runs at ~4 Hz. If not frozen, copies the snapshot, renders and flushes the active page.
- **Burn-in and night light:** dims after 30 s without a button press; turns off while armed at night (Kconfig / MQTT setting); any button press wakes it.
