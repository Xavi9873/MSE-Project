
#include "pca9685.h"
#include "i2c.h"
#include "timer.h"

#define PCA9685_OSC_FREQ    25000000UL

int pca9685_init(void)
{
    int status;

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1, 0x00);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    timer_delay_ms(5);

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1, PCA9685_MODE1_SLEEP);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    timer_delay_ms(5);

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_PRE_SCALE, 121U);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1,
                           PCA9685_MODE1_AI | PCA9685_MODE1_ALLCALL);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    timer_delay_ms(5);

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE2, PCA9685_MODE2_OUTDRV);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    uint8_t ch;
    for (ch = 0; ch < 16; ch++) {
        status = pca9685_channel_off(ch);
        if (status != PCA9685_OK) return status;
    }

    return PCA9685_OK;
}

int pca9685_set_freq(uint16_t freq_hz)
{
    if (freq_hz < 24 || freq_hz > 1526) return PCA9685_ERR_INVALID;

    uint32_t prescale_val = (PCA9685_OSC_FREQ + (2048UL * freq_hz)) / (4096UL * freq_hz);
    if (prescale_val > 0) prescale_val -= 1;
    if (prescale_val < 3) prescale_val = 3;

    int status;
    uint8_t old_mode;

    status = i2c_read_reg(PCA9685_ADDR, PCA9685_MODE1, &old_mode);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1,
                           (old_mode & 0x7FU) | PCA9685_MODE1_SLEEP);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_PRE_SCALE, (uint8_t)prescale_val);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1, old_mode & 0xEFU);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    timer_delay_ms(1);

    status = i2c_write_reg(PCA9685_ADDR, PCA9685_MODE1,
                           old_mode | PCA9685_MODE1_RESTART);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    return PCA9685_OK;
}

int pca9685_set_pwm(uint8_t channel, uint16_t on, uint16_t off)
{
    if (channel > 15) return PCA9685_ERR_INVALID;

    uint8_t reg_base = PCA9685_LED0_ON_L + (4U * channel);
    int status;

    status = i2c_write_reg(PCA9685_ADDR, reg_base,     (uint8_t)(on & 0xFF));
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 1, (uint8_t)(on >> 8));
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 2, (uint8_t)(off & 0xFF));
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 3, (uint8_t)(off >> 8));
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    return PCA9685_OK;
}

int pca9685_channel_off(uint8_t channel)
{
    if (channel > 15) return PCA9685_ERR_INVALID;

    uint8_t reg_base = PCA9685_LED0_ON_L + (4U * channel);
    int status;

    status = i2c_write_reg(PCA9685_ADDR, reg_base,     0x00);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 1, 0x00);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 2, 0x00);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    status = i2c_write_reg(PCA9685_ADDR, reg_base + 3, 0x10);
    if (status != I2C_OK) return PCA9685_ERR_I2C;

    return PCA9685_OK;
}
