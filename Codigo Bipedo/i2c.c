
#include "i2c.h"
#include "GPIO_stm32.h"
#include "tim_driver.h"

#define I2C_APB1_FREQ_MHZ   16U
#define I2C_CCR_VALUE       80U
#define I2C_TRISE_VALUE     17U

int i2c_init(void)
{

    gpio_initPort(GPIO_PORT_B);
    RCC_APB1ENR |= RCC_APB1ENR_I2C1EN;

    gpio_setPinMode(GPIO_PORT_B, GPIO_PIN_8, GPIO_MODE_ALT_FUNC);
    gpio_setPinMode(GPIO_PORT_B, GPIO_PIN_9, GPIO_MODE_ALT_FUNC);
    gpio_setAlternateFunction(GPIO_PORT_B, GPIO_PIN_8, GPIO_AF4);
    gpio_setAlternateFunction(GPIO_PORT_B, GPIO_PIN_9, GPIO_AF4);

    GPIOB->OTYPER  |= (1U << 8) | (1U << 9);

    GPIOB->PUPDR   &= ~((3U << 16) | (3U << 18));
    GPIOB->PUPDR   |=  ((1U << 16) | (1U << 18));

    GPIOB->OSPEEDR |= (2U << 16) | (2U << 18);

    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    I2C1->CR2 = I2C_APB1_FREQ_MHZ;

    I2C1->CCR = I2C_CCR_VALUE;

    I2C1->TRISE = I2C_TRISE_VALUE;

    I2C1->CR1 |= I2C_CR1_PE;

    return I2C_OK;
}

static int i2c_generate_start(void)
{
    I2C1->CR1 |= I2C_CR1_START;
    uint32_t timeout = 100000;
    while (!(I2C1->SR1 & I2C_SR1_SB)) {
        if (--timeout == 0) return I2C_ERR_TIMEOUT;
    }
    return I2C_OK;
}

static int i2c_send_address(uint8_t addr_rw)
{
    I2C1->DR = addr_rw;
    uint32_t timeout = 100000;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)) {
        if (I2C1->SR1 & I2C_SR1_AF) {

            I2C1->SR1 &= ~I2C_SR1_AF;
            I2C1->CR1 |= I2C_CR1_STOP;
            return I2C_ERR_NACK;
        }
        if (--timeout == 0) return I2C_ERR_TIMEOUT;
    }

    (void)I2C1->SR1;
    (void)I2C1->SR2;
    return I2C_OK;
}

static int i2c_send_data(uint8_t byte)
{
    I2C1->DR = byte;
    uint32_t timeout = 100000;
    while (!(I2C1->SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0) return I2C_ERR_TIMEOUT;
    }
    return I2C_OK;
}

static void i2c_generate_stop(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
}

int i2c_write(uint8_t dev_addr, uint8_t *data, uint8_t len)
{
    if (data == 0 || len == 0) return I2C_ERR_INVALID;

    int status;

    status = i2c_generate_start();
    if (status != I2C_OK) return status;

    status = i2c_send_address((uint8_t)(dev_addr << 1));
    if (status != I2C_OK) return status;

    for (uint8_t i = 0; i < len; i++) {
        status = i2c_send_data(data[i]);
        if (status != I2C_OK) {
            i2c_generate_stop();
            return status;
        }
    }

    i2c_generate_stop();
    return I2C_OK;
}

int i2c_read(uint8_t dev_addr, uint8_t *data, uint8_t len)
{
    if (data == 0 || len == 0) return I2C_ERR_INVALID;

    int status;

    I2C1->CR1 |= I2C_CR1_ACK;

    status = i2c_generate_start();
    if (status != I2C_OK) return status;

    status = i2c_send_address((uint8_t)((dev_addr << 1) | 1U));
    if (status != I2C_OK) return status;

    for (uint8_t i = 0; i < len; i++) {
        if (i == (uint8_t)(len - 1U)) {

            I2C1->CR1 &= ~I2C_CR1_ACK;
            i2c_generate_stop();
        }

        uint32_t timeout = 100000;
        while (!(I2C1->SR1 & I2C_SR1_RXNE)) {
            if (--timeout == 0) return I2C_ERR_TIMEOUT;
        }
        data[i] = (uint8_t)I2C1->DR;
    }

    return I2C_OK;
}

int i2c_write_reg(uint8_t dev_addr, uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = { reg, value };
    return i2c_write(dev_addr, buf, 2);
}

int i2c_read_reg(uint8_t dev_addr, uint8_t reg, uint8_t *value)
{
    if (value == 0) return I2C_ERR_INVALID;

    int status;

    status = i2c_generate_start();
    if (status != I2C_OK) return status;

    status = i2c_send_address((uint8_t)(dev_addr << 1));
    if (status != I2C_OK) return status;

    status = i2c_send_data(reg);
    if (status != I2C_OK) {
        i2c_generate_stop();
        return status;
    }

    return i2c_read(dev_addr, value, 1);
}
