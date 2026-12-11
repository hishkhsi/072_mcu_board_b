#include "app.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"

void BAppTick10ms()
{
    LinkState st;               // A 板下发的状态
    LedCmd_t  lc;               // 两路占空比指令
    SrvCmd_t  sc;               // 舵机角指令

    if (BusHad(BUS_PEER) == 0) { return; }
    BusRead(BUS_PEER, &st, sizeof(st));

    lc.d3 = (uint16_t)((uint32_t)st.d3 * LED_DUTY_MAX / 100);   // 0..100 → 0..1000
    lc.d4 = (uint16_t)((uint32_t)st.d4 * LED_DUTY_MAX / 100);
    BusWrite(BUS_LED, &lc, sizeof(lc));

    sc.angle = st.angle;        // 0..180 原样
    BusWrite(BUS_SRV, &sc, sizeof(sc));
}
