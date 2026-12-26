# Parts List: the minimal kit

This is the **minimal set** that does the job ([ADR 0007](../adr/0007-minimal-hardware-set.md)):
- the BLE collar tag says *it's the dog*;
- one **HLK-LD2450** radar says *he's on the couch*;
- a gentle **chime + vibration** deter him;
- an OLED shows live values for tuning, plus the armed/disarmed state.

Parts come from **Amazon** (only well-reviewed sellers showing the exact part number) and **DigiKey** (authorized distributor). Prices are approximate USD.

**Buy per milestone, not all at once.** Each section below is the milestone that first needs those parts, and each milestone in [CHECKPOINTS.md](../../CHECKPOINTS.md) starts with a **Buy** item. Order a section when you start its milestone; this spreads the cost and leaves room to change a part before paying for it.

## Status tags
Every line starts with a checkbox and a status tag:

| Tag | Meaning | Checkbox |
|---|---|---|
| 🟢 **HAVE** | Already owned | `[x]` |
| 🛒 **IN CART** | On the Amazon list or cart, **not ordered yet** | `[ ]` |
| 🔴 **NEED** | Still to find or add to a cart | `[ ]` |
| 📦 **ORDERED** (date) | Ordered, on its way | `[x]` |
| 📬 **ARRIVED** (date) | In hand | `[x]` |
| ⏸️ **LATER** | Decide or buy at a later milestone | `[ ]` |

- Change the tag as things move (🛒 IN CART → 📦 ORDERED 2026-12-07 → 📬 ARRIVED 2026-12-09), or tell an AI session "I ordered X, Y, Z" and it will update this file.
- AI sessions read this file to know what hardware you have before planning a step.

Each line reads: **status** · **part** · where · ≈ $ · notes.

## Core: board and bench tools (have now)
- [x] 🟢 **HAVE** · **3 × ESP32 DOIT DevKit V1** (ESP32-WROOM-32) · — · — · One is Couch-Keeper, one becomes the **ESP-NOW remote** (v0.7.0), one is a spare
- [x] 🟢 **HAVE** · Breadboard · — · — · Assumed (the BB830 was marked redundant). Tell me if you don't have one
- [x] 🟢 **HAVE** · Jumper wire kit (M-M / M-F) · — · —
- [x] 🟢 **HAVE** · Multimeter (AstroAI AM33D) · — · — · Fine for 5 V work
- [x] 🟢 **HAVE** · Electrolytic capacitor kit (incl. 100 µF) + 0.1 µF ceramics · — · — · Decoupling for the amp, the 3.3 V aux regulator and the LD2450
- [x] 🟢 **HAVE** · Resistor kit (incl. 10 kΩ for the freeze-button pull-up) · — · —

## Audio and soldering (v0.1.0)
The amp's header pins need soldering, so the bench tools come with this milestone.

- [x] 📬 **ARRIVED** 2026-12-10 · **YIHUA 926 III 60 W soldering station kit** (helping hands, tips, lead-free solder, solder sucker, tweezers) · Amazon · 44 · For the header pins on the breakouts. Lead-free solder needs a hotter tip (~350 °C); a **flux pen** makes it much easier
- [x] 📬 **ARRIVED** 2026-12-10 · **Chip Quik CQ4LF** no-clean liquid flux pen, 10 ml · Amazon · 8 · Clean joints with lead-free solder
- [ ] ⏸️ **LATER** (optional) · **Chip Quik SMDSWLF.031** lead-free solder wire, SAC305 (Sn96.5/Ag3.0/Cu0.5), 0.031", 2 oz spool · Amazon · — · Easiest-flowing everyday lead-free alloy; matches the Chip Quik flux pen. Iron at ~350–370 °C. Buy only if the solder in the YIHUA kit flows badly (≈ $36 with shipping)
- [x] 📬 **ARRIVED** 2026-12-10 · **MAX98357A I2S 3W Class D amp breakout, 2 pcs** (GODIYMODULES) · Amazon · 7 · I²S audio, runs from 5 V. The second one is a spare
- [x] 📬 **ARRIVED** 2026-12-10 · **CQRobot enclosed speaker 3 W 4 Ω, 70×31 mm, pair** (JST PH2.0 leads) · Amazon · 8 · Enclosed, so its sound is softer than a bare cone. Cut the JST plug off, or use a matching socket, to reach the amp's screw terminal

## Power rails and debug display (v0.2.0)
See [power.md](power.md) and [display.md](display.md). Worst case is about **1.5 A**, so the 4 A supply runs at under 40 %.

- [x] 📦 **ORDERED** 2026-12-25, due 2026-12-29 · 22 AWG solid hookup wire, a few colours · Amazon · 10–15 · For the 5 V and GND power runs; jumpers are fine for signals
- [x] 📦 **ORDERED** 2026-12-25, due 2026-12-29 · **Mean Well GST25A05-P1J** 5 V 4 A desktop supply, 2.1 mm plug · Amazon · 17 · Check that it ships from and is sold by Amazon or an authorized Mean Well distributor. **It has a 3-pin IEC C14 inlet and usually comes without a mains cord**
- [x] 🟢 **HAVE** · C13 mains cord (a standard PC power cord; the StarTech PXT10110 isn't needed) · — · — · Mains cord for the Mean Well supply
- [x] 📦 **ORDERED** 2026-12-25, due 2026-12-29 · **Female DC barrel jack to screw terminal adapters, 10 pcs** (Posdou) · Amazon · 5 · Brings the 5 V rail onto the breadboard. Confirm they're **5.5 × 2.1 mm** to match the supply's plug (the "12V" in the listing is just the usual use; they're fine at 5 V)
- [x] 📦 **ORDERED** 2026-12-26, due 2026-12-29 · **HiLetgo AMS1117-3.3 regulator module, 10 pcs** (800 mA rating) · Amazon · 6.49 · Dedicated 3.3 V aux rail for the OLED and haptic driver, so the DevKit's own regulator only powers the ESP32. Fixed output, so it can't drift. Linear: warm at the ~320 mA worst case (~0.5 W, 40 % of its rating), cool at the usual ~40 mA. Leave some air around it. The other 9 are spares (the remote can use one later)
- [x] 📦 **ORDERED** 2026-12-25, due 2026-12-29 · **D-FLIFE 2.08" SH1122 256×64 OLED, SPI 7-pin, white** · Amazon · 17 · Data readout (8 lines × 42 chars). The listing confirms 4-wire SPI (GND, VCC, SCL=SCK, SDA=MOSI, RES, DC, CS) and VCC 3.0–5 V; power it from the 3.3 V aux rail
- [x] 📦 **ORDERED** 2026-12-26, due 2026-12-29 · **16 mm momentary push buttons, 24 pcs, assorted colours** · Amazon · 11 · Two-pin, normally open, solder lugs. The freeze and arm buttons (and the optional remote's buttons later)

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
- [ ] ⏸️ **LATER** (if needed) · **Philips CR2477** 3 V lithium coin cells, 5 pack · Amazon · 14 · Spares for the beacon. **Confirm the BC04P's cell type is CR2477** on its listing before ordering; the beacon ships with a cell, so these can wait
- [x] 🟢 **HAVE** · Collar holder · — · —

**Requirements before buying any beacon:** a **static** MAC or a fixed iBeacon UUID/major/minor; **TX power and interval configurable** in the vendor app; IP67; a replaceable battery.

## Arm button (v0.6.0)
- [ ] Arm button from the 16 mm pack (bought for v0.2.0) · — · — · Armed/disarmed is shown on the OLED, and the warning delay is a firmware setting (Kconfig), so there's no knob and no LED (decided 2026-12-20)

## ESP-NOW remote (v0.7.0)
A spare DevKit becomes a handheld remote: arm/disarm, freeze, next page. See [PLANNING.md §9](../../PLANNING.md#9-esp-now-remote).

- [x] 🟢 **HAVE** · ESP32 DOIT DevKit V1 (spare) · — · —
- [ ] 3 buttons from the 16 mm pack (bought for v0.2.0) · — · —
- [ ] ⏸️ **LATER** · USB power bank (or one you already own) + micro-USB cable · — · 0–15 · Powers the remote

## Enclosure (v0.9.0)
- [ ] 🛒 **IN CART** · **LMioEtool IP65 ABS project box with clear cover, 160×110×90 mm** · Amazon · 14 · Plastic, so the radar sees through it (no metal in front of it). The clear lid shows the OLED. Being sealed, it needs **holes** for the speaker grille, buttons and the power cable. The motor rattles against its wall
- [ ] ⏸️ **LATER** · M2/M3 screws and standoffs; optional cable gland for the power lead · Any · 5–8

## Broker host (v0.8.0)
- [ ] ⏸️ **LATER** · Broker host, decided when v0.8.0 starts (see [PLANNING.md §12](../../PLANNING.md#12-broker-host)). Current plan: Raspberry Pi 4 (4 GB) + official PSU + passive case + high-endurance microSD (~$90–100)

## Optional
- [x] 🟢 **HAVE** · **DORHEA INA219 current/power monitor module, 2 pcs** · — · — · Dropped from the plan 2026-12-20. Wire one onto the 5 V feed (I²C, 0.1 Ω shunt, ±3.2 A) only if unexplained resets or brown-outs show up. Until then, the ESP32's brown-out detector and the reset reason logged at boot cover it
- [ ] ⏸️ **LATER** · Logic analyzer (e.g. DreamSourceLab DSLogic Plus) · ~150 · Only if a bus misbehaves and you need to see the wire

## Not needed any more
Dropped by [ADR 0007](../adr/0007-minimal-hardware-set.md) or [ADR 0008](../adr/0008-esp-now-remote.md); listed so nobody re-adds them by accident:
- DFRobot C4001 radar (the LD2450 + BLE + a zone latch covers it; it's the fallback if a still dog gets lost)
- PIR sensors (AM312 / Panasonic EKMC): the radar already sees motion, better
- PCA9685 PWM driver, MG90D servo, flag material: the chime + vibration is enough
- QIACHIP 12 V 433 MHz relay remote: replaced by the ESP-NOW remote
- HiLetgo LM2596 adjustable buck: replaced by the fixed AMS1117-3.3 module (an adjustable output can be bumped above 3.3 V)
- Adafruit INA260 → INA219 breakout (an INA226 module was considered, then swapped); Newhaven NHD-3.12 → SH1122 module
- TWTADE B10K potentiometers and the LED assortment (dropped 2026-12-20): the warning delay is a firmware setting and the armed state is shown on the OLED
- STEMMA QT cables, 20-pin header, USB-to-TTL adapter (the LD2450's Bluetooth + Hi-Link's phone app cover zone viewing), spare ESP32-DevKitC

## Approximate totals by milestone
Amazon list prices as of 2026-12-06, before tax.

| Milestone | Buy | ≈ $ |
|---|---|---|
| v0.1.0 | Soldering kit, flux pen, MAX98357A, speakers | 67 |
| v0.2.0 | Mean Well, cord, DC jacks, AMS1117, SH1122, button pack (+ hookup wire if needed) | 65 (+ 0–15) |
| v0.3.0 | DRV2605L, coin motors | 19 |
| v0.4.0 | HLK-LD2450 (+ bracket) | 14 (+ 5) |
| v0.5.0 | BC04P beacon | 22 |
| v0.6.0 | Nothing (the arm button comes from the v0.2.0 pack) | 0 |
| v0.7.0 | Power bank, only if you don't own one | 0–15 |
| v0.8.0 | Broker host (decided then) | ~90–100 |
| v0.9.0 | Enclosure, screws/standoffs | 22 |
| **v0.1.0–v0.6.0 + v0.9.0** | | **≈ 209** |
| Optional | Chip Quik solder (≈ 36), CR2477 spares (14) | ≈ 50 |
