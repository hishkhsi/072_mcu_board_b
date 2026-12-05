// app：B 没有本地决策，只把 peer.state 翻成本机输出；降级由 board_link 负责（超时自动归初始）
#include "app.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"

void BAppTick10ms()
{
    LinkState st;
    LedCmd_t  lc;
    SrvCmd_t  sc;

    if (BusHad(BUS_PEER) == 0) { return; }
    BusRead(BUS_PEER, &st, sizeof(st));

    lc.d3 = (uint16_t)((uint32_t)st.d3 * LED_DUTY_MAX / 100);   // 0..100 → 0..1000
    lc.d4 = (uint16_t)((uint32_t)st.d4 * LED_DUTY_MAX / 100);
    BusWrite(BUS_LED, &lc, sizeof(lc));

    sc.angle = st.angle;                                        // 0-180，board_link 已校验
    BusWrite(BUS_SRV, &sc, sizeof(sc));
}
