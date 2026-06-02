/* =============================================================================
 * main.cpp — Custom ESP32 flight controller for the Nighthawk/Phoenix 5" quad.
 *
 * SKELETON aligned with docs/01_ARCHITECTURE.md. Pure-math blocks (filter, PID,
 * mixer, safety) are implemented; hardware-specific bits (RC, telemetry) are
 * stubbed with phase TODOs.
 *
 * READ docs/01_ARCHITECTURE.md and docs/02_ROADMAP.md before flashing.
 * SAFETY: PROPS OFF until Phase 2 exit test. Keep a kill switch in reach.
 * ============================================================================= */

#include <Wire.h>
#include <ESP32Servo.h>

#include "config.h"
#include "pins.h"
#include "telem.h"

Servo esc1, esc2, esc3, esc4;

static const uint8_t MPU_ADDR       = 0x68;
static const uint8_t REG_PWR_MGMT1  = 0x6B;
static const uint8_t REG_ACCEL_XOUT = 0x3B;
static const float ACC_LSB_PER_G    = 16384.0f;
static const float GYR_LSB_PER_DPS  = 131.0f;

float gyroBiasX = 0, gyroBiasY = 0, gyroBiasZ = 0;

float rollDeg = 0, pitchDeg = 0;
float yawDeg  = 0;

struct PID {
    float Kp, Ki, Kd;
    float integral   = 0;
    float prevError  = 0;
    float iLimit     = 200;
    float outLimit   = 400;

    float update(float setpoint, float measurement, float dt) {
        float error = setpoint - measurement;
        float p = Kp * error;

        integral += error * dt;
        if (integral >  iLimit) integral =  iLimit;
        if (integral < -iLimit) integral = -iLimit;
        float i = Ki * integral;

        float d = Kd * (error - prevError) / dt;
        prevError = error;

        float out = p + i + d;
        if (out >  outLimit) out =  outLimit;
        if (out < -outLimit) out = -outLimit;
        return out;
    }
    void reset() { integral = 0; prevError = 0; }
};

PID pidRollRate  { 0.8f, 0.0f, 0.01f };
PID pidPitchRate { 0.8f, 0.0f, 0.01f };
PID pidYawRate   { 1.2f, 0.0f, 0.0f };

struct RCInput {
    float throttle = 0;
    float roll = 0, pitch = 0, yaw = 0;
    bool  armSwitch = false;
    bool  angleMode = false;
    uint32_t lastPacketMs = 0;
} rc;

enum FlightState { DISARMED, ARMED };
FlightState state = DISARMED;
bool failsafeActive = false;

uint32_t lastLoopMicros = 0;
uint16_t measuredLoopHz = 0;

void mpuWrite(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

void readIMU(float &gx, float &gy, float &gz, float &ax, float &ay, float &az) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(REG_ACCEL_XOUT);
    Wire.endTransmission(false);
    Wire.requestFrom((int)MPU_ADDR, 14);

    int16_t axr = (Wire.read() << 8) | Wire.read();
    int16_t ayr = (Wire.read() << 8) | Wire.read();
    int16_t azr = (Wire.read() << 8) | Wire.read();
    Wire.read();
    Wire.read();
    int16_t gxr = (Wire.read() << 8) | Wire.read();
    int16_t gyr = (Wire.read() << 8) | Wire.read();
    int16_t gzr = (Wire.read() << 8) | Wire.read();

    ax = axr / ACC_LSB_PER_G;
    ay = ayr / ACC_LSB_PER_G;
    az = azr / ACC_LSB_PER_G;
    gx = gxr / GYR_LSB_PER_DPS - gyroBiasX;
    gy = gyr / GYR_LSB_PER_DPS - gyroBiasY;
    gz = gzr / GYR_LSB_PER_DPS - gyroBiasZ;
}

void calibrateGyro(int samples = 1000) {
    double sx = 0, sy = 0, sz = 0;
    float gx, gy, gz, ax, ay, az;
    for (int i = 0; i < samples; i++) {
        readIMU(gx, gy, gz, ax, ay, az);
        sx += gx;
        sy += gy;
        sz += gz;
        delay(2);
    }
    gyroBiasX += (float)(sx / samples);
    gyroBiasY += (float)(sy / samples);
    gyroBiasZ += (float)(sz / samples);
}

void updateAttitude(float gx, float gy, float gz, float ax, float ay, float az, float dt) {
    float accelRoll  = atan2f(ay, az) * 57.2958f;
    float accelPitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 57.2958f;

    rollDeg  = COMP_ALPHA * (rollDeg  + gx * dt) + (1.0f - COMP_ALPHA) * accelRoll;
    pitchDeg = COMP_ALPHA * (pitchDeg + gy * dt) + (1.0f - COMP_ALPHA) * accelPitch;
    yawDeg  += gz * dt;
}

void readRC() {
    // TODO Phase 3: CRSF from ELRS UART — docs/03_COMMS.md §2
}

void sendTelemetry() {
    // TODO Phase 4: telem_t over ESP-NOW — docs/03_COMMS.md §4
    (void)sizeof(telem_t);
}

void updateSafety(uint32_t nowMs) {
    failsafeActive = (nowMs - rc.lastPacketMs) > FAILSAFE_TIMEOUT_MS;

    if (state == DISARMED) {
        if (rc.armSwitch && rc.throttle < 0.05f && !failsafeActive) {
            state = ARMED;
        }
    } else {
        if (!rc.armSwitch || failsafeActive) {
            state = DISARMED;
        }
    }
}

void writeMotors(float throttle01, float rollOut, float pitchOut, float yawOut) {
    float base = ESC_MIN + throttle01 * (ESC_MAX - ESC_MIN);

    float m1 = base - rollOut + pitchOut - yawOut;
    float m2 = base + rollOut - pitchOut - yawOut;
    float m3 = base + rollOut + pitchOut + yawOut;
    float m4 = base - rollOut - pitchOut + yawOut;

    auto clamp = [](float v) {
        return v < ESC_MIN ? (float)ESC_MIN : (v > ESC_MAX ? (float)ESC_MAX : v);
    };
    esc1.writeMicroseconds((int)clamp(m1));
    esc2.writeMicroseconds((int)clamp(m2));
    esc3.writeMicroseconds((int)clamp(m3));
    esc4.writeMicroseconds((int)clamp(m4));
}

void stopMotors() {
    esc1.writeMicroseconds(ESC_MIN);
    esc2.writeMicroseconds(ESC_MIN);
    esc3.writeMicroseconds(ESC_MIN);
    esc4.writeMicroseconds(ESC_MIN);
}

void setup() {
    Serial.begin(115200);

    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);
    mpuWrite(REG_PWR_MGMT1, 0x00);
    delay(100);

    Serial.println("Calibrating gyro — keep the craft PERFECTLY still...");
    calibrateGyro();
    Serial.println("Gyro calibrated.");

    esc1.attach(PIN_M1, ESC_MIN, ESC_MAX);
    esc2.attach(PIN_M2, ESC_MIN, ESC_MAX);
    esc3.attach(PIN_M3, ESC_MIN, ESC_MAX);
    esc4.attach(PIN_M4, ESC_MIN, ESC_MAX);
    stopMotors();

    lastLoopMicros = micros();
    rc.lastPacketMs = millis();
}

void loop() {
    uint32_t nowU = micros();
    float dt = (nowU - lastLoopMicros) * 1e-6f;
    if (dt < 0.0005f) return;
    lastLoopMicros = nowU;
    measuredLoopHz = (uint16_t)(1.0f / dt);
    uint32_t nowMs = millis();

    float gx, gy, gz, ax, ay, az;
    readIMU(gx, gy, gz, ax, ay, az);
    updateAttitude(gx, gy, gz, ax, ay, az, dt);

    readRC();
    updateSafety(nowMs);

    float rollRateSp  = rc.roll  * 200.0f;
    float pitchRateSp = rc.pitch * 200.0f;
    float yawRateSp   = rc.yaw   * 200.0f;

    float rollOut  = pidRollRate.update(rollRateSp,  gx, dt);
    float pitchOut = pidPitchRate.update(pitchRateSp, gy, dt);
    float yawOut   = pidYawRate.update(yawRateSp,   gz, dt);

    if (state == ARMED && !failsafeActive) {
        writeMotors(rc.throttle, rollOut, pitchOut, yawOut);
    } else {
        stopMotors();
        pidRollRate.reset();
        pidPitchRate.reset();
        pidYawRate.reset();
    }

    static uint32_t telemCounter = 0;
    if (++telemCounter % 40 == 0) sendTelemetry();
}
