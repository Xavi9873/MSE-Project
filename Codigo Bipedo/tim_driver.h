#ifndef TIM_DRIVER_H
#define TIM_DRIVER_H

#include <stdint.h>

#define TIM1_BASE   0x40010000UL
#define TIM2_BASE   0x40000000UL
#define TIM3_BASE   0x40000400UL
#define TIM4_BASE   0x40000800UL
#define TIM5_BASE   0x40000C00UL

#ifndef RCC_BASE
#define RCC_BASE        0x40023800UL
#endif
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))
#define RCC_APB2ENR     (*(volatile uint32_t *)(RCC_BASE + 0x44))

#define RCC_APB1ENR_TIM2EN  (1U << 0)
#define RCC_APB1ENR_TIM3EN  (1U << 1)
#define RCC_APB1ENR_TIM4EN  (1U << 2)
#define RCC_APB1ENR_TIM5EN  (1U << 3)
#define RCC_APB2ENR_TIM1EN  (1U << 0)

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_RegDef_t;

#define TIM1    ((TIM_RegDef_t *) TIM1_BASE)
#define TIM2    ((TIM_RegDef_t *) TIM2_BASE)
#define TIM3    ((TIM_RegDef_t *) TIM3_BASE)
#define TIM4    ((TIM_RegDef_t *) TIM4_BASE)
#define TIM5    ((TIM_RegDef_t *) TIM5_BASE)

#define TIM_1   1U
#define TIM_2   2U
#define TIM_3   3U
#define TIM_4   4U
#define TIM_5   5U

#define TIM_CR1_CEN     (1U << 0)
#define TIM_CR1_UDIS    (1U << 1)
#define TIM_CR1_URS     (1U << 2)
#define TIM_CR1_OPM     (1U << 3)
#define TIM_CR1_ARPE    (1U << 7)

#define TIM_SR_UIF      (1U << 0)

#define TIM_CCER_CC1E   (1U << 0)
#define TIM_CCER_CC2E   (1U << 4)
#define TIM_CCER_CC3E   (1U << 8)
#define TIM_CCER_CC4E   (1U << 12)

#define TIM_PWM_MODE1   0x6U
#define TIM_PWM_MODE2   0x7U

#define TIM_OK              0
#define TIM_ERR_INVALID    -1

int tim_clock_enable(uint8_t tim_num);

TIM_RegDef_t *tim_get(uint8_t tim_num);

int tim_set_prescaler(TIM_RegDef_t *TIMx, uint16_t psc);

int tim_set_arr(TIM_RegDef_t *TIMx, uint32_t arr);

int tim_set_arpe(TIM_RegDef_t *TIMx, uint8_t enable);

int tim_start(TIM_RegDef_t *TIMx);

int tim_stop(TIM_RegDef_t *TIMx);

int tim_wait_update(TIM_RegDef_t *TIMx);

int tim_clear_update_flag(TIM_RegDef_t *TIMx);

int tim_set_pwm_mode(TIM_RegDef_t *TIMx, uint8_t channel, uint8_t mode);

int tim_set_ccr(TIM_RegDef_t *TIMx, uint8_t channel, uint32_t ccr);

int tim_channel_output_enable(TIM_RegDef_t *TIMx, uint8_t channel, uint8_t enable);

int tim_bdtr_moe_enable(TIM_RegDef_t *TIMx);

#endif
