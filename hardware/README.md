# Hardware

Physical build assets for the Nighthawk / Phoenix 5" quadcopter with DIY ESP32 FC.

## Airframe

3D-printed **Nighthawk & Phoenix FPV Drone** by ProgrammaDan ([Printables](https://www.printables.com/),
CC BY-NC 4.0). Print arms A and B (×2 each); use TPU for guards and rear plate.

CAD files: [`cad/phoenix-drone.step`](cad/phoenix-drone.step),
[`cad/nighthawk-drone-v31.step`](cad/nighthawk-drone-v31.step).

## Path B BOM highlights

| Item | Notes |
|---|---|
| ESP32 dev board | WROOM-32 or S3 — runs the flight loop |
| MPU6050 IMU | I²C, bench start sensor |
| AM32 4-in-1 ESC 55A | Open firmware, DShot-capable; provides 5 V BEC |
| ELRS EP1 receiver | CRSF UART to ESP32 (Phase 3) |
| Emax ECO II 2207 ×4 | 2× CW, 2× CCW |
| 6S LiPo | Handle with care — see safety in [`docs/00_PROJECT_STATUS.md`](../docs/00_PROJECT_STATUS.md) |
| 2nd ESP32 (optional) | USB dongle for ESP-NOW laptop telemetry (Phase 4) |

The SKYSTARS F722 FC from some BOMs is **not used** on Path B (closed firmware).

## Wiring

See [`wiring.md`](wiring.md) for the default GPIO map and power notes.

## Schematic

[`schematic/Schematic_quadcopter_2025-02-08.svg`](schematic/Schematic_quadcopter_2025-02-08.svg)
