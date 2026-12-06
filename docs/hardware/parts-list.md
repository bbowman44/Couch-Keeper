# Parts List: the minimal kit

This is the **minimal set** that does the job ([ADR 0007](../adr/0007-minimal-hardware-set.md)):
- the BLE collar tag says *it's the dog*;
- one **HLK-LD2450** radar says *he's on the couch*;
- a gentle **chime + vibration** deter him;
- an OLED shows live values for tuning.

Parts come from **Amazon** (only well-reviewed sellers showing the exact part number) and **DigiKey** (authorized distributor). Prices are approximate USD.

## Status tags
Every line starts with a checkbox and a status tag:

| Tag | Meaning | Checkbox |
|---|---|---|
| 🟢 **HAVE** | Already owned | `[x]` |
| 🛒 **IN CART** | In a cart, **not ordered yet** | `[ ]` |
| 🔴 **NEED** | Still to find or add to a cart | `[ ]` |
| 📦 **ORDERED** (date) | Ordered, on its way | `[x]` |
| 📬 **ARRIVED** (date) | In hand | `[x]` |
| ⏸️ **LATER** | Decide or buy at a later milestone | `[ ]` |

- Change the tag as things move (🛒 IN CART → 📦 ORDERED 2026-12-07 → 📬 ARRIVED 2026-12-09), or tell an AI session "I ordered X, Y, Z" and it will update this file.
- AI sessions read this file to know what hardware you have before planning a step.

Each line reads: **status** · **part** · where · ≈ $ · notes.

## Core: board, bench tools, consumables (v0.0.1)
- [x] 🟢 **HAVE** · **3 × ESP32 DOIT DevKit V1** (ESP32-WROOM-32) · — · — · One is Couch-Keeper, one becomes the **ESP-NOW remote** (v0.7.0), one is a spare
- [x] 🟢 **HAVE** · Breadboard · — · — · Assumed (the BB830 was marked redundant). Tell me if you don't have one
- [x] 🟢 **HAVE** · Jumper wire kit (M-M / M-F) · — · —
- [x] 🟢 **HAVE** · Multimeter (AstroAI AM33D) · — · — · Fine for 5 V work
- [x] 🟢 **HAVE** · Electrolytic capacitor kit (incl. 100 µF) + 0.1 µF ceramics · — · — · Decoupling for the amp, the aux buck and the LD2450
- [x] 🟢 **HAVE** · Resistor kit (incl. 330 Ω for the LED, 10 kΩ for the freeze-button pull-up) · — · —
- [ ] 🛒 **IN CART** · **YIHUA 926 III 60 W soldering station kit** (helping hands, tips, lead-free solder, solder sucker, tweezers) · Amazon · 44 · For the header pins on the breakouts. Lead-free solder needs a hotter tip (~350 °C); a **flux pen** makes it much easier
- [ ] 🔴 **NEED** (if you don't have it) · 22 AWG solid hookup wire, a few colours · Amazon · 10–15 · For the 5 V and GND power runs; jumpers are fine for signals
- [ ] 🔴 **NEED** (nice to have) · Rosin flux pen (e.g. Kester or MG Chemicals) · Amazon · 8 · Clean joints with lead-free solder

## Audio: gentle chimes (v0.1.0)
- [ ] 🛒 **IN CART** · **MAX98357A I2S 3W Class D amp breakout, 2 pcs** (GODIYMODULES) · Amazon · 7 · I²S audio, runs from 5 V. The second one is a spare
- [ ] 🛒 **IN CART** · **CQRobot enclosed speaker 3 W 4 Ω, 70×31 mm, pair** (JST PH2.0 leads) · Amazon · 8 · Enclosed, so its sound is softer than a bare cone. Cut the JST plug off, or use a matching socket, to reach the amp's screw terminal

## Power rails and debug display (v0.2.0)
See [power.md](power.md) and [display.md](display.md). Worst case is about **1.5 A**, so the 4 A supply runs at under 40 %.

- [ ] 🛒 **IN CART** · **Mean Well GST25A05-P1J** 5 V 4 A desktop supply, 2.1 mm plug · Amazon · 17 · Check that it ships from and is sold by Amazon or an authorized Mean Well distributor. **It has a 3-pin IEC C14 inlet and usually comes without a mains cord**
- [ ] 🛒 **IN CART** · **StarTech PXT10110** 10 ft NEMA 5-15P to C13 power cord, 18 AWG, UL listed · Amazon · 9 · Mains cord for the Mean Well supply
- [ ] 🛒 **IN CART** · **Female DC barrel jack to screw terminal adapters, 10 pcs** (Posdou) · Amazon · 5 · Brings the 5 V rail onto the breadboard. Confirm they're **5.5 × 2.1 mm** to match the supply's plug (the "12V" in the listing is just the usual use; they're fine at 5 V)
- [ ] 🔴 **NEED** · **3.3 V 1 A fixed step-down regulator**: **Pololu D24V10F3** ([Pololu 2830](https://www.pololu.com/product/2830)), or a drop-in **Traco TSR 1-2433** / **RECOM R-78E3.3-1.0** · Pololu or DigiKey · 6–13 · Dedicated 3.3 V aux rail for the OLED and haptic driver, so the DevKit regulator only powers the ESP32. **Fixed** 3.3 V output, so it can't drift
- [ ] 🛒 **IN CART** (fallback, not recommended) · HiLetgo LM2596 adjustable buck, 2 pcs · Amazon · 10 · Works, but: a trimmer that can be bumped to over 3.3 V (the OLED and DRV2605L can't take 5 V), a noisy and marginal design at 5 V in → 3.3 V out, frequent clone chips, and (on display versions) a glowing voltmeter at night. If used: set **3.30 V with the multimeter before connecting anything**, then lock the trimmer with a dab of glue
- [ ] 🛒 **IN CART** · **INA226 voltage/current monitor, 0–36 V 20 A** (GODIYMODULES, 26×22 mm) · Amazon · 13 · I²C power monitor on the 5 V feed. **When it arrives, read the shunt resistor's marking:** R002 or R010 is good; R100 (0.1 Ω) can only measure ~0.8 A, so return it. A 20 A rating implies a milliohm shunt, so it should be fine
- [ ] 🛒 **IN CART** · **D-FLIFE 2.08" SH1122 256×64 OLED, SPI 7-pin, white** · Amazon · 17 · Debug dashboard (8 lines × 42 chars). Check whether it's set for SPI and whether VCC is 3.3 V only or 3.3–5 V
- [ ] 🛒 **IN CART** · Freeze/page button: use one of the **16 mm momentary buttons** (see UI) · — · — · Freeze for bring-up; replaced by the ESP-NOW remote in v0.7.0

## Vibration (v0.3.0)
- [ ] 🛒 **IN CART** · **DRV2605L haptic motor controller breakout** (AVEQUZL) · Amazon · 11 · I²C 0x5A, built-in effect library. Power it from **3.3 V** so its I²C pull-ups stay at 3.3 V
- [ ] 🛒 **IN CART** · **DIYables 1030 coin vibration motor, 10×3 mm, 3 V, 5 pack** · Amazon · 8 · ERM motors for the DRV2605L. Pressed against the enclosure wall to make a rattle

## Sensor: mmWave zone radar (v0.4.0)
See [mmwave-radar.md](mmwave-radar.md) and [ADR 0006](../adr/0006-mmwave-radar-detection.md).

- [ ] 🛒 **IN CART** · **HLK-LD2450 24 GHz tracking radar** (JMT) · Amazon · 14 · X/Y of up to 3 targets, ~6 m, ±60°, UART 256000 baud, 5 V. JMT resells Hi-Link modules. **On arrival, check the connector** (small-pitch plug): if no cable is included, order a matching pigtail or solder to the pads
- [ ] ⏸️ **LATER** · Small wall mount or bracket for calibration · Any · 5 · Sort out when v0.4.0 starts

## BLE collar tag (v0.5.0)
The **Samsung SmartTag2 can't be used**: it changes its Bluetooth address and encrypts its broadcasts on purpose (anti-tracking), and its power and interval can't be set. Keep it on the collar for lost-dog finding, and add a beacon next to it.

- [ ] 🛒 **IN CART** · **Blue Charm Beacons BC04P-MultiBeacon** (with movement sensor), 1 pack · Blue Charm on Amazon · 22 · Configurable TX power and interval, replaceable battery. **Set it to advertise all the time**, not only on movement: a sleeping dog must stay visible, or the zone latch releases
- [ ] 🛒 **IN CART** · **Philips CR2477** 3 V lithium coin cells, 5 pack · Amazon · 14 · Spares for the beacon. **Confirm the BC04P's cell type is CR2477** on its listing before ordering; the beacon ships with a cell, so these can wait
- [x] 🟢 **HAVE** · Collar holder · — · —

**Requirements before buying any beacon:** a **static** MAC or a fixed iBeacon UUID/major/minor; **TX power and interval configurable** in the vendor app; IP67; a replaceable battery.

## UI: arm button, LED, knob (v0.6.0)
- [ ] 🛒 **IN CART** · **16 mm momentary push buttons, 24 pcs, assorted colours** · Amazon · 11 · Arm button, freeze button and the remote's buttons all come from this pack
- [ ] 🛒 **IN CART** · **3 mm & 5 mm LED assortment, 300 pcs** · Amazon · 8 · Armed indicator (needs a 330 Ω resistor). A 5 mm panel bezel is optional
- [ ] 🛒 **IN CART** · **TWTADE 10 kΩ linear (B10K) WH148 potentiometer, 3 pcs, with knobs and XH2.54 leads** · Amazon · 10 · Warning-delay knob on ADC1. Linear (B) taper is the right one

## ESP-NOW remote (v0.7.0)
A spare DevKit becomes a handheld remote: arm/disarm, freeze, next page. See [PLANNING.md §11b](../../PLANNING.md#11b-esp-now-remote).

- [x] 🟢 **HAVE** · ESP32 DOIT DevKit V1 (spare) · — · —
- [ ] 🛒 **IN CART** · 3 buttons from the 16 mm pack · — · —
- [ ] ⏸️ **LATER** · USB power bank (or one you already own) + micro-USB cable · — · 0–15 · Powers the remote

## Enclosure (v0.9.0)
- [ ] 🛒 **IN CART** · **LMioEtool IP65 ABS project box with clear cover, 160×110×90 mm** · Amazon · 14 · Plastic, so the radar sees through it (no metal in front of it). The clear lid shows the OLED. Being sealed, it needs **holes** for the speaker grille, buttons, knob, LED and the power cable. The motor rattles against its wall
- [ ] ⏸️ **LATER** · M2/M3 screws and standoffs; optional cable gland for the power lead · Any · 5–8

## Broker host (v0.8.0)
- [ ] ⏸️ **LATER** · Broker host, decided when v0.8.0 starts (see [PLANNING.md §13](../../PLANNING.md#13-broker-host)). Current plan: Raspberry Pi 4 (4 GB) + official PSU + passive case + high-endurance microSD (~$90–100)

## Optional
- [ ] ⏸️ **LATER** · Logic analyzer (e.g. DreamSourceLab DSLogic Plus) · ~150 · Only if a bus misbehaves and you need to see the wire

## Not needed any more
Dropped by [ADR 0007](../adr/0007-minimal-hardware-set.md) or [ADR 0008](../adr/0008-esp-now-remote.md); listed so nobody re-adds them by accident:
- DFRobot C4001 radar (the LD2450 + BLE + a zone latch covers it; it's the fallback if a still dog gets lost)
- PIR sensors (AM312 / Panasonic EKMC): the radar already sees motion, better
- PCA9685 PWM driver, MG90D servo, flag material: the chime + vibration is enough
- QIACHIP 12 V 433 MHz relay remote: replaced by the ESP-NOW remote
- Adafruit INA260 → INA226 module; Newhaven NHD-3.12 → SH1122 module
- STEMMA QT cables, 20-pin header, USB-to-TTL adapter (the LD2450's Bluetooth + Hi-Link's phone app cover zone viewing), spare ESP32-DevKitC

## Approximate totals
| Group | ≈ $ |
|---|---|
| Amazon cart as it stands (incl. soldering station, cord, beacon, cells, LM2596) | ≈ 243 |
| Still to add: fixed 3.3 V regulator (Pololu / DigiKey) | ≈ 13 + shipping |
| Maybe: hookup wire, flux pen (if you don't have them) | ≈ 0–25 |
