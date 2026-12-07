# Learning Resources (reading list per milestone)

These are the primary sources for each milestone. Read the listed sections **before** implementing, as step 1 of the learning loop in [../LEARNING-POLICY.md](../LEARNING-POLICY.md).

> **About links:** official sites sometimes reorganize their pages. If a link has moved, search for the **document title + section name** on the vendor's site. ESP-IDF links point at the `stable` docs. Once a version is pinned in CHECKPOINTS.md, switch the version selector on the page to match it.

## Always-useful references
| Topic | Source |
|---|---|
| ESP-IDF Programming Guide (home) | https://docs.espressif.com/projects/esp-idf/en/stable/esp32/ |
| ESP32 Datasheet | https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf |
| ESP32 Technical Reference Manual (peripherals, registers) | https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf |
| ESP-IDF example projects (read, don't copy) | https://github.com/espressif/esp-idf/tree/master/examples |
| FreeRTOS documentation and the free book *Mastering the FreeRTOS Real Time Kernel* | https://www.freertos.org/Documentation/ |
| Book: *Making Embedded Systems* (2nd ed.), Elecia White | O'Reilly: architecture, state machines, debugging |
| Book: *Test-Driven Development for Embedded C*, James Grenning | Pragmatic Bookshelf: host testing and hardware abstraction |
| Book: *Practical UML Statecharts in C/C++*, Miro Samek | Event-driven state machines (detector FSM) |

## Step 0: Git and project practice
- Pro Git book (free): https://git-scm.com/book. Ch. 2 (basics) and Ch. 3 (branching)
- Conventional Commits: https://www.conventionalcommits.org/
- Semantic Versioning: https://semver.org/
- Architecture Decision Records: https://adr.github.io/ (Michael Nygard's original template is linked there)

## v0.0.1: Toolchain and skeleton
Links point to the *stable* docs; pick **v6.1** in each page's version selector to match the pinned ESP-IDF.

- **Get Started** (VS Code extension and CLI): [Get Started](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html), [Windows setup](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/windows-setup.html) (environment activation), [Establish Serial Connection](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/establish-serial-connection.html) (USB-serial chip, UART0)
- **Build System** (components, `CMakeLists.txt`, `idf_component_register`): [Build System](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/build-system.html): *Example Project*, *Minimal Example CMakeLists*, *Component CMakeLists Files*, *Component Requirements*, *Using the Build System*
- **idf.py** (commands, options, `--help`): [idf.py](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/tools/idf-py.html)
- **Kconfig / menuconfig** and `sdkconfig.defaults`: [Project Configuration](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/kconfig.html), [Custom sdkconfig defaults](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/build-system.html#custom-sdkconfig-defaults), [Configuration Options Reference](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/kconfig-reference.html) (e.g. flash size)
- **C++ support** (`app_main`, exceptions/RTTI flags, language standard): [C++ Support](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/cplusplus.html)
- **Start-up** (what runs before and after `app_main`): [Application Startup Flow](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/startup.html)
- **Board pinout** (DOIT DevKit V1, 30-pin): [ESP32-DevKit-V1-Pinout-Diagram.png](../hardware/ESP32-DevKit-V1-Pinout-Diagram.png). Check pins against the [ESP32-WROOM-32 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32_datasheet_en.pdf) (*Pin Definitions*) and the [ESP32 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf) (*Strapping Pins*). Onboard blue LED = GPIO 2, BOOT = GPIO 0, USB-serial = CP2102 on UART0 (GPIO 1/3)
- **GitHub Actions**: [GitHub Actions docs](https://docs.github.com/actions), and the [`espressif/esp-idf-ci-action`](https://github.com/espressif/esp-idf-ci-action) README

## v0.1.0: I²S audio
Pick **v6.1** in the ESP-IDF docs' version selector.

- **I²S, the protocol:** NXP [I²S bus specification (UM11732)](https://www.nxp.com/docs/en/user-manual/UM11732.pdf): the three lines (bit clock, word select, data) and the frame timing
- **ESP-IDF I2S driver:** [I2S](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2s.html): *Standard Mode* (TX), *Data Transport*, the slot and data-width tables, and *Application Notes* (DMA buffer sizing). Note the ESP32 note under the mono tables: **16-bit mono data is swapped every two samples on the original ESP32**
- **Example in your install:** `E:\Repos\esp\.espressif\v6.1.1\esp-idf\examples\peripherals\i2s\i2s_basic\i2s_std`. Read it; don't copy it
- **ESP32 hardware:** [ESP32 Technical Reference Manual](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf), I2S chapter (optional, for how the peripheral and its DMA work underneath the driver)
- **MAX98357A:** [datasheet (PDF)](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX98357A-MAX98357B.pdf): pin description, the **SD_MODE** table (shutdown / left / right / (L+R)/2), the **GAIN** table, supported sample rates, and the I²S timing diagram
- **Wiring guide:** [Adafruit MAX98357 learn guide](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp) (pinouts and the SD/GAIN resistors on their board; clones may differ)
- **FreeRTOS tasks and queues:** [ESP-IDF FreeRTOS overview](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/freertos.html) and the free [FreeRTOS kernel book](https://github.com/FreeRTOS/FreeRTOS-Kernel-Book) (chapters on task management and queue management)
- **Digital audio synthesis:** sampling rate and Nyquist, phase-accumulator oscillators, ADSR envelopes. Analog Devices [MT-085: Fundamentals of Direct Digital Synthesis](https://www.analog.com/media/en/training-seminars/tutorials/MT-085.pdf)
- **Components:** [Build System → Component CMakeLists Files](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/build-system.html#component-cmakelists-files) and `idf.py create-component` for the first `bus/` and `deterrent/` components
- **Host unit tests:** [Running Applications on Host](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/host-apps.html) (the Linux target; on Windows this needs WSL, so decide the approach when you reach that item)

### v0.1.0 concept check
Answer these in your own words before or while you write the code:
1. What does each of the three I²S lines (BCLK, LRC/WS, DIN) carry, and how does the bit clock rate follow from the sample rate, bit depth and number of channels?
2. What is DMA, and why does the I2S driver use DMA buffers instead of the CPU writing each sample?
3. How does the MAX98357A's SD_MODE pin choose left, right or mixed audio, and what happens if it's left floating on a board with no pull-up resistor?
4. What does the GAIN pin set, and why start with a low gain for a dog-welfare device?
5. Why is 16 kHz enough for chimes? What's the highest frequency it can reproduce?
6. How does a phase accumulator produce a tone of a given frequency from a sine table?
7. What is an envelope (attack/decay), and why does a note without one click?
8. Why does audio run in its own FreeRTOS task fed by a queue, instead of being called directly from the code that decides to play a chime?

## v0.2.0: Power rails and debug display
- **Power design basics:** linear regulators vs buck converters and why the AMS1117 heats up (search "LDO power dissipation (Vin − Vout) × I"); decoupling and bulk capacitors
- AMS1117 datasheet (Advanced Monolithic Systems): dropout voltage, output capacitor for stability, thermal resistance
- INA219 datasheet (TI): https://www.ti.com/product/INA219. Register map, PGA shunt ranges (±40 to ±320 mV), **calibration register and current LSB**, ADC resolution and averaging
- **I²C fundamentals:** NXP *UM10204 I²C-bus specification and user manual* (addressing, pull-ups, rise time)
- ESP-IDF **I2C master** driver (bus/device handles, `i2c_master_transmit_receive`): *API Reference → Peripherals → I2C*
- ESP-IDF **SPI Master** driver (transactions, DMA, queued vs polling): *API Reference → Peripherals → SPI Master Driver*
- **SH1122** controller datasheet (Sino Wealth): command table, display RAM layout, grey-scale levels, SPI timing. Plus the module seller's pinout/interface-select notes
- Framebuffers and bitmap fonts: search "monochrome/greyscale framebuffer bit packing"
- Brown-out detection and reset reasons: ESP-IDF *API Reference → System → Miscellaneous System APIs* (`esp_reset_reason`)
- Mutexes and shared data (the telemetry snapshot): FreeRTOS book, chapter on resource management
- ESP-IDF **GPIO** and interrupts (`gpio_isr_handler_add`, for the freeze button; ISR-safe queue calls): *API Reference → Peripherals → GPIO*; FreeRTOS book, chapter on interrupt management (`...FromISR` APIs)

## v0.3.0: Haptics
- DRV2605L datasheet (TI): https://www.ti.com/product/DRV2605L. Initialization procedure, ERM mode, waveform library and effect IDs, auto-calibration

## v0.4.0: mmWave radar
- **HLK-LD2450 user manual + serial protocol (Hi-Link):** frame header/footer, target record layout, sign-magnitude X/Y, config mode, zone-filter command. One public copy: https://www.elemon.com.ar/images/productos/hojas-de-datos/radar-modulos/hlk-ld2450.pdf (prefer the newest version from Hi-Link if you can get it)
- ESPHome LD2450 component docs, a second view of what the radar reports and how zones are set: https://esphome.io/components/sensor/ld2450/ (read for understanding; our parser is our own)
- ESP-IDF **UART** driver (`uart_driver_install`, ring buffers, the **event queue**, `uart_read_bytes`): *API Reference → Peripherals → UART*
- **FMCW radar basics:** how a chirp turns into distance and speed (search "FMCW radar basics", e.g. TI's *Introduction to mmWave sensing: FMCW radars* training)
- **Binary frame parsing:** state-machine parsers, resyncing on a header, endianness, sign-magnitude vs two's complement (search "byte stream framing state machine")
- **Point-in-polygon:** the ray-casting (even–odd) algorithm (Wikipedia: *Point in polygon*)
- **Zone latch:** a small state machine per zone (empty → occupied → released on exit / tag away / timeout); "line segment crossing" for detecting an exit across a zone edge
- Fallback only: DFRobot C4001 (SEN0610) wiki: https://wiki.dfrobot.com/SKU_SEN0610_Gravity_C4001_mmWave_Presence_Sensor_12m_I2C_UART

## v0.5.0: BLE collar tag
- ESP-IDF **NimBLE** (host stack, GAP observer / scanning): *API Reference → Bluetooth → NimBLE-based host APIs*, and the `examples/bluetooth/nimble` folder
- Bluetooth basics: advertising channels, advertising intervals, RSSI. Bluetooth SIG resources: https://www.bluetooth.com/learn-about-bluetooth/
- Apple iBeacon format (UUID/major/minor): https://developer.apple.com/ibeacon/
- **Wi-Fi/BLE coexistence:** ESP-IDF *API Guides → RF Coexistence*
- **Filtering algorithms:** median filter, exponential moving average, hysteresis/Schmitt-trigger thresholds (Wikipedia: *Median filter*, *Exponential smoothing*, *Schmitt trigger* are good starting points)

## v0.6.0: Detection logic and UI
- **State machines:** Samek's book (above); Embedded Artistry articles on state machines: https://embeddedartistry.com/
- ESP-IDF **ADC oneshot + calibration**: *API Reference → Peripherals → ADC Oneshot Mode Driver* and *ADC Calibration Driver*. Note that ADC2 can't be used together with Wi-Fi
- ESP-IDF **NVS** (non-volatile storage): *API Reference → Storage → Non-Volatile Storage Library*
- **Button debouncing:** Jack Ganssle, *A Guide to Debouncing* (ganssle.com)
- **Host unit testing** in ESP-IDF (running code on Linux / host tests): *API Guides → Unit Testing* and *Running Applications on Host*

## v0.7.0: ESP-NOW remote
- ESP-IDF **ESP-NOW**: *API Reference → Networking → ESP-NOW* (peers, PMK/LMK encryption, send/receive callbacks, payload size limit) and the `examples/wifi/espnow` example (read for understanding)
- Wi-Fi channels and why ESP-NOW peers must share one: *API Guides → Wi-Fi Driver* (channel and ESP-NOW sections)
- **Message design:** versioned structs, sequence numbers, duplicate rejection, endianness and packing (search "designing binary message formats embedded")
- ESP-IDF **console** component (for the serial `freeze`/`page` commands): *API Reference → System → Console*
- Building more than one app in a repo: *API Guides → Build System*

## v0.8.0: Broker and MQTT
- **MQTT concepts:** HiveMQ *MQTT Essentials* series: https://www.hivemq.com/mqtt/mqtt-essentials/ (QoS, retained messages, last will)
- MQTT specification (OASIS): https://mqtt.org/mqtt-specification/
- ESP-IDF **ESP-MQTT** client: *API Reference → Application Protocols → ESP-MQTT*
- ESP-IDF **Wi-Fi** station and event loop: *API Guides → Wi-Fi Driver*; *API Reference → System → Event Loop Library*
- Eclipse Mosquitto docs (auth, `mosquitto.conf`): https://mosquitto.org/documentation/
- Docker Compose: https://docs.docker.com/compose/
- Tailscale docs: https://tailscale.com/kb

## v0.9.0: Phone and polish
- ESP-IDF **SNTP / system time**: *API Reference → System → System Time*
- Android MQTT dashboard app docs (IoT MQTT Panel, or whichever app is chosen)

## v1.0.0: Hardening
- ESP-IDF **OTA**: *API Reference → System → Over The Air Updates (OTA)*
- **Partition tables**: *API Guides → Partition Tables*
- **Wi-Fi provisioning**: *API Reference → Provisioning*
- **ESP-TLS / MQTT over TLS**: *API Reference → Application Protocols → ESP-TLS*
- **Watchdogs**: *API Reference → System → Watchdogs*
- **Security** (flash encryption, secure boot; read before ever enabling them, because eFuses are one-time): *Security Guides*
