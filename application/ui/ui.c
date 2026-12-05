// ui：六行 OLED，判脏才刷（整屏 1024 字节约 23ms，无条件刷会拖坏链路节拍）
// 文字由 Link_Format 生成，保证与 A 板一模一样
#include "ui.h"
#include "oled.h"
#include "font.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"
#include <string.h>

#define LINE_H 10               // 6 行 × 10px = 60px

static LinkState cur;           // 屏上当前内容
static uint8_t   cur_ok;
static uint8_t   dirty;

static void UiDraw()
{
    char lines[LINK_LINES][LINK_TEXT];

    Link_Format(&cur, cur_ok ? true : false, lines);

    OLED_NewFrame();
    for (uint8_t i = 0; i < LINK_LINES; i++)
    {
        OLED_PrintASCIIString(0, (uint8_t)(LINE_H * i), lines[i], &afont8x6, OLED_COLOR_NORMAL);
    }
    OLED_ShowFrame();                               // 一次整屏下发
}

void UiInit()
{
    cur = Link_Initial();
    cur_ok = 0;
    dirty = 0;
    OLED_Init();
    OLED_DisPlay_On();
    UiDraw();                                       // 上电先画一次
}

void UiTick10ms()
{
    LinkState st;
    uint8_t   ok;

    if (BusHad(BUS_PEER) == 0 || BusHad(BUS_LINK) == 0) { return; }
    BusRead(BUS_PEER, &st, sizeof(st));
    BusRead(BUS_LINK, &ok, 1);

    if (memcmp(&cur, &st, sizeof(st)) != 0 || cur_ok != ok)   // 内容真变了才刷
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
