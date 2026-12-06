# Parts List: the minimal kit

This is the **minimal set** that does the job ([ADR 0007](../adr/0007-minimal-hardware-set.md)):
- the BLE collar tag says *it's the dog*;
- one **HLK-LD2450** radar says *he's on the couch*;
- a gentle **chime + vibration** deter him;
- an OLED shows live values for tuning.

Parts are bought from **DigiKey** (authorized distributor) and **Amazon** (only from the brand's own storefront or a well-reviewed seller showing the exact part number). Prices are approximate USD.

> **Before ordering:** open each link and check the part number, stock and price. Items marked ✅ had their product ID checked against the vendor's page while this plan was written (Dec 2026).

## How to use this checklist
| Mark | Meaning |
|---|---|
| `- [x] … (have)` | Already owned |
| `- [ ] … (in cart)` | In a cart, **not ordered yet** |
| `- [ ] …` | Still to find or add to a cart |
| `- [x] … (ordered 2026-12-10)` → `(arrived 2026-12-14)` | Ordered, then received |

- Tick boxes straight on GitHub, or tell an AI session "I ordered X, Y, Z" and it will update this file.
- AI sessions read this file to know what hardware you have before planning a step.

Each line reads: **qty × part** · vendor / P/N · ≈ $ · why.

## Core: board, bench tools, consumables (v0.0.1)
- [x] 3 × **ESP32 DOIT DevKit V1** (ESP32-WROOM-32) · — · have · One is Couch-Keeper; one becomes the **ESP-NOW remote** (v0.7.0); one is a spare
- [x] Breadboard · — · have (assumed; the BB830 was marked redundant) · Use a good one: cheap breadboards cause phantom bugs
- [x] Jumper wire kit (M-M / M-F) · — · have
- [x] Multimeter (AstroAI AM33D) · — · have · Fine for 5 V work: continuity, voltage, current
- [x] Electrolytic capacitor kit (incl. 100 µF and 1000 µF 16 V) + 0.1 µF ceramics · — · have · Decoupling for the amp, the aux buck and the LD2450
- [x] Resistor kit (incl. 330 Ω for the LED, 10 kΩ for the freeze-button pull-up) · — · have
- [ ] Soldering iron + solder (e.g. **Pinecil** or **Hakko FX-888D**), if you don't have one · Amazon (Pine64 / Hakko storefront), DigiKey · 25–100 · The Adafruit breakouts ship with **loose headers you solder on**

## Audio: gentle chimes (v0.1.0)
- [ ] 1 × **Adafruit I2S 3W Class D Amplifier Breakout – MAX98357A** ✅ (in cart) · [Adafruit 3006](https://www.adafruit.com/product/3006), DigiKey · 6 · I²S digital audio, mono, filterless. Runs from 5 V
- [ ] 1 × **Adafruit Mono Enclosed Speaker – 3W 4 Ohm** (in cart) · Adafruit 3351, DigiKey · 4 · Enclosed, so its sound is softer and fuller than a bare cone or piezo

## Power rails and debug display (v0.2.0)
See [power.md](power.md) and [display.md](display.md). Without the servo, the worst case is about **1.5 A**, so a 5 V **3 A** supply is plenty.

- [ ] 1 × **Mean Well 5 V ≥ 3 A desktop supply**, 2.1 mm barrel, center-positive (e.g. **GST18A05-P1J** 3 A or **GST25A05-P1J** 4 A, whichever DigiKey has in stock) · DigiKey · 12–15 · Regulated, certified main supply
- [ ] 1 × **Female DC power adapter – 2.1 mm jack to screw terminal** (in cart) · Adafruit 368, DigiKey · 2 · Brings the 5 V rail onto the breadboard or enclosure
- [ ] 1 × **3.3 V 1 A step-down regulator**: **Pololu D24V10F3** ✅ ([Pololu 2830](https://www.pololu.com/product/2830), also on DigiKey), or a drop-in **Traco TSR 1-2433** / **RECOM R-78E3.3-1.0** (DigiKey) · 6–13 · Dedicated 3.3 V aux rail for the OLED and haptic driver, so the DevKit regulator only powers the ESP32
- [ ] 1 × **INA226 power-monitor module** (e.g. GODIYMODULES "INA226 0-36V 20A" on Amazon) · Amazon · 6–10 · I²C voltage/current/power on the 5 V feed. **Check the shunt resistor marking: R010 (10 mΩ, ~8 A max) or R002 (2 mΩ, ~40 A max). Don't use an R100 (0.1 Ω) module: it tops out at ~0.8 A**
- [ ] 1 × **2.08" 256×64 OLED module, SH1122 controller, 7-pin SPI** (16 grey levels) · Amazon · 17 · Debug dashboard (8 lines × 42 chars). Teaches SPI. Check that the module's logic is 3.3 V
- [ ] 1 × 12 mm tactile pushbutton for **freeze/page** (or use one from the assortment below) · Any reputable · 1–3 · Freeze for bring-up; replaced by the ESP-NOW remote in v0.7.0

## Vibration (v0.3.0)
- [ ] 1 × **Adafruit DRV2605L Haptic Motor Controller – STEMMA QT / Qwiic** ✅ (in cart) · [Adafruit 2305](https://www.adafruit.com/product/2305), DigiKey · 8 · TI haptic driver on I²C with a built-in effect library (123 effects)
- [ ] 2 × **Vibrating Mini Motor Disc** (ERM, 10 mm) (in cart) · Adafruit 1201, DigiKey · 2 ea · Pressed against the enclosure wall to make a rattle. Buy 2 to try placements

## Sensor: mmWave zone radar (v0.4.0)
See [mmwave-radar.md](mmwave-radar.md) and [ADR 0006](../adr/0006-mmwave-radar-detection.md).

- [ ] 1 × **Hi-Link HLK-LD2450** 24 GHz human-tracking radar (in cart) · Hi-Link official store, or an Amazon seller showing the HLK branding and model number · 10–20 · X/Y position of up to 3 targets, ~6 m, ±60°, built-in zone filter. **UART** 256000 baud, 5 V supply. Check the connector pitch and whether a cable is included; order a matching pigtail if not
- [ ] 1 × Small wall mount or bracket (or 3D-printed holder) for calibration · Any · 5 · The radar must face the couch, tilted slightly down

## BLE collar tag (v0.5.0)
The **Samsung SmartTag2 can't be used**: it rotates its Bluetooth address and encrypts its broadcasts on purpose (anti-tracking), and its power and interval can't be set. Keep it on the collar for lost-dog finding, and add a beacon next to it.

- [ ] 1–2 × **Blue Charm Beacons BC04P** (IP67, iBeacon/Eddystone) · Blue Charm storefront on Amazon · 25–35 · Configurable TX power and interval, replaceable battery. A second one is handy as a calibration reference
  - *Alternatives:* **MOKO M2** · **Minew E7** (IP67, CR2477) · official storefronts · 15–30
- [ ] 1 × Spare coin cells for the chosen beacon (Panasonic / Energizer) · — · 5
- [x] Collar holder · — · have

**Requirements before buying any beacon:** a **static** MAC or a fixed iBeacon UUID/major/minor; **TX power and interval configurable** in the vendor app; IP67; a replaceable battery.

## UI: arm button, LED, knob (v0.6.0)
- [ ] 1 × 16 mm panel-mount **momentary** pushbutton (e.g. E-Switch PV series or Adafruit 16 mm panel mount) (in cart) · DigiKey · 5 · Arm/disarm
- [ ] 1 × 5 mm LED + panel-mount bezel (in cart) · DigiKey · 2 · Armed indicator
- [ ] 1 × **Panel-mount 10 kΩ linear (B10K) potentiometer**, Bourns or Alps Alpine, + knob (in cart) · DigiKey · 4 · Warning-delay knob on ADC1

## ESP-NOW remote (v0.7.0)
A spare DevKit becomes a handheld remote: arm/disarm, freeze, next page. See [PLANNING.md §11b](../../PLANNING.md#11b-esp-now-remote).

- [x] 1 × ESP32 DOIT DevKit V1 (spare) · — · have
- [ ] 1 × 12 mm tactile pushbutton assortment (covers the 3 remote buttons and the freeze button) · DigiKey / Amazon (brand storefront) · 6
- [ ] 1 × Small USB power bank (or one you already own) + short micro-USB cable · — · 0–15 · Powers the remote. A battery-powered remote with deep sleep is a later upgrade

## Enclosure (v0.9.0)
- [ ] 1 × **Hammond 1591 / 1554 series** ABS enclosure (about 150×80×50 mm) (in cart) · Hammond / DigiKey · 12 · Plastic, so the radar can see through a thin front window (no metal in front of it). The motor rattles against its wall
- [ ] M2/M3 screws and standoffs · Any · 5

## Broker host (v0.8.0): decide later
Not bought yet. The host is decided when v0.8.0 starts (see [PLANNING.md §13](../../PLANNING.md#13-broker-host)). The current plan is a Raspberry Pi 4 (4 GB) + official PSU + passive case + high-endurance microSD (~$90–100).

## Optional
- [ ] Logic analyzer (e.g. DreamSourceLab DSLogic Plus) · 150 · Only if a bus misbehaves and you need to see the wire. Decodes I²C, UART, SPI and I²S

## Not needed any more
Dropped by [ADR 0007](../adr/0007-minimal-hardware-set.md); kept here so nobody re-adds them by accident:
- DFRobot C4001 radar (the LD2450 + BLE + a zone latch covers it; it's the fallback if a still dog gets lost)
- PIR sensors (AM312 / Panasonic EKMC): the radar already sees motion, better
- PCA9685 PWM driver, MG90D servo, flag material: the chime + vibration is enough
- Adafruit INA260 → INA226 module; Newhaven NHD-3.12 → SH1122 module
- STEMMA QT cables, 20-pin header, USB-to-TTL adapter (the LD2450's Bluetooth + Hi-Link's phone app cover zone viewing), spare ESP32-DevKitC

## Approximate totals (still to buy)
| Group | ≈ $ |
|---|---|
| Audio | 10 |
| Power rails + INA226 + OLED + button | 45–55 |
| Vibration | 12 |
| Radar + mount | 15–25 |
| BLE beacon + cells | 30–40 |
| UI parts | 11 |
| Remote (buttons) | 6 |
| Enclosure | 17 |
| **Total (excl. soldering iron, broker host, optional)** | **≈ $145–175** |
