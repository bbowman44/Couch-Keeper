# ADR 0004: Debug display, freeze button and power monitoring

> **Update 2026-12-20:** the INA219 power monitor was dropped from the plan (owned, kept as an optional diagnostic if unexplained resets show up). The OLED stays as a permanent data readout with a freeze button; the display pages, dimming and serial-console commands were dropped. See [CHECKPOINTS.md](../../CHECKPOINTS.md).

- **Status:** Accepted. Parts and the freeze button updated by [ADR 0007](0007-minimal-hardware-set.md) and [ADR 0008](0008-esp-now-remote.md)
- **Date:** 2026-12-03

## Context
Tuning happens at the couch, not at the PC. The values to tune are BLE RSSI thresholds, radar zones and range windows, and the detector's dwell and delay timings. Fast-changing values are hard to read on a live screen, and edge cases go by in a second.

The hardware also keeps growing (amp, motor, radar, display), and the ESP32 DevKit's onboard 3.3 V regulator and pins must not become the bottleneck.

## Decision
1. **A wide debug display:** a 256×64, 16-grey OLED over **SPI**, showing 8 lines × 42 chars on six pages starting with an overview. Originally the Newhaven NHD-3.12 (SSD1322); now a **2.08" SH1122 module** (ADR 0007).
2. **Freeze/page control** (button on GPIO 39 with an external pull-up; moved from 17 by ADR 0006).
   - Short press: freeze the screen while everything keeps running.
   - Long press: next page.
   - Now a **command** that the serial console and the ESP-NOW remote can also send (ADR 0008). The button is removed once the remote works (v0.7.0). The display stays as a status screen.
3. **A single telemetry snapshot** that every task writes into. The display and MQTT both read from it, so there is one source of truth for what's shown and what's sent.
4. **A power architecture with headroom:**
   - a 5 V main supply (now ≥ 3 A, ADR 0007);
   - a dedicated **3.3 V aux** buck for the display and haptic driver;
   - the DevKit regulator powers only the ESP32 and µA-level sensors.
5. **Power monitor** on the 5 V feed (I²C bus 0, 0x40): originally the INA260, now an **INA219 module** (ADR 0007). Live current, voltage and brown-out counts appear on the display and in telemetry.

## Consequences
- Tuning gets much faster. We also learn SPI, framebuffers, and our own display driver.
- **Cost:** about $45–55 in parts (after ADR 0007), a few more pins (SPI ×5, button ×1), and ~8 KB of RAM for the framebuffer.
- The power budget in [docs/hardware/power.md](../hardware/power.md) must be re-checked at each hardware milestone (PR template checkbox).
- The display has to dim or turn off at night (burn-in, light near the dog's sleeping area).
