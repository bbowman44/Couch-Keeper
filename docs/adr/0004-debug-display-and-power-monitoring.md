# ADR 0004: Debug display, freeze button and power monitoring

- **Status:** Accepted
- **Date:** 2026-12-03

## Context
Tuning happens at the couch, not at the PC. The values to tune are BLE RSSI thresholds, radar zones and range windows, and the detector's dwell and delay timings. Fast-changing values are hard to read on a live screen, and edge cases go by in a second.

The hardware also keeps growing (amp, servo, motor, display), and the ESP32 DevKit's onboard 3.3 V regulator and pins must not become the bottleneck.

## Decision
1. **A large debug display.** Newhaven **NHD-3.12-25664UCY2**: 3.12", 256×64, SSD1322, over **SPI**. It shows 8 lines × 42 chars, on six pages starting with an overview. The Adafruit 1.5" SSD1327 (PID 4741) is the plug-and-play fallback.
2. **Freeze/page button** (GPIO 39, external pull-up; moved from 17 by ADR 0006).
   - Short press: freeze the screen while everything keeps running.
   - Long press: next page.
   - **Removed in v0.7.0**, once MQTT `telemetry` carries the same data. The display stays as a status screen with auto-rotating pages.
3. **A single telemetry snapshot** that every task writes into. The display and MQTT both read from it, so there is one source of truth for what's shown and what's sent.
4. **A power architecture with headroom:**
   - 5 V 4 A main supply;
   - a dedicated **Pololu D24V10F3 3.3 V aux** buck for the display, haptic driver and PCA9685 logic;
   - the DevKit regulator powers only the ESP32 and µA-level sensors.
5. **INA260 power monitor** on the 5 V feed (I²C bus 0, 0x40). Live current, voltage and brown-out counts appear on the display and in telemetry.

## Consequences
- Tuning gets much faster. We also learn SPI, framebuffers, and our own display driver.
- **Cost:** about $85–100 more in parts, a few more pins (SPI ×5, button ×1), and ~8 KB of RAM for the framebuffer.
- The power budget in [docs/hardware/power.md](../hardware/power.md) must be re-checked at each hardware milestone (PR template checkbox).
- The display has to dim or turn off at night (burn-in, light near the dog's sleeping area).
