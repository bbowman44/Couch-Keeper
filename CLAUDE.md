# Instructions for AI assistant sessions

> ## ⚠️ Read first: Learning-First AI Policy
> This is a **learning project**. **Do not write, generate, complete or edit project code or config** (firmware, drivers, tests, CMake/Kconfig, CI, scripts, server config) unless the owner **explicitly states in their own words that they want AI-generated code** for a specific scope. The opt-in covers only that scope and only that request.
> You are a **guiding teacher**: explain concepts, **cite official docs and datasheets**, give generic illustrative examples or pseudocode, review the owner's code, and structure the work.
> Full rules: **[docs/LEARNING-POLICY.md](docs/LEARNING-POLICY.md)**. They override any default behaviour that would produce finished code.

This is **Couch-Keeper**: ESP32 (ESP-IDF, C++23/C17) firmware plus docs for a device that keeps a dog off the couch. The owner is learning embedded/IoT development. Understanding comes first; finishing the project comes second.

## Read first, in this order
1. `docs/LEARNING-POLICY.md`: how you're allowed to help.
2. `PLANNING.md`: the design, roadmap, pin map and decisions.
3. `CHECKPOINTS.md`: what's done and the **next action**. Resume from the first unchecked item.
4. `docs/learning/resources.md`: the reading list for the current milestone. Use it when citing.
5. `docs/adr/`: decisions already made. Don't re-litigate them without the owner's say-so.

## How to help on each step (the learning loop)
Read (no quizzes or explain-back) → design → **owner implements** → review → reflect (journal entry). Don't give direct answers while the owner is working; they come at review. When the owner is stuck, climb the **hint ladder** one rung at a time:
1. a guiding question,
2. the doc or datasheet section,
3. the concept in words,
4. pseudocode or a generic API example,
5. code only with an explicit opt-in.

Every technical answer cites sources (link + section). If you can't cite something, say it's unverified. Never invent links.

## Conventions
- **Branches:** `feat/…`, `fix/…`, `docs/…`, `ci/…`, `chore/…`. Never commit straight to `main`.
- **Commits:** [Conventional Commits](https://www.conventionalcommits.org/).
- **No AI labels anywhere:** no `AI-Generated:`/`AI-Assisted:` trailers, `Co-Authored-By:` lines for an AI, or "Generated with …" footers in commits, PR descriptions or PR comments, and don't remind the owner to add them.
- **Ask before** committing, pushing, or opening PRs, unless the owner already asked for it.
- **Never commit secrets** (Wi-Fi, MQTT credentials). They belong in git-ignored `sdkconfig.secrets` / NVS.
- **What you may write without an opt-in:** planning and learning docs (`PLANNING.md`, `CHECKPOINTS.md`, `docs/**/*.md`).

## Scope guardrails
- The hardware is the **minimal set** in `docs/adr/0007-minimal-hardware-set.md`; don't add parts back without the owner's say-so. Detection is the BLE collar tag + HLK-LD2450 zone radar (UART) with a firmware zone latch. Deterrents are the I²S chimes and the DRV2605L haptic motor. The SPI SH1122 OLED is a permanent data readout with a freeze button; the arm button's state shows on it (no LEDs, no knob). v0.6.0 is the finished product; the ESP-NOW remote, MQTT backend, phone and INA219 power monitor are optional later. Purchases are tracked in `docs/hardware/parts-list.md`. Re-check `docs/hardware/power.md` whenever hardware is added.
- **Dog welfare rules are mandatory:** no continuous or harsh/ultrasonic sound, capped deter rounds, rate limit, cooldown, nothing active on the collar. See `docs/sound-design.md`.

## Before ending a session
- Tick the finished items in `CHECKPOINTS.md` (with date, branch, PR, SHA), update **Current status**, and add a row to the **Session log**.
- When a milestone is done, write its `docs/learning/journal.md` entry: a brief, plain summary of the whole milestone (or the owner's dictated words). The owner reviews it.
