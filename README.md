# drone-fc

Custom **ESP32 flight controller** for the 3D-printed [Nighthawk / Phoenix](https://www.printables.com/) 5" FPV quadcopter. Program the microcontroller from scratch — IMU fusion, PID loops, motor mixing, RC link, and laptop telemetry — following a phased bench-to-flight roadmap.

**Path:** DIY ESP32 FC (Path B) — you write the flight loop; ELRS for RC; ESP-NOW for laptop data.

**Current phase:** [Phase 0 — Bench setup](docs/00_PROJECT_STATUS.md) — planning complete, hardware not yet wired.

---

## Safety first

A 5" quad on 6S power is a **serious injury hazard**. Before powering anything:

- **Props OFF** until [Phase 2 exit test](docs/02_ROADMAP.md) passes — props go on **last**.
- Keep a **throttle-cut / kill switch** within reach whenever motors can spin.
- Never short the XT60; treat LiPo packs with care.

Full checklist: [`docs/00_PROJECT_STATUS.md`](docs/00_PROJECT_STATUS.md)

---

## How a quad actually flies (no servos)

A quadcopter has **no steering surfaces**. It moves by changing the speed of four motors:

| You want to… | The drone does… |
|---|---|
| Climb | Speed up all 4 motors equally |
| Roll right | Speed up the 2 left motors, slow the 2 right |
| Pitch forward | Speed up the 2 rear motors, slow the 2 front |
| Yaw right | Speed up CCW motors, slow CW motors |

The `Servo` / `ESP32Servo` library appears in code only because it generates **PWM pulses for ESCs** — not physical servos. See [`docs/01_ARCHITECTURE.md`](docs/01_ARCHITECTURE.md).

---

## Repository layout

```
drone-fc/
├── README.md                 ← you are here
├── docs/                     ← architecture, roadmap, status
├── firmware/
│   ├── platformio/           ← primary (PlatformIO + unit tests)
│   └── arduino/              ← Arduino IDE copy
├── hardware/                 ← wiring, schematic, CAD
├── tools/telemetry/          ← Python viewer (Phase 4)
└── config/                   ← secrets template (copy locally, gitignored)
```

---

## Quick start

### PlatformIO (recommended)

```bash
git clone <your-repo-url>
cd drone-fc/firmware/platformio
pio run                  # build
pio run -t upload        # flash ESP32
pio device monitor       # serial @ 115200
pio test -e native       # run filter/PID math tests on laptop
```

Install [PlatformIO](https://platformio.org/) (VS Code extension or CLI).

### Arduino IDE

1. Install ESP32 board support and **ESP32Servo** library.
2. Open [`firmware/arduino/flight_controller/flight_controller.ino`](firmware/arduino/flight_controller/flight_controller.ino).
3. Upload to your board.

See [`firmware/README.md`](firmware/README.md) for details. **PlatformIO is the source of truth** — sync the `.ino` when you change `main.cpp`.

### Local secrets (optional, Phase 4+)

```bash
cp config/secrets.example.h config/secrets.h   # gitignored — ESP-NOW MAC, WiFi
```

Never commit `config/secrets.h`, `**/config.local.h`, or ELRS bind backups.

---

## Reading order

1. [`docs/00_PROJECT_STATUS.md`](docs/00_PROJECT_STATUS.md) — safety + phase checklist
2. [`docs/02_ROADMAP.md`](docs/02_ROADMAP.md) — how to execute, in safe order
3. [`docs/01_ARCHITECTURE.md`](docs/01_ARCHITECTURE.md) — control loop building blocks
4. [`firmware/platformio/src/main.cpp`](firmware/platformio/src/main.cpp) — starter code
5. [`docs/03_COMMS.md`](docs/03_COMMS.md) — when you reach RC / telemetry
6. [`docs/04_TOOLS_AND_SIMULATION.md`](docs/04_TOOLS_AND_SIMULATION.md) — simulators and tests

Full index: [`docs/README.md`](docs/README.md)

---

## Hardware

- **Airframe:** Nighthawk & Phoenix by ProgrammaDan (Printables, **CC BY-NC 4.0** — non-commercial, attribution required)
- **Pin map & BOM:** [`hardware/wiring.md`](hardware/wiring.md), [`hardware/README.md`](hardware/README.md)
- **Schematic:** [`hardware/schematic/`](hardware/schematic/)
- **CAD:** [`hardware/cad/`](hardware/cad/)

Large STEP files are in `hardware/cad/`. If any file exceeds GitHub’s 100 MB limit, use [Git LFS](https://git-lfs.github.com/).

---

## Contributing

- Do **not** commit secrets, MAC addresses, WiFi passwords, or ELRS bind phrases.
- Update [`docs/00_PROJECT_STATUS.md`](docs/00_PROJECT_STATUS.md) checkboxes as you complete phases.
- Keep the airframe license non-commercial; credit ProgrammaDan for the print design.

---

## License note

Project firmware and docs: your repo license (add a `LICENSE` file as you prefer).

Airframe 3D model: **CC BY-NC 4.0** (ProgrammaDan) — non-commercial use with attribution.
