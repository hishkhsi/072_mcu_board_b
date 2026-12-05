// srv：舵机 PWM（PA0 = TIM2_CH1，50Hz）
#ifndef SRV_H
#define SRV_H

void SrvInit();
void SrvApply();            // 每 1ms 调一次

#endif // SRV_H
