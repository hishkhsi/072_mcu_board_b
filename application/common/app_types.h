#ifndef APP_TYPES_H
#define APP_TYPES_H

#include <stdint.h>

#define LED_DUTY_MAX 1000       // 占空比满量程，等于 TIM3 的 ARR+1

typedef struct
{
    uint16_t d3;                // D3 占空比 0..1000
    uint16_t d4;                // D4 占空比 0..1000
} LedCmd_t;

typedef struct
{
    uint8_t angle;              // 舵机目标角 0..180
} SrvCmd_t;

#endif
