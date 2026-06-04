#include <stdint.h>
#include <stddef.h>
#include "GPIO_stm32.h"

gpio_status_t gpio_init(void){

    return GPIO_OK;

}

gpio_status_t gpio_initPort(gpio_port_t port){

    if( port >= GPIO_PORT_COUNT || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    }

    RCC_AHB1ENR |= (1 << port);

    return GPIO_OK;

}

gpio_status_t gpio_setPinMode(gpio_port_t port, gpio_pin_t pin, gpio_mode_t mode){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    } else

    if( mode >= GPIO_TOTAL_MODES ){
        return GPIO_ERR_INVALID_MODE;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    gpio_port->MODER &= ~(3U << (2U*pin));

    gpio_port->MODER |= (mode << (2U*pin));

    return GPIO_OK;

}

gpio_status_t gpio_setPin(gpio_port_t port, gpio_pin_t pin){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    uint32_t pin_mode = (gpio_port->MODER >> (pin*2U));

    pin_mode &= 3U;

    if (pin_mode != GPIO_MODE_OUTPUT){
        return GPIO_ERR_INVALID_MODE;
    }

    gpio_port->BSRR = (1U << pin);

    return GPIO_OK;

}

gpio_status_t gpio_clearPin(gpio_port_t port, gpio_pin_t pin){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U ){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    uint32_t pin_mode = (gpio_port->MODER >> (pin*2U));

    pin_mode &= 3U;

    if (pin_mode != GPIO_MODE_OUTPUT){
        return GPIO_ERR_INVALID_MODE;
    }

    gpio_port->BSRR = (1U << (16U + pin));

    return GPIO_OK;

}

gpio_status_t gpio_togglePin(gpio_port_t port, gpio_pin_t pin){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    uint32_t pin_mode = (gpio_port->MODER >> (pin*2U));

    pin_mode &= 3U;

    if (pin_mode != GPIO_MODE_OUTPUT){
        return GPIO_ERR_INVALID_MODE;
    }

    gpio_port->ODR ^= (1U << pin);

    return GPIO_OK;

}

gpio_status_t gpio_readPin(gpio_port_t port, gpio_pin_t pin, uint8_t *state){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    }  else

    if( state == NULL){
        return GPIO_ERR_NULL_POINTER;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    uint32_t pin_mode = (gpio_port->MODER >> (pin*2U));

    pin_mode &= 3U;

    if (pin_mode != GPIO_MODE_INPUT){
        return GPIO_ERR_INVALID_MODE;
    }

    uint32_t input = ((gpio_port ->IDR)>>pin);

    input &= 1U;

    (*state) = (uint8_t)input;

    return GPIO_OK;
}

gpio_status_t gpio_setPull(gpio_port_t port, gpio_pin_t pin, gpio_pull_t pull){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    } else

    if( pull >= GPIO_PULL_TOTAL ){
        return GPIO_ERR_INVALID_MODE;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    gpio_port->PUPDR &= ~(3U << (2U*pin));

    gpio_port->PUPDR |= (pull << (2U*pin));

    return GPIO_OK;
}

gpio_status_t gpio_setAlternateFunction(gpio_port_t port, gpio_pin_t pin, gpio_altfunction_t af_val){

    if( port >= GPIO_PORT_COUNT  || port==5U || port == 6U){
        return GPIO_ERR_INVALID_PORT;
    } else

    if( pin >= GPIO_PIN_COUNT ){
        return GPIO_ERR_INVALID_PIN;
    } else

    if( af_val >= GPIO_AF_COUNT ){
        return GPIO_ERR_INVALID_MODE;
    }

    uint32_t gpio_check = (RCC_AHB1ENR>>port);

    gpio_check &= 1U;

    if( gpio_check != 1U){
        return GPIO_ERR_NOT_INITIALISED;
    }

    GPIO_RegDef_t *gpio_port;

    switch (port){
        case GPIO_PORT_A: gpio_port = GPIOA;
                          break;
        case GPIO_PORT_B: gpio_port = GPIOB;
                          break;
        case GPIO_PORT_C: gpio_port = GPIOC;
                          break;
        case GPIO_PORT_D: gpio_port = GPIOD;
                          break;
        case GPIO_PORT_E: gpio_port = GPIOE;
                          break;
        case GPIO_PORT_H: gpio_port = GPIOH;
                          break;
        default: return GPIO_ERR_INVALID_PORT;
    }

    uint32_t pin_mode = (gpio_port->MODER >> (pin*2U));

    pin_mode &= 3U;

    if (pin_mode != GPIO_MODE_ALT_FUNC){
        return GPIO_ERR_INVALID_MODE;
    }

   uint8_t afr_index = (pin < 8U) ? 0U : 1U;

    uint8_t bit_shift = (pin % 8U) * 4U;

    gpio_port->AFR[afr_index] &= ~(0xFU << bit_shift);

    gpio_port->AFR[afr_index] |= ((uint32_t)af_val << bit_shift);

    return GPIO_OK;
}