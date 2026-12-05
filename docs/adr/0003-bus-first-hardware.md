# ADR 0003: Bus-first peripherals (I²C / I²S), at most one GPIO sensor

- **Status:** Accepted
- **Date:** 2026-12-03

## Context
This is a learning and portfolio project for an embedded/IoT career. Industry hardware mostly talks over shared buses. Being able to bring up I²C, I²S, SPI and UART peripherals from their datasheets is a core skill. Many single-pin GPIO modules would teach less and use up pins.

## Decision
- **Sensors:** HLK-LD2450 radar on **UART**, DFRobot C4001 radar on **I²C**, the BLE tag through the on-chip radio ([ADR 0006](0006-mmwave-radar-detection.md)). No GPIO sensor remains. GPIO interrupts are still learned through the buttons.
- **Actuators:** MAX98357A on **I²S**; DRV2605L and PCA9685 on **I²C**.
- **Two I²C buses:** bus 0 for sensors (SDA 21, SCL 22) and bus 1 for actuators (SDA 32, SCL 33). This keeps sensor reads and actuator commands apart, and shows using both of the ESP32's I²C controllers.
- We write our **own register-level drivers** to learn the protocols. Library use, where we choose it, is recorded in a later ADR.
- UI inputs (button, ADC knob) and the LED aren't counted as sensors.

## Consequences
- Fewer pins used, and the hardware is easy to expand (more I²C devices, an I²C mux).
- More up-front driver work, which is the point. A logic analyzer is recommended for debugging.
- Pull-up resistance on shared buses has to be checked.
- **SPI** is used by the debug OLED (VSPI, see [ADR 0004](0004-debug-display-and-power-monitoring.md)), and the LD2450 radar uses **UART2**, so the project covers I²C, I²S, SPI and UART.
