
#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include <stdint.h>
#include <stddef.h>

#define __I     volatile const
#define __O     volatile
#define __IO    volatile

#ifndef RCC_BASE
#define RCC_BASE        0x40023800UL
#endif
#define RCC_AHB1ENR     (*((__IO uint32_t *)(RCC_BASE + 0x30UL)))

#define RCC_AHB1ENR_GPIOAEN_POS  (0U)
#define RCC_AHB1ENR_GPIOBEN_POS  (1U)
#define RCC_AHB1ENR_GPIOCEN_POS  (2U)
#define RCC_AHB1ENR_GPIODEN_POS  (3U)
#define RCC_AHB1ENR_GPIOEEN_POS  (4U)
#define RCC_AHB1ENR_GPIOHEN_POS  (7U)

typedef struct
{
    __IO uint32_t MODER;
    __IO uint32_t OTYPER;
    __IO uint32_t OSPEEDR;
    __IO uint32_t PUPDR;
    __I  uint32_t IDR;
    __IO uint32_t ODR;
    __O  uint32_t BSRR;
    __IO uint32_t LCKR;
    __IO uint32_t AFR[2];
} GPIO_RegDef_t;

#define GPIOA   ((GPIO_RegDef_t *) 0x40020000UL)
#define GPIOB   ((GPIO_RegDef_t *) 0x40020400UL)
#define GPIOC   ((GPIO_RegDef_t *) 0x40020800UL)
#define GPIOD   ((GPIO_RegDef_t *) 0x40020C00UL)
#define GPIOE   ((GPIO_RegDef_t *) 0x40021000UL)
#define GPIOH   ((GPIO_RegDef_t *) 0x40021C00UL)

typedef enum
{
    GPIO_PORT_A = 0U,
    GPIO_PORT_B = 1U,
    GPIO_PORT_C = 2U,
    GPIO_PORT_D = 3U,
    GPIO_PORT_E = 4U,
    GPIO_PORT_H = 7U,
    GPIO_PORT_COUNT
} gpio_port_t;

typedef enum
{
    GPIO_PIN_0  = 0U,
    GPIO_PIN_1  = 1U,
    GPIO_PIN_2  = 2U,
    GPIO_PIN_3  = 3U,
    GPIO_PIN_4  = 4U,
    GPIO_PIN_5  = 5U,
    GPIO_PIN_6  = 6U,
    GPIO_PIN_7  = 7U,
    GPIO_PIN_8  = 8U,
    GPIO_PIN_9  = 9U,
    GPIO_PIN_10 = 10U,
    GPIO_PIN_11 = 11U,
    GPIO_PIN_12 = 12U,
    GPIO_PIN_13 = 13U,
    GPIO_PIN_14 = 14U,
    GPIO_PIN_15 = 15U,
    GPIO_PIN_COUNT
} gpio_pin_t;

typedef enum
{
    GPIO_MODE_INPUT     = 0x0U,
    GPIO_MODE_OUTPUT    = 0x1U,
    GPIO_MODE_ALT_FUNC  = 0x2U,
    GPIO_MODE_ANALOG    = 0x3U,
    GPIO_TOTAL_MODES    = 0x4U
} gpio_mode_t;

typedef enum
{
    GPIO_PULL_NONE = 0x0U,
    GPIO_PULL_UP   = 0x1U,
    GPIO_PULL_DOWN = 0x2U,
    GPIO_PULL_TOTAL = 0x3U
} gpio_pull_t;

typedef enum {
    GPIO_AF0 = 0U,
    GPIO_AF1 = 1U,
    GPIO_AF2 = 2U,
    GPIO_AF3 = 3U,
    GPIO_AF4  = 4U,
    GPIO_AF5 = 5U,
    GPIO_AF6 = 6U,
    GPIO_AF7 = 7U,
    GPIO_AF8 = 8U,
    GPIO_AF9 = 9U,
    GPIO_AF10 = 10U,
    GPIO_AF11 = 11U,
    GPIO_AF12 = 12U,
    GPIO_AF13 = 13U,
    GPIO_AF14 = 14U,
    GPIO_AF15 = 15U,
    GPIO_AF_COUNT = 16U
} gpio_altfunction_t;

typedef enum
{
    GPIO_OK             = 0U,
    GPIO_ERR_INVALID_PORT = 1U,
    GPIO_ERR_INVALID_PIN = 2U,
    GPIO_ERR_INVALID_MODE = 3U,
    GPIO_ERR_NULL_POINTER = 4U,
    GPIO_ERR_NOT_INITIALISED = 5U
} gpio_status_t;

gpio_status_t gpio_init(void);

gpio_status_t gpio_initPort(gpio_port_t port);

gpio_status_t gpio_setPinMode(gpio_port_t port, gpio_pin_t pin, gpio_mode_t mode);

gpio_status_t gpio_setPin(gpio_port_t port, gpio_pin_t pin);

gpio_status_t gpio_clearPin(gpio_port_t port, gpio_pin_t pin);

gpio_status_t gpio_togglePin(gpio_port_t port, gpio_pin_t pin);

gpio_status_t gpio_readPin(gpio_port_t port, gpio_pin_t pin, uint8_t *state);

gpio_status_t gpio_setAlternateFunction(gpio_port_t port, gpio_pin_t pin, gpio_altfunction_t af_val);

gpio_status_t gpio_setPull(gpio_port_t port, gpio_pin_t pin, gpio_pull_t pull);

#endif