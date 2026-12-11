#ifndef APP_TYPES_H
#define APP_TYPES_H

#include <stdint.h>

#define LED_DUTY_MAX 1000

typedef struct
{
    uint16_t d3;
    uint16_t d4;
} LedCmd_t;

typedef struct
{
    uint8_t angle;
} SrvCmd_t;

#endif
