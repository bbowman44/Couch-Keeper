# Couch-Keeper 🛋️🐕

An ESP32 device that keeps a large dog off the couch at night.

A **BLE collar tag** identifies the dog, and an **infrared presence sensor** checks that he is at the couch. When both agree, the device plays a gentle warning chime. If he stays, it moves on to a short, dog-safe deterrent: chime, vibration rattle and a pop-up flag. Every event is reported to an Android phone over **MQTT**, and the device can be armed or disarmed from a button or from the phone.

Built with **ESP-IDF** (FreeRTOS) in **C++23**. Peripherals sit on **I²C** and **I²S** buses.

> 🚧 **Status:** planning complete, firmware not started yet. See [CHECKPOINTS.md](CHECKPOINTS.md).

## Docs
- [PLANNING.md](PLANNING.md): design, architecture, pin map, roadmap
- [CHECKPOINTS.md](CHECKPOINTS.md): progress and the next step
- [docs/hardware/parts-list.md](docs/hardware/parts-list.md): exact parts to buy
- [docs/adr/](docs/adr/): Architecture Decision Records
- [docs/sound-design.md](docs/sound-design.md): chimes and dog-welfare rules

## Build
_Coming in v0.0.1_ (ESP-IDF version to be pinned here).
