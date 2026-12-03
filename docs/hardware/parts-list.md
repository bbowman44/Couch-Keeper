# Parts List: what to buy

These are quality parts from reputable vendors (Adafruit, SparkFun, Espressif, Mean Well, Fluke), picked for good documentation, solid datasheets and dependable behaviour. Prices are approximate USD and change often.

> **Before ordering:** open each link and check the part number, stock and price. Items marked ✅ had their product ID checked against the vendor's page while this plan was written (Dec 2026). The rest are well-known parts, but check them anyway.

## Core: microcontroller and bench tools (v0.0.1)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | ESP32 DOIT DevKit V1 (ESP32-WROOM-32) | — | have | Main board |
| 1 | **Espressif ESP32-DevKitC-32E** (spare, official dev board) | Espressif / DigiKey, Mouser | 11 | A spare for experiments and a backup if the main board gets damaged |
| 1 | **BusBoard BB830** solderless breadboard | BusBoard | 9 | Tight, reliable contacts (cheap breadboards cause phantom bugs) |
| 1 | Pre-formed jumper wire kit + male-to-male/female jumpers | Any reputable (e.g. Adafruit, SparkFun) | 10 | |
| 1 | **Fluke 107** (or Fluke 101) digital multimeter | Fluke | 60–80 | Continuity, voltage and current checks. Buy once, use for a decade |
| 1 | Electrolytic capacitor kit incl. **1000 µF 16 V** (Panasonic FR/FC series) | DigiKey / Mouser | 8 | Bulk capacitor on the servo/motor 5 V rail |
| 1 | Resistor kit incl. 330 Ω (LED) | Any | 8 | |

## Audio: gentle chimes (v0.1.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **Adafruit I2S 3W Class D Amplifier Breakout – MAX98357A** ✅ | [Adafruit 3006](https://www.adafruit.com/product/3006) | 6 | I²S digital audio, mono, filterless. Run it from 5 V for clean headroom |
| 1 | **Adafruit Mono Enclosed Speaker – 3W 4 Ohm** | Adafruit 3351 | 4 | Enclosed, so its sound is fuller and softer than a bare cone or piezo |

## Power rails and debug display (v0.2.0)

See [power.md](power.md) and [display.md](display.md).

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **Mean Well GST25A05-P1J** 5 V 4 A desktop supply (2.1 mm barrel) | Mean Well / DigiKey, Mouser | 15 | Regulated, certified main supply. Worst-case load is ~2.4 A, about 60 % of its rating |
| 1 | **Female DC power adapter – 2.1 mm jack to screw terminal** | Adafruit 368 | 2 | Brings the 5 V rail onto the breadboard or enclosure |
| 1 | **Pololu 3.3V, 1A Step-Down Voltage Regulator D24V10F3** ✅ | [Pololu 2830](https://www.pololu.com/product/2830) | 13 | Dedicated 3.3 V aux rail (display, haptic, PCA9685 logic), so the DevKit regulator only powers the ESP32 |
| 1 | **Adafruit INA260 High or Low Side Voltage, Current, Power Sensor** | Adafruit 4226 | 10 | I²C power monitor on the 5 V feed. Its integrated shunt reads current directly, and the readings show on the display |
| 1 | **Newhaven NHD-3.12-25664UCY2** 3.12" 256×64 yellow OLED (SSD1322, SPI) ✅ | [DigiKey NHD-3.12-25664UCY2](https://www.digikey.com/en/products/detail/newhaven-display-intl/NHD-3-12-25664UCY2/2640786) | 30–40 | Big, high-contrast debug dashboard: 8 lines × 42 chars. Teaches SPI |
| — | *Alternative:* **Adafruit Grayscale 1.5" 128×128 OLED – STEMMA QT** ✅ | [Adafruit 4741](https://www.adafruit.com/products/4741) | 23 | Plug-and-play (no jumper or soldering work), but smaller: 16 lines × 21 chars |
| 1 | 2.54 mm 20-pin male header + female-female jumpers for the OLED | Any | 3 | |
| 1 | **Freeze / page momentary pushbutton** (12 mm tactile or panel-mount) | E-Switch / Adafruit | 3 | Holds the screen still for reading; removed in v0.7.0 |
| — | 100 µF and 10 µF electrolytic + 0.1 µF ceramic capacitors (in the capacitor kit) | — | — | Decoupling for the amp and the aux buck |
| 4 | STEMMA QT / Qwiic JST-SH 4-pin cables (100 mm), plus 2 STEMMA QT to male-header cables | Adafruit / SparkFun | 8 | Solderless I²C wiring |

## Deterrents: vibration and movement (v0.3.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **Adafruit DRV2605L Haptic Motor Controller – STEMMA QT / Qwiic** ✅ | [Adafruit 2305](https://www.adafruit.com/product/2305) | 8 | TI haptic driver on I²C with a built-in effect library (123 effects), drives ERM or LRA motors |
| 2 | **Vibrating Mini Motor Disc** (ERM, 10 mm) | Adafruit 1201 | 2 ea | Pressed against the enclosure wall to make a rattle. Buy 2 to try placements |
| 1 | **Adafruit 16-Channel 12-bit PWM/Servo Driver – I2C – PCA9685** ✅ | [Adafruit 815](https://www.adafruit.com/product/815) | 15 | Hardware PWM for the servo over I²C, with room for 15 more channels |
| 1 | **Micro Servo – MG90D High Torque Metal Gear** (TowerPro) ✅ | [Adafruit 1143](https://www.adafruit.com/product/1143) | 10 | Metal gears, double ball bearing, 2.1–2.4 kg·cm. Fast, durable pop-up flag |

## Sensors: IR presence (v0.4.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **SparkFun Human Presence and Motion Sensor – STHS34PF80 (Qwiic)** ✅ | [SparkFun SEN-22494](https://www.sparkfun.com/sparkfun-human-presence-and-motion-sensor-sths34pf80-qwiic.html) | 17 | ST IR sensor on I²C. Detects **stationary presence** and motion, with configurable thresholds. 2 Qwiic ports |
| 1 | **SparkFun PIR Breakout – 170 µA (Panasonic EKMC4607112K)** ✅ | [SparkFun SEN-17372](https://www.sparkfun.com/sparkfun-pir-breakout-170ua-ekmc4607112k.html) | 13–22 | Panasonic PIR with 5 m range and a 90°×90° field. Clean digital output; this is the project's single GPIO sensor |

## BLE collar tag (v0.5.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1–2 | **Blue Charm Beacons BC04P** (IP67, iBeacon/Eddystone, accelerometer) | Blue Charm Beacons (Amazon US) | 25–35 | Water-resistant, configurable TX power and interval, replaceable battery. Buy 2 so one is a spare or the calibration reference |
| — | *Alternatives:* **MOKO M2** (IP67, CR2477) · **Minew E7** (IP67, CR2477) | MOKO / Minew | 15–30 | Same requirements, bigger CR2477 battery |
| 1 | Spare coin cells for the chosen tag (Panasonic / Energizer) | — | 5 | |
| 1 | Silicone collar holder or a small zip-tie mount | — | 5 | |

**Requirements before buying any tag:** a **static** MAC or fixed iBeacon UUID/major/minor; **TX power and interval configurable** in the vendor app; IP67; a replaceable battery. Check the BC04P's current listing for these. Never use AirTag, Tile or SmartTag.

## UI: arm button, LED, knob (v0.6.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | 16 mm panel-mount **momentary** pushbutton (metal, e.g. E-Switch PV series or Adafruit 16 mm panel mount) | E-Switch / Adafruit | 5 | Durable and nice to press |
| 1 | 5 mm LED + panel-mount bezel | Any | 2 | Armed indicator |
| 1 | **Panel-mount 10 kΩ linear (B10K) potentiometer**, Bourns or Alps Alpine, + knob | Bourns / Alps via DigiKey | 4 | Warning-delay knob on ADC1 |

## Broker host (v0.7.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **Raspberry Pi 4 Model B, 4 GB** (or Pi 5 4 GB if priced close) | Raspberry Pi authorised reseller | 55–60 | About 3 W idle. Runs Mosquitto, Tailscale and event history |
| 1 | **Official Raspberry Pi 15 W USB-C Power Supply** | Raspberry Pi | 8 | Avoids under-voltage throttling |
| 1 | **Flirc Raspberry Pi 4 case** (passive aluminium heatsink) | Flirc | 16 | Silent, no fan to fail |
| 1 | **Samsung PRO Endurance 64 GB** or **SanDisk High Endurance 64 GB** microSD | Samsung / SanDisk | 12 | Made for 24/7 writes |

## Enclosure (v0.8.0)

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **Hammond 1591 / 1554 series** ABS enclosure (about 150×80×50 mm) | Hammond / DigiKey | 12 | Sturdy and easy to drill. The motor rattles against its wall |
| — | Flag / pinwheel material (craft foam or a thin plastic sheet), M2 screws, standoffs | Any | 8 | |

## Optional but worth it

| Qty | Part | Vendor / P/N | ≈ $ | Why |
|---|---|---|---|---|
| 1 | **DreamSourceLab DSLogic Plus** logic analyzer (or Saleae Logic 8 for the premium option) | DreamSourceLab / Saleae | 150 / 500 | Decodes I²C and I²S on the wire. Probably the best embedded-debugging learning tool |
| 1 | **Adafruit TCA9548A 1-to-8 I2C Multiplexer** + a 2nd STHS34PF80 | Adafruit 2717 + SparkFun SEN-22494 | 7 + 17 | Two IR sensors with the same address, for wider couch coverage |

## Approximate totals

| Group | ≈ $ |
|---|---|
| Core + bench tools (excluding the board you already have) | 100–120 |
| Power rails + monitor + debug display | 85–100 |
| Audio + deterrents | 50 |
| Sensors (IR + PIR) | 30–40 |
| BLE tags (2) + cells + holder | 60–80 |
| UI parts | 11 |
| Raspberry Pi kit | 90–100 |
| Enclosure | 20 |
| **Total (without optional items)** | **≈ $445–520** |
