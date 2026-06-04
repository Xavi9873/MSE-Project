
#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

#define SERVO_TICK_MIN      205U
#define SERVO_TICK_MAX      410U
#define SERVO_TICK_CENTER   307U

#define SERVO_COUNT         10U

#define SERVO_IZQ_CADERA_LAT    0
#define SERVO_IZQ_CADERA_FLEX   1
#define SERVO_IZQ_RODILLA       2
#define SERVO_IZQ_TOBILLO_LAT   3
#define SERVO_IZQ_TOBILLO_EXT   4

#define SERVO_DER_CADERA_LAT    5
#define SERVO_DER_CADERA_FLEX   6
#define SERVO_DER_RODILLA       7
#define SERVO_DER_TOBILLO_LAT   8
#define SERVO_DER_TOBILLO_EXT   9

#define SERVO_OK             0
#define SERVO_ERR_INVALID   -1
#define SERVO_ERR_PCA       -2

int servo_init(void);
int servo_set_angle(uint8_t id, uint16_t angle);
int servo_set_ticks(uint8_t id, uint16_t ticks);
int servo_off(uint8_t id);
int servo_center_all(void);

#endif
