#include "GPIO_stm32.h"
#include "timer.h"
#include "servo.h"
#include "i2c.h"
#include "pca9685.h"
#include "button.h"

void* memcpy(void* dest, const void* src, unsigned int n)
{
    char* d = (char*)dest;
    const char* s = (const char*)src;
    while (n--) {
        *d++ = *s++;
    }
    return dest;
}

int current_angle[10] = {130, 145, 90, 130, 130, 70, 45, 75, 70, 65};

typedef struct {
    int canal;
    int target;
} ServoMove;

void mover_suave(ServoMove moves[], int count, int duration_ms)
{
    int starts[10];
    int max_diff = 0;
    int i, s;

    for (i = 0; i < count; i++) {
        starts[i] = current_angle[moves[i].canal];
        int diff = moves[i].target - starts[i];
        if (diff < 0) diff = -diff;
        if (diff > max_diff) max_diff = diff;
    }

    if (max_diff == 0) return;

    int steps = max_diff;
    int delay_per_step = duration_ms / steps;
    if (delay_per_step < 3) delay_per_step = 3;

    for (s = 1; s <= steps; s++) {
        for (i = 0; i < count; i++) {
            int new_angle = starts[i] + (moves[i].target - starts[i]) * s / steps;
            servo_set_angle(moves[i].canal, new_angle);
        }
        timer_delay_ms(delay_per_step);
    }

    for (i = 0; i < count; i++) {
        servo_set_angle(moves[i].canal, moves[i].target);
        current_angle[moves[i].canal] = moves[i].target;
    }
}

void caminar_adelante(void)
{

        ServoMove fase1[] = {
            {2, 140},
            {3, 150},
            {8, 100},
            {5, 110},
            {9,  95}
        };
        mover_suave(fase1, 5, 750);

        ServoMove fase1_5[] = {
            {5, 130},
            {9, 115},
            {4, 135},
            {0, 140}
        };
        mover_suave(fase1_5, 4, 550);

        ServoMove fase2[] = {
            {2,  80},
            {1,  90},
            {3, 150},
            {7, 120},
            {6,  70},
            {5,  70},
            {0, 130}
        };
        mover_suave(fase2, 7, 750);

        ServoMove fase2_5[] = {
            {0, 100},
            {4, 110},
            {9,  45}
        };
        mover_suave(fase2_5, 3, 550);

        ServoMove fase3[] = {
            {2, 140},
            {3, 150},
            {7,  50},
            {8,  60},
            {0, 100},
            {4, 110}
        };
        mover_suave(fase3, 6, 750);

        ServoMove fase3_5[] = {
            {9,  45},
            {0,  80},
            {4,  90},
            {8,  50}
        };
        mover_suave(fase3_5, 4, 550);

        ServoMove fase4[] = {
            {7,  50},
            {6, 110},
            {8,  40},
            {2,  45},
            {1,  80},
            {3, 160},
            {5,  70},
            {0, 130}
        };
        mover_suave(fase4, 8, 750);

}

void desliza_izquierda(void)
{
        servo_set_angle(0, 160);
        servo_set_angle(4, 155);
        timer_delay_ms(500);

        servo_set_angle(7, 100);
        servo_set_angle(5, 100);
        servo_set_angle(9,  45);
        timer_delay_ms(500);
        servo_set_angle(7,  75);
        timer_delay_ms(500);

        servo_set_angle(0, 130);
        servo_set_angle(4, 130);
        timer_delay_ms(500);

        servo_set_angle(5,  70);
        servo_set_angle(9,  65);
        timer_delay_ms(500);
}

void deslizar_derecha(void)
{
        servo_set_angle(5,  40);
        servo_set_angle(9,  40);
        timer_delay_ms(500);

        servo_set_angle(2,  65);
        servo_set_angle(0, 100);
        servo_set_angle(4, 150);
        timer_delay_ms(500);
        servo_set_angle(2,  90);
        timer_delay_ms(500);

        servo_set_angle(5,  70);
        servo_set_angle(9,  65);
        timer_delay_ms(500);

        servo_set_angle(0, 130);
        servo_set_angle(4, 130);
        timer_delay_ms(500);
}

void reversa(void)
{

}

void posicion_inicial(void)
{
    servo_set_angle(0, 130);
    servo_set_angle(1, 145);
    servo_set_angle(2,  90);
    servo_set_angle(3, 130);
    servo_set_angle(4, 130);
    servo_set_angle(5,  70);
    servo_set_angle(6,  45);
    servo_set_angle(7,  75);
    servo_set_angle(8,  70);
    servo_set_angle(9,  65);

    current_angle[0] = 130;
    current_angle[1] = 145;
    current_angle[2] =  90;
    current_angle[3] = 130;
    current_angle[4] = 130;
    current_angle[5] =  70;
    current_angle[6] =  45;
    current_angle[7] =  75;
    current_angle[8] =  70;
    current_angle[9] =  65;

    timer_delay_ms(500);
}

int main(void)
{
    gpio_init();
    timer_init();
    i2c_init();
    pca9685_init();
    button_init();

    servo_set_angle(0, 130);
    servo_set_angle(1, 145);
    servo_set_angle(2,  90);
    servo_set_angle(3, 130);
    servo_set_angle(4, 130);
    servo_set_angle(5,  70);
    servo_set_angle(6,  45);
    servo_set_angle(7,  75);
    servo_set_angle(8,  70);
    servo_set_angle(9,  65);
    timer_delay_ms(1500);

    ButtonState_t prev0 = BUTTON_RELEASED;
    ButtonState_t prev1 = BUTTON_RELEASED;
    ButtonState_t prev2 = BUTTON_RELEASED;
    ButtonState_t prev3 = BUTTON_RELEASED;
    ButtonState_t prev4 = BUTTON_RELEASED;

    while (1)
    {
        ButtonState_t now0 = button_get_state(BUTTON_0);
        ButtonState_t now1 = button_get_state(BUTTON_1);
        ButtonState_t now2 = button_get_state(BUTTON_2);
        ButtonState_t now3 = button_get_state(BUTTON_3);
        ButtonState_t now4 = button_get_state(BUTTON_4);

        if (prev0 == BUTTON_RELEASED && now0 == BUTTON_PRESSED)
        {
            caminar_adelante();
        }

        if (prev1 == BUTTON_RELEASED && now1 == BUTTON_PRESSED)
        {
            desliza_izquierda();
        }

        if (prev2 == BUTTON_RELEASED && now2 == BUTTON_PRESSED)
        {
            deslizar_derecha();
        }

        if (prev3 == BUTTON_RELEASED && now3 == BUTTON_PRESSED)
        {
            posicion_inicial();
        }

        if (prev4 == BUTTON_RELEASED && now4 == BUTTON_PRESSED)
        {
            reversa();
        }

        prev0 = now0;
        prev1 = now1;
        prev2 = now2;
        prev3 = now3;
        prev4 = now4;
    }
    return 0;
}