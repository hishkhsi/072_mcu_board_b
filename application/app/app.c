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

    lc.d3 = (uint16_t)((uint32_t)st.d3 * LED_DUTY_MAX / 100);
    lc.d4 = (uint16_t)((uint32_t)st.d4 * LED_DUTY_MAX / 100);
    BusWrite(BUS_LED, &lc, sizeof(lc));

    sc.angle = st.angle;
    BusWrite(BUS_SRV, &sc, sizeof(sc));
}
