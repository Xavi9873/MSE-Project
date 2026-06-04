
#include "servo.h"
#include "pca9685.h"
#include "i2c.h"

int servo_init(void)
{
    int status;

    status = i2c_init();
    if (status != I2C_OK) return SERVO_ERR_PCA;

    status = pca9685_init();
    if (status != PCA9685_OK) return SERVO_ERR_PCA;

    return servo_center_all();
}

int servo_set_angle(uint8_t id, uint16_t angle)
{
    if (id >= SERVO_COUNT || angle > 180) return SERVO_ERR_INVALID;

    uint16_t ticks = SERVO_TICK_MIN +
                     (uint16_t)(((uint32_t)(SERVO_TICK_MAX - SERVO_TICK_MIN) * angle) / 180U);

    int status = pca9685_set_pwm(id, 0, ticks);
    if (status != PCA9685_OK) return SERVO_ERR_PCA;

    return SERVO_OK;
}

int servo_set_ticks(uint8_t id, uint16_t ticks)
{
    if (id >= SERVO_COUNT || ticks > 4095) return SERVO_ERR_INVALID;

    int status = pca9685_set_pwm(id, 0, ticks);
    if (status != PCA9685_OK) return SERVO_ERR_PCA;

    return SERVO_OK;
}

int servo_off(uint8_t id)
{
    if (id >= SERVO_COUNT) return SERVO_ERR_INVALID;

    int status = pca9685_channel_off(id);
    if (status != PCA9685_OK) return SERVO_ERR_PCA;

    return SERVO_OK;
}

int servo_center_all(void)
{
    int status;
    for (uint8_t i = 0; i < SERVO_COUNT; i++) {
        status = servo_set_angle(i, 90);
        if (status != SERVO_OK) return status;
    }
    return SERVO_OK;
}
