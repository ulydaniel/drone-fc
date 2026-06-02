# Tools

Supporting scripts for bench testing and telemetry.

## Telemetry (`telemetry/`)

Python viewer for the Phase 4 ESP-NOW → USB dongle → laptop pipeline.

```bash
cd tools/telemetry
pip install -r requirements.txt
python viewer.py --port COM3
```

Packet format: `firmware/platformio/include/telem.h` and [`docs/03_COMMS.md`](../docs/03_COMMS.md) §4.
