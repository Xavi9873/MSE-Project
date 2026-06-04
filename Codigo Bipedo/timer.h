#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

#define TIMER_OK            0
#define TIMER_ERR_INVALID  -1

int timer_init(void);

int timer_delay_ms(uint32_t ms);

#endif
