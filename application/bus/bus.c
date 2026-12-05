// bus：静态链表数据总线，8 个槽
#include "bus.h"
#include <stddef.h>             // NULL

static BusNode  pool[BUS_NODE_MAX];
static BusNode *head;

// 按 id 沿 next 找槽，四个接口共用
static BusNode *BusFind(uint8_t id)
{
    BusNode *p = head;

    while (p != NULL)
    {
        if (p->id == id)
        {
            return p;
        }
        p = p->next;
    }
    return 0;
}

void BusInit()
{
    for (uint8_t i = 0; i < BUS_NODE_MAX; i++)
    {
        pool[i].id  = i;                        // 下标即槽号
        pool[i].len = 0;                        // 初始无数据
        if (i < BUS_NODE_MAX - 1)
        {
            pool[i].next = &pool[i + 1];
        }
        else
        {
            pool[i].next = NULL;
        }
    }
    head = &pool[0];
}

void BusWrite(uint8_t id, const void *src, uint8_t n)
{
    BusNode *p = BusFind(id);
    const uint8_t *s = (const uint8_t *)src;

    if (p == 0 || n > BUS_BUF_LEN) { return; }  // 槽不存在或超长，绝不越界
    for (uint8_t i = 0; i < n; i++)
    {
        p->buf[i] = s[i];
    }
    p->len = n;
}

void BusRead(uint8_t id, void *dst, uint8_t n)
{
    BusNode *p = BusFind(id);
    uint8_t *d = (uint8_t *)dst;

    if (p == 0 || n > p->len) { return; }       // 没数据就保持 dst 原值
    for (uint8_t i = 0; i < n; i++)
    {
        d[i] = p->buf[i];
    }
}

uint8_t BusHad(uint8_t id)
{
    BusNode *p = BusFind(id);

    return (p != NULL && p->len) ? 1 : 0;
}
