// common：跨模块共用的指令类型；A/B 协议帧在 board_link.h，不放这里
#ifndef APP_TYPES_H
#define APP_TYPES_H

#include <stdint.h>

#define LED_DUTY_MAX 1000       // 占空比量程，与 TIM3 的 ARR+1 一致

typedef struct
{
    uint16_t d3;                // 0..LED_DUTY_MAX
    uint16_t d4;
} LedCmd_t;

typedef struct
{
    uint8_t angle;              // 0-180
} SrvCmd_t;

#endif // APP_TYPES_H
