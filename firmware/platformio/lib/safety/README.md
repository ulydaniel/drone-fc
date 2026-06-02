# Safety module (Phase 2)

**Owner phases:** 2 (arming, failsafe, I-term reset)

**Doc reference:** [`docs/01_ARCHITECTURE.md`](../../../docs/01_ARCHITECTURE.md) §8

**Current location:** `updateSafety()`, disarm gate in `loop()` in `src/main.cpp`

Mandatory exit test: witness motors cut on link loss before attaching props.
