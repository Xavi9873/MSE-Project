
#ifndef I2C_H
#define I2C_H

#include <stdint.h>

#define I2C1_BASE   0x40005400UL

#define RCC_APB1ENR_I2C1EN  (1U << 21)

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;
} I2C_RegDef_t;

#define I2C1    ((I2C_RegDef_t *) I2C1_BASE)

#define I2C_CR1_PE          (1U << 0)
#define I2C_CR1_START       (1U << 8)
#define I2C_CR1_STOP        (1U << 9)
#define I2C_CR1_ACK         (1U << 10)
#define I2C_CR1_SWRST       (1U << 15)

#define I2C_SR1_SB          (1U << 0)
#define I2C_SR1_ADDR        (1U << 1)
#define I2C_SR1_BTF         (1U << 2)
#define I2C_SR1_RXNE        (1U << 6)
#define I2C_SR1_TXE         (1U << 7)
#define I2C_SR1_AF          (1U << 10)

#define I2C_OK              0
#define I2C_ERR_INVALID    -1
#define I2C_ERR_NACK       -2
#define I2C_ERR_TIMEOUT    -3

int i2c_init(void);
int i2c_write(uint8_t dev_addr, uint8_t *data, uint8_t len);
int i2c_read(uint8_t dev_addr, uint8_t *data, uint8_t len);
int i2c_write_reg(uint8_t dev_addr, uint8_t reg, uint8_t value);
int i2c_read_reg(uint8_t dev_addr, uint8_t reg, uint8_t *value);

#endif
