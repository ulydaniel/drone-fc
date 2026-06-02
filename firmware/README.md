# Firmware

Dual-toolchain layout for the DIY ESP32 flight controller (Path B).

| Path | Toolchain | Role |
|---|---|---|
| [`platformio/`](platformio/) | **PlatformIO** (primary) | Reproducible builds, native unit tests, `include/` headers |
| [`arduino/flight_controller/`](arduino/flight_controller/) | **Arduino IDE** | Open `flight_controller.ino` directly — no PlatformIO required |

**PlatformIO is the source of truth.** When you change flight logic, update
`platformio/src/main.cpp` first, then sync the Arduino `.ino` copy (or run a diff
before each flash from Arduino IDE).

## Quick start — PlatformIO

```bash
cd firmware/platformio
pio run                  # build
pio run -t upload        # flash ESP32
pio device monitor       # serial @ 115200 baud
pio test -e native       # run filter/PID math tests on your laptop
```

Requirements: [PlatformIO](https://platformio.org/) (VS Code extension or CLI) and
ESP32 board support via `platformio.ini`.

## Quick start — Arduino IDE

1. Install [Arduino IDE](https://www.arduino.cc/en/software) and the
   [ESP32 board package](https://docs.espressif.com/projects/arduino-esp32/en/latest/).
2. Install **ESP32Servo** via Library Manager.
3. Open `arduino/flight_controller/flight_controller.ino`.
4. Select your ESP32 board and port, then Upload.

## Before you flash

Read [`docs/00_PROJECT_STATUS.md`](../docs/00_PROJECT_STATUS.md) (safety) and follow
[`docs/02_ROADMAP.md`](../docs/02_ROADMAP.md) phase order. **Props stay off until Phase 2
exit test passes.**

## Local config

- Tunables: copy `platformio/include/config.h.example` → `platformio/include/config.local.h`
- Secrets (ESP-NOW MAC, WiFi): copy [`config/secrets.example.h`](../config/secrets.example.h)
  → `config/secrets.h` (both gitignored patterns)

## Module layout (future splits)

Placeholder READMEs under `platformio/lib/` map each subsystem to a roadmap phase.
Logic currently lives in `platformio/src/main.cpp` until Phase 2–3 refactoring.
