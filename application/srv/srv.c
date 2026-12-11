#include "srv.h"
#include "tim.h"
#include "bus.h"
#include "app_types.h"

#define SRV_MIN_CCR 500     // 0.5ms 脉宽，对应 0°
#define SRV_MAX_CCR 2500    // 2.5ms 脉宽，对应 180°

void SrvInit()
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 1500);     // 上电 90°
}

void SrvApply()
{
    SrvCmd_t c;

    if (BusHad(BUS_SRV) == 0) { return; }
    BusRead(BUS_SRV, &c, sizeof(c));
    if (c.angle > 180) { c.angle = 180; }                   // 钳位

    // 先乘后除，用 32 位防 angle*2000 溢出
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1,(uint16_t)(SRV_MIN_CCR + (uint32_t)c.angle * 2000 / 180));
}
