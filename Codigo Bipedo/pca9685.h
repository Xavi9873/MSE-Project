
#ifndef PCA9685_H
#define PCA9685_H

#include <stdint.h>

#define PCA9685_ADDR        0x40U

#define PCA9685_MODE1       0x00U
#define PCA9685_MODE2       0x01U
#define PCA9685_LED0_ON_L   0x06U
#define PCA9685_LED0_ON_H   0x07U
#define PCA9685_LED0_OFF_L  0x08U
#define PCA9685_LED0_OFF_H  0x09U
#define PCA9685_PRE_SCALE   0xFEU

#define PCA9685_MODE1_RESTART   (1U << 7)
#define PCA9685_MODE1_SLEEP     (1U << 4)
#define PCA9685_MODE1_AI        (1U << 5)
#define PCA9685_MODE1_ALLCALL   (1U << 0)

#define PCA9685_MODE2_OUTDRV    (1U << 2)

#define PCA9685_OK              0
#define PCA9685_ERR_INVALID    -1
#define PCA9685_ERR_I2C        -2

int pca9685_init(void);
int pca9685_set_freq(uint16_t freq_hz);
int pca9685_set_pwm(uint8_t channel, uint16_t on, uint16_t off);
int pca9685_channel_off(uint8_t channel);

#endif
