#include "led.h"
#include "tim.h"
#include "bus.h"
#include "app_types.h"

void LedInit()
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);     // 上电全灭
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
}

void LedApply()
{
    LedCmd_t c;                 // 刚收到的占空比

    if (BusHad(BUS_LED) == 0) { return; }
    BusRead(BUS_LED, &c, sizeof(c));

    if (c.d3 > LED_DUTY_MAX) { c.d3 = LED_DUTY_MAX; }   // 钳位防超 ARR
    if (c.d4 > LED_DUTY_MAX) { c.d4 = LED_DUTY_MAX; }

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, c.d3);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, c.d4);
}
