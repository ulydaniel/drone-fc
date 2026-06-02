#ifndef PINS_H
#define PINS_H

// GPIO map — adjust to your wiring. Avoid ESP32 strapping/input-only pins.
// See hardware/wiring.md and docs/01_ARCHITECTURE.md §1.

static const int PIN_SDA = 21;   // I2C data  -> MPU6050 SDA
static const int PIN_SCL = 22;   // I2C clock -> MPU6050 SCL
static const int PIN_M1  = 25;   // ESC signal, motor 1 (front-right, CCW)
static const int PIN_M2  = 26;   // ESC signal, motor 2 (rear-left,  CCW)
static const int PIN_M3  = 27;   // ESC signal, motor 3 (front-left, CW )
static const int PIN_M4  = 14;   // ESC signal, motor 4 (rear-right, CW )

// ELRS CRSF UART (Phase 3) — pick a free UART pin; avoid GPIO 0, 2, 12, 15.
static const int PIN_RC_RX = 16;
static const int PIN_RC_TX = 17;

#endif
