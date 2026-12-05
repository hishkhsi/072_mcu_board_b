// led：D3/D4 的 PWM 输出（TIM3 的 CH3/CH4）
#ifndef LED_H
#define LED_H

void LedInit();
void LedApply();            // 每 1ms 调一次

#endif // LED_H
