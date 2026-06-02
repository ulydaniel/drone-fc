#ifndef TELEM_H
#define TELEM_H

#include <stdint.h>

/*
 * Packed telemetry struct for ESP-NOW downlink (Phase 4).
 * See docs/03_COMMS.md §4 — both drone and dongle must share this layout.
 */
typedef struct __attribute__((packed)) {
    uint32_t t_ms;        // timestamp
    int16_t  roll_cdeg;   // attitude in centidegrees
    int16_t  pitch_cdeg;
    int16_t  yaw_cdeg;
    uint16_t vbat_mv;     // battery millivolts
    uint16_t loop_hz;     // measured control loop rate
    uint8_t  armed;       // bitfield: armed, mode, failsafe...
    uint8_t  crc;         // integrity check
} telem_t;

#endif
