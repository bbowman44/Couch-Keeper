# Couch-Keeper 🛋️🐕

An ESP32 device that keeps a large dog off the couch at night.

A **BLE collar tag** identifies the dog, and an **mmWave radar** checks that he is on the couch. When both agree, the device plays a gentle warning chime. If he stays, it moves on to a short, dog-safe deterrent: a chime and a vibration rattle. A small **ESP-NOW remote** arms it and controls the debug display, and every event is reported to an Android phone over **MQTT**.

Built with **ESP-IDF** (FreeRTOS) in **C++23**. Peripherals sit on **I²C**, **I²S**, **SPI** and **UART**.

> 🚧 **Status:** planning complete, firmware not started yet. See [CHECKPOINTS.md](CHECKPOINTS.md).

## 📚 Learning-first project
This project exists so its owner can **learn** embedded and IoT development. AI assistants act as **teachers, not authors**. They explain, cite documentation and review code, but they don't write the project's code unless the owner explicitly opts in. See **[docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md)**.

## Docs
- [docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md): how AI may and may not help
- [docs/learning/resources.md](docs/learning/resources.md): reading list per milestone
- [docs/learning/journal.md](docs/learning/journal.md): learning journal
- [PLANNING.md](PLANNING.md): design, architecture, pin map, roadmap
- [CHECKPOINTS.md](CHECKPOINTS.md): progress and the next step
- [docs/hardware/parts-list.md](docs/hardware/parts-list.md): the minimal parts kit (checklist)
- [docs/adr/](docs/adr/): Architecture Decision Records
- [docs/sound-design.md](docs/sound-design.md): chimes and dog-welfare rules

## Build
_Coming in v0.0.1_ (ESP-IDF version to be pinned here).
