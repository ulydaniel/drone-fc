#include <cmath>
#include <unity.h>

/*
 * Native unit test: complementary filter math (Phase 0–1).
 * Run: cd firmware/platformio && pio test -e native
 */

static void update_attitude_test(
    float &roll_deg, float &pitch_deg, float &yaw_deg,
    float gx, float gy, float gz,
    float ax, float ay, float az, float dt, float alpha)
{
    float accel_roll  = atan2f(ay, az) * 57.2958f;
    float accel_pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 57.2958f;

    roll_deg  = alpha * (roll_deg  + gx * dt) + (1.0f - alpha) * accel_roll;
    pitch_deg = alpha * (pitch_deg + gy * dt) + (1.0f - alpha) * accel_pitch;
    yaw_deg  += gz * dt;
}

void test_complementary_filter_level_at_rest(void) {
    float roll = 0, pitch = 0, yaw = 0;
    const float alpha = 0.98f;
    const float dt = 0.001f;

    for (int i = 0; i < 500; i++) {
        update_attitude_test(roll, pitch, yaw, 0, 0, 0, 0, 0, 1.0f, dt, alpha);
    }

    TEST_ASSERT_FLOAT_WITHIN(2.0f, 0.0f, roll);
    TEST_ASSERT_FLOAT_WITHIN(2.0f, 0.0f, pitch);
}

void test_complementary_filter_gyro_integration(void) {
    float roll = 0, pitch = 0, yaw = 0;
    const float alpha = 0.98f;
    const float dt = 0.001f;

    for (int i = 0; i < 100; i++) {
        update_attitude_test(roll, pitch, yaw, 100.0f, 0, 0, 0, 0, 1.0f, dt, alpha);
    }

    TEST_ASSERT_GREATER_THAN(5.0f, roll);
}

void test_pid_proportional_response(void) {
    struct PID {
        float Kp, Ki, Kd;
        float integral = 0, prevError = 0;
        float iLimit = 200, outLimit = 400;

        float update(float setpoint, float measurement, float dt) {
            float error = setpoint - measurement;
            float p = Kp * error;
            integral += error * dt;
            float i = Ki * integral;
            float d = Kd * (error - prevError) / dt;
            prevError = error;
            float out = p + i + d;
            if (out >  outLimit) out =  outLimit;
            if (out < -outLimit) out = -outLimit;
            return out;
        }
    };

    PID pid { 1.0f, 0.0f, 0.0f };
    float out = pid.update(10.0f, 0.0f, 0.001f);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 10.0f, out);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_complementary_filter_level_at_rest);
    RUN_TEST(test_complementary_filter_gyro_integration);
    RUN_TEST(test_pid_proportional_response);
    return UNITY_END();
}
