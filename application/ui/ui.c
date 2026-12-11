#include "ui.h"
#include "oled.h"
#include "font.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"
#include <string.h>

#define LINE_H 10               // 行高像素

static LinkState cur;           // 屏上当前内容
static uint8_t   cur_ok;        // 屏上当前在线标志
static uint8_t   dirty;         // 待刷标志

static void UiDraw()
{
    char lines[LINK_LINES][LINK_TEXT];      // 6 行 × 17 字符

    Link_Format(&cur, cur_ok ? true : false, lines);

    OLED_NewFrame();
    for (uint8_t i = 0; i < LINK_LINES; i++)
    {
        OLED_PrintASCIIString(0, (uint8_t)(LINE_H * i), lines[i], &afont8x6, OLED_COLOR_NORMAL);
    }
    OLED_ShowFrame();           // 整屏下发，约 23ms
}

void UiInit()
{
    cur = Link_Initial();
    cur_ok = 0;
    dirty = 0;
    OLED_Init();
    OLED_DisPlay_On();
    UiDraw();
}

void UiTick10ms()
{
    LinkState st;               // 刚收到的状态
    uint8_t   ok;               // 刚收到的在线标志

    if (BusHad(BUS_PEER) == 0 || BusHad(BUS_LINK) == 0) { return; }
    BusRead(BUS_PEER, &st, sizeof(st));
    BusRead(BUS_LINK, &ok, 1);

    if (memcmp(&cur, &st, sizeof(st)) != 0 || cur_ok != ok)     // 变了才算脏
    {
        cur = st;
        cur_ok = ok;
        dirty = 1;
    }
    if (dirty)
    {
        UiDraw();
        dirty = 0;
    }
}
