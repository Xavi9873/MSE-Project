#ifndef BUTTON_H
#define BUTTON_H

#include "GPIO_stm32.h"

typedef enum {
    BUTTON_RELEASED = 0,
    BUTTON_PRESSED
} ButtonState_t;

typedef enum {
    BUTTON_0 = 0,
    BUTTON_1,
    BUTTON_2,
    BUTTON_3,
    BUTTON_4,
    BUTTON_COUNT
} Button_t;

#define BUTTON0_PORT  GPIO_PORT_A
#define BUTTON0_PIN   GPIO_PIN_0
#define BUTTON1_PORT  GPIO_PORT_A
#define BUTTON1_PIN   GPIO_PIN_1
#define BUTTON2_PORT  GPIO_PORT_A
#define BUTTON2_PIN   GPIO_PIN_4
#define BUTTON3_PORT  GPIO_PORT_B
#define BUTTON3_PIN   GPIO_PIN_0
#define BUTTON4_PORT  GPIO_PORT_C
#define BUTTON4_PIN   GPIO_PIN_0

void          button_init(void);
ButtonState_t button_get_state(Button_t btn);

#endif