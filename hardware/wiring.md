# Wiring reference

Condensed pin map for Path B (DIY ESP32 flight controller). See
[`docs/01_ARCHITECTURE.md`](../docs/01_ARCHITECTURE.md) for motor layout and safety.

## ESP32 GPIO assignments (default)

| Signal | GPIO | Notes |
|---|---|---|
| I2C SDA (MPU6050) | 21 | 3.3 V logic |
| I2C SCL (MPU6050) | 22 | 400 kHz fast mode |
| ESC M1 (front-right, CCW) | 25 | PWM via ESP32Servo |
| ESC M2 (rear-left, CCW) | 26 | |
| ESC M3 (front-left, CW) | 27 | |
| ESC M4 (rear-right, CW) | 14 | |
| ELRS CRSF RX (Phase 3) | 16 | UART — avoid strapping pins |
| ELRS CRSF TX (Phase 3) | 17 | |

**Avoid for general I/O:** GPIO 0, 2, 12, 15 (boot/strapping). See ESP32-WROOM datasheet.

## Power

| Connection | Notes |
|---|---|
| MPU6050 VCC | 3.3 V from ESP32 |
| MPU6050 GND | Common ground with ESC BEC |
| ESP32 5 V | From 4-in-1 ESC BEC (AM32 55A typical) |
| ESC power | 6S LiPo via XT60 — **never short** |
| ESC signal GND | **Must share ground** with ESP32 |

## Motor layout (X configuration)

```
        FRONT
   M3(CW)   M1(CCW)
      \       /
       \     /
        \   /
         \ /
          X
         / \
        /   \
       /     \
   M2(CCW)  M4(CW)
        REAR
```

Verify spin direction with **props off** before flight. Swap any two motor phase wires
to reverse a motor.

## Schematic and CAD

- Wiring diagram: [`schematic/Schematic_quadcopter_2025-02-08.svg`](schematic/Schematic_quadcopter_2025-02-08.svg)
- 3D models: [`cad/`](cad/) (Nighthawk / Phoenix STEP files)
