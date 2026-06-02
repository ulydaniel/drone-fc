#!/usr/bin/env python3
"""
Telemetry viewer stub — Phase 4.

Reads framed binary telemetry from the ESP32 USB dongle over serial and displays
attitude, battery, and loop rate. Packet layout matches telem_t in
firmware/platformio/include/telem.h (see docs/03_COMMS.md §4).
"""

import argparse
import struct
import sys

try:
    import serial
except ImportError:
    print("Install dependencies: pip install -r requirements.txt", file=sys.stderr)
    sys.exit(1)

# telem_t: uint32 t_ms, int16 roll/pitch/yaw cdeg, uint16 vbat_mv, uint16 loop_hz,
#          uint8 armed, uint8 crc  (16 bytes packed)
TELEM_STRUCT = struct.Struct("<IhhhHHBB")
TELEM_SIZE = TELEM_STRUCT.size


def parse_telem(payload: bytes):
    if len(payload) < TELEM_SIZE:
        return None
    t_ms, roll, pitch, yaw, vbat_mv, loop_hz, armed, crc = TELEM_STRUCT.unpack_from(
        payload
    )
    return {
        "t_ms": t_ms,
        "roll_deg": roll / 100.0,
        "pitch_deg": pitch / 100.0,
        "yaw_deg": yaw / 100.0,
        "vbat_v": vbat_mv / 1000.0,
        "loop_hz": loop_hz,
        "armed": bool(armed & 0x01),
        "crc": crc,
    }


def main():
    parser = argparse.ArgumentParser(description="Drone FC telemetry viewer (stub)")
    parser.add_argument(
        "--port", default="COM3", help="Serial port for ESP32 dongle (e.g. COM3, /dev/ttyUSB0)"
    )
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    print(f"Opening {args.port} @ {args.baud} baud...")
    print("Phase 4 TODO: implement framed packet sync and live display.")

    with serial.Serial(args.port, args.baud, timeout=1) as ser:
        while True:
            raw = ser.read(TELEM_SIZE)
            if len(raw) == TELEM_SIZE:
                telem = parse_telem(raw)
                if telem:
                    print(
                        f"t={telem['t_ms']}ms "
                        f"R={telem['roll_deg']:.1f} P={telem['pitch_deg']:.1f} "
                        f"Y={telem['yaw_deg']:.1f} "
                        f"V={telem['vbat_v']:.2f}V "
                        f"Hz={telem['loop_hz']} "
                        f"armed={telem['armed']}"
                    )


if __name__ == "__main__":
    main()
