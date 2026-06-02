# IMU module (Phase 0–1)

**Owner phases:** 0 (bench read), 1 (attitude estimation)

**Doc reference:** [`docs/01_ARCHITECTURE.md`](../../../docs/01_ARCHITECTURE.md) §2–3

**Current location:** `src/main.cpp` — `readIMU()`, `calibrateGyro()`, `updateAttitude()`

Split into `lib/imu/` when Phase 2 adds motor output and the main file grows unwieldy.
