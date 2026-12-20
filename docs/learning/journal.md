# Learning Journal

The reflect step of the learning loop ([../LEARNING-POLICY.md](../LEARNING-POLICY.md)): one short entry per finished milestone, summarizing what was built, learned and decided. It turns into a record for the portfolio and a good review before interviews.

## Template
```
### YYYY-MM-DD: <milestone / checklist item>
**What I built / did:**
**What I learned (in my own words):**
**What confused me / open questions:**
**Sources I used (links + sections):**
```

---

<!-- Newest entries at the top -->

### 2026-12-12 to 2026-12-20: v0.1.0, from first I²S code to two tones
**What I built / did:** Wired the MAX98357A to the DevKit and wrote my first driver code in a `bus/` component: an I²S standard-mode TX channel (16 kHz, 16-bit mono, Philips) that plays a 1000 Hz tone for 2 s and a 500 Hz tone for 5 s, then turns the channel off. Created the command queue in `app_main` for the next milestones. Decided pure tones are all this device needs, dropped the melody synth, chime catalogue and unit test, and cut the whole checklist down to the finished product (v0.6.0), with everything after it optional.
**What I learned (in my own words):**
- The I²S driver life cycle: create the channel → configure standard mode → preload → enable → write → disable. Disable stops the clocks but keeps the channel, so it can be enabled again later. With `auto_clear_after_cb` the amp gets silence instead of old data when nothing new is written.
- The MAX98357**A** wants Philips format (one BCLK delay), not MSB.
- Everything the driver counts is in **bytes**. Byte rate = sample rate × bytes per sample × channels = 16000 × 2 × 1 = 32,000 bytes/s, so a 2048-byte buffer lasts 64 ms, and a sound plays for as long as I keep writing: total bytes = byte rate × seconds.
- Pitch = samples per cycle (16,000 ÷ frequency): 16 samples is 1000 Hz, 32 is 500 Hz. The buffer should hold a whole number of cycles or it clicks at every join. Loudness is the wave's peak; the max is 32767 because samples are **signed** 16-bit.
- CMake components: `SRCS` lists .cpp files, `INCLUDE_DIRS` the header folder, `REQUIRES` the components I use (the folder name after `esp-idf/components/`). A header includes only what its declarations need; each .cpp includes what it uses.
- C++ I'd forgotten: `static` outside a class means private to that .cpp file; namespaces instead of classes for plain functions; `constexpr` with the enum's own type (`gpio_num_t`); `enum class`; `nullptr`; passing a vector by reference (`&`) so the function fills it; `vector[i]` doesn't grow a vector (`push_back` does); `.data()` gives the pointer to the elements, `&vec` doesn't.
- FreeRTOS: a task function never returns, it deletes itself with `vTaskDelete(nullptr)`. In ESP-IDF the stack size is in bytes, not words like vanilla FreeRTOS. `xQueueCreate` is just a macro around `xQueueGenericCreate`.
- `ESP_LOGE` glues its format onto other string literals at compile time, so the format must be a literal; variables go in as arguments with `%s`.
**What confused me / open questions:** Bytes versus samples (my buffer ended up twice as big as the driver used). Why the build didn't catch an empty vector or `&w_buff`: they're legal C++, the compiler can't know. VS Code couldn't find the ESP-IDF headers until it was pointed at `build/compile_commands.json`. Stopping a tone that loops forever (made the loop finite).
**Sources I used (links + sections):** MAX98357A datasheet Rev 7 (p16 "Digital Audio Interface Modes", p19 "I2S and Left Justified Mode"); ESP-IDF I2S docs (Standard Mode, data transport); ESP-IDF Build System (component requirements); ESP-IDF FreeRTOS (IDF) docs (stack size in bytes); examples `i2s_std`, `i2s_recorder`, `generic_gpio`; `esp_log.h` / `esp_log_format.h`; cppreference (`std::vector`, references, `enum class`, `constexpr`).

### 2026-12-11: v0.1.0, how to go from a part to working code
**What I built / did:** Confirmed the amp has the SD_MODE pull-up (a "105" 1 MΩ resistor between SD and VIN, traces visible). Then stepped back from resources.md to work out how anyone learns to connect a new part to a microcontroller, before writing any I²S code.
**What I learned (in my own words):**
> "you have your part, and you already know your microcontroller. So you need to connect the two between each other. And there's a lot of things in between, which is the protocol you use, the types of microcontroller you're using, the type of part, what type of, I guess, language, C or C++, and how all of that is used in the programming for conjunction between them."

> "the order of operations that you should take is from part to datasheet for that part. And then you need to verify that the part is going to match your ESP32 or microcontroller in general. So you to make sure that it supports the protocol that you're trying to use, which in this case is I2S. And if it supports that, then you need to figure out how to use that protocol and set that up."

> "the major vendors that are typically used as much as they are because of their documentation ... who would want to use a microcontroller that doesn't have documentation and no one would know how to use if there were no resources available for it? ... And the same goes for parts. If it's well documented, has a data sheet, which is pretty much required for both the microcontroller and the part in order to use."

> "I can see why we started with [I²S] because of the simplicity of it ... instead of other ones with registers that we have to read data from and convert all of that information back into usable data."

The full chain: part → datasheet (pins, limits, protocol, data format, registers?) → is it compatible with my MCU (protocol, logic voltage, power, pins) → MCU docs, SDK and examples → open the channel with values from my design → talk to the part's registers if it has any → send or receive the data → structure it (tasks, timing) and verify. Every big vendor (Espressif, ST, Nordic, NXP, TI) gives the same set: datasheet, reference manual, SDK, examples, errata. ESP-IDF drivers follow configure → create handle → enable → use → disable.
**What confused me / open questions:** Where to start in resources.md. Answer: learn just enough for the next step (hardware path first), then code; don't try to learn everything up front.
**Sources I used (links + sections):** MAX98357A datasheet (SD_MODE table, input thresholds); ESP-IDF I2S docs (Standard mode); Elecia White, *Making Embedded Systems* (general approach).
**AI help used:** explanation only. No AI-generated code.

### 2026-12-10: v0.1.0, parts in and first soldering
**What I built / did:** The v0.1.0 parts arrived (soldering kit, flux pen, two MAX98357A amps, speakers) and I soldered the header pins, my first soldering. Also started using Neovim for the project: its clangd showed fake errors in `<iostream>` because it didn't know about the ESP32 cross-compiler; the fix is clangd's `--query-driver` flag.
**What I learned (in my own words):** clangd reads `build/compile_commands.json`, but it won't ask a cross-compiler for its system headers unless you allow it with `--query-driver`. Without that it guesses the wrong C library and `std::char_traits` falls apart. Firmware can't be "run" on the PC; running it means build, flash and monitor.
**What confused me / open questions:** Whether this amp clone has the SD_MODE pull-up resistor (without it the amp stays in shutdown).
**Sources I used (links + sections):** clangd system headers guide (query-driver); MAX98357A datasheet (SD_MODE).
**AI help used:** explanation and troubleshooting. No AI-generated code.

### 2026-12-07: v0.0.1, concept check and finishing the skeleton
**What I built / did:** Answered the v0.0.1 concept questions. Pinned C++23 for the whole project, saved the 4 MB flash size into `sdkconfig.defaults` with `idf.py save-defconfig`, stopped tracking `sdkconfig`, and added `.clang-format` and `.editorconfig`. Clean build, and the boot log now says 4 MB. Decided to skip CI for now since I'm the only one working on this. Merged it as PR #10 and tagged **v0.0.1** with a GitHub Release, so the toolchain milestone is done.
**What I learned (in my own words):** `sdkconfig` is generated and holds hundreds of values; `sdkconfig.defaults` holds only what I chose, so that's the file to commit. Menuconfig writes `sdkconfig`, and the build turns it into `build/config/sdkconfig.h`. A component is just a folder with its own `CMakeLists.txt` that becomes a library; only `main` has `app_main`. `${COMPONENT_LIB}` only exists inside a component, which is why my first C++ standard line broke CMake (and with it menuconfig). Project-wide flags go after `project()` with `idf_build_set_property`.
**What confused me / open questions:** Why one bad CMake line stopped menuconfig from opening (it runs the configure step first). Line endings on Windows vs LF.
**Sources I used (links + sections):** ESP-IDF Build System (component requirements, build properties), C++ Support, Application Startup Flow, Project Configuration.
**AI help used:** explanation and review. AI-generated config: the C++23 line in `CMakeLists.txt`, `.clang-format`, `.editorconfig`, the `sdkconfig` line in `.gitignore`.

### 2026-12-06: v0.0.1, toolchain, hello_world and blink
**What I built / did:** Installed ESP-IDF v6.1.1 with the installation manager (took a while). Found my board has a CP2102 and an ESP32-D0WD-V3 rev 3.1 with 4 MB flash. Built and flashed hello_world and blink, then wrote the first Couch-Keeper skeleton by hand (`CMakeLists.txt`, `main/CMakeLists.txt`, `couch_keeper_main.cpp`) and got "Hello World!" on the monitor.
**What I learned (in my own words):** You need the ESP-IDF PowerShell (or its activation script) or `idf.py` isn't found. The build goes CMake → Ninja → esptool, and `idf.py` is mostly a wrapper around those tools; the VS Code extension calls the same tools. Kconfig options live in `Kconfig` files, values in `sdkconfig`, and code sees them as `CONFIG_` macros. `app_main` must be called exactly that, return `void` and be `extern "C"`; the file name can be anything.
**What confused me / open questions:** The blink example blinked GPIO 5, not my board's LED on GPIO 2, so I changed it in menuconfig. "OpenOCD failed to start" was the VS Code flash method set to JTAG; UART fixed it. hello_world said 2 MB but the chip is 4 MB (that's just the config default).
**Sources I used (links + sections):** ESP-IDF Get Started, Build System, Project Configuration, C++ Support; esptool docs; a DOIT DevKit V1 pinout diagram.
**AI help used:** explanation and doc pointers. No AI-generated code.

### 2026-12-03 to 2026-12-05: Step 0, planning
**What I built / did:** Planned the whole project: the design, roadmap, pin map, ADRs and the learning policy. Moved couch sensing from PIR to an mmWave radar, then cut the hardware down to a minimal set (BLE collar beacon, one LD2450 radar, chime and vibration, an OLED for debugging) with a spare ESP32 as an ESP-NOW remote later. Built the parts list from my Amazon cart and set things up to buy parts per milestone instead of all at once.
**What I learned (in my own words):** How to pick parts that won't fight each other (INA219 over INA226 for our current range, a fixed 3.3 V regulator instead of an adjustable buck), and why my Samsung SmartTag2 can't be used as the collar beacon.
**What confused me / open questions:** Which broker host to use; decided to leave that until v0.8.0.
**Sources I used (links + sections):** Part datasheets and listings linked in `docs/hardware/`.
**AI help used:** planning and docs written with Claude. No project code.
