
#include "timer.h"
#include "tim_driver.h"

#define DELAY_TIMER_NUM     TIM_5
#define DELAY_PSC           15999U

static TIM_RegDef_t *delay_tim = 0;

int timer_init(void)
{

    if (tim_clock_enable(DELAY_TIMER_NUM) != TIM_OK) {
        return TIMER_ERR_INVALID;
    }

    delay_tim = tim_get(DELAY_TIMER_NUM);
    if (delay_tim == 0) {
        return TIMER_ERR_INVALID;
    }

    tim_stop(delay_tim);

    tim_set_prescaler(delay_tim, (uint16_t)DELAY_PSC);

    tim_set_arpe(delay_tim, 0);

    tim_clear_update_flag(delay_tim);

    delay_tim->EGR |= (1U << 0);
    delay_tim->SR &= ~(1U << 0);

    return TIMER_OK;
}

int timer_delay_ms(uint32_t ms)
{
    if (delay_tim == 0 || ms == 0) {
        return TIMER_ERR_INVALID;
    }

    tim_set_arr(delay_tim, ms - 1U);

    delay_tim->CNT = 0;

    tim_clear_update_flag(delay_tim);

    tim_start(delay_tim);

    tim_wait_update(delay_tim);

    tim_stop(delay_tim);
    tim_clear_update_flag(delay_tim);

    return TIMER_OK;
}
