# Instructions for AI assistant sessions

This is **Couch-Keeper**: ESP32 (ESP-IDF, C++23/C17) firmware plus docs for a device that keeps a dog off the couch. The owner is learning embedded/IoT development, so **explain what you do and why**, and work in small steps.

## Read first, in this order
1. `PLANNING.md`: the design, roadmap, pin map and decisions.
2. `CHECKPOINTS.md`: what's done and the **next action**. Resume from the first unchecked item.
3. `docs/adr/`: decisions already made. Don't re-litigate them without the owner's say-so.

## Conventions
- **Branches:** `feat/…`, `fix/…`, `docs/…`, `ci/…`, `chore/…`. Never commit straight to `main`.
- **Commits:** [Conventional Commits](https://www.conventionalcommits.org/) (`feat(ble_tag): add RSSI filter`).
- **PRs:** one milestone sub-goal per PR. Fill in the PR template, including how it was tested on hardware.
- **Ask before** committing, pushing, or opening PRs, unless the owner already asked for it.
- **Never commit secrets** (Wi-Fi, MQTT credentials). They belong in git-ignored `sdkconfig.secrets` / NVS.
- **C++:** no exceptions or RTTI; use `esp_err_t` / `std::expected`. Tasks communicate only through queues and event groups. Keep the `detector` and `presence` logic hardware-free and unit-tested on the host.
- **Hardware:** follow the pin and bus map in PLANNING.md §14. If you change a pin, update PLANNING.md and the hardware docs in the same PR.

## Scope guardrails
- Detection is the BLE collar tag + STHS34PF80 IR + one PIR. Deterrents are the I²S chimes, the DRV2605L haptic motor and the PCA9685 servo flag. Debugging uses the SPI OLED + freeze button, and power is monitored by the INA260. Re-check `docs/hardware/power.md` whenever hardware is added. The backend is MQTT on a Raspberry Pi with an Android phone. Don't add other platforms or detection methods unless the owner asks.
- **Dog welfare rules are mandatory:** no continuous or harsh/ultrasonic sound, capped deter rounds, rate limit, cooldown, nothing active on the collar. See `docs/sound-design.md`.

## Before ending a session
- Tick the finished items in `CHECKPOINTS.md` (with date, branch, PR, SHA), update **Current status**, and add a row to the **Session log**.
