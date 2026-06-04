
#include "button.h"
#include "timer.h"

#define DEBOUNCE_SAMPLES    5U
#define DEBOUNCE_DELAY_MS   4U

typedef struct {
    gpio_port_t port;
    gpio_pin_t  pin;
} ButtonMap_t;

static const ButtonMap_t button_map[BUTTON_COUNT] =
{
    { BUTTON0_PORT, BUTTON0_PIN },
    { BUTTON1_PORT, BUTTON1_PIN },
    { BUTTON2_PORT, BUTTON2_PIN },
    { BUTTON3_PORT, BUTTON3_PIN },
    { BUTTON4_PORT, BUTTON4_PIN },
};

void button_init(void)
{
    uint32_t i;
    for (i = 0U; i < BUTTON_COUNT; i++)
    {
        gpio_initPort(button_map[i].port);
        gpio_setPinMode(button_map[i].port, button_map[i].pin, GPIO_MODE_INPUT);

        gpio_setPull(button_map[i].port, button_map[i].pin, GPIO_PULL_UP);
    }
}

ButtonState_t button_get_state(Button_t btn)
{
    uint8_t  raw   = 0U;
    uint32_t count = 0U;
    uint32_t i;

    if (btn >= BUTTON_COUNT) return BUTTON_RELEASED;

    for (i = 0U; i < DEBOUNCE_SAMPLES; i++)
    {
        gpio_readPin(button_map[btn].port, button_map[btn].pin, &raw);
        if (raw == 0U) count++;
        timer_delay_ms(DEBOUNCE_DELAY_MS);
    }

    return (count > (DEBOUNCE_SAMPLES / 2U)) ? BUTTON_PRESSED : BUTTON_RELEASED;
}