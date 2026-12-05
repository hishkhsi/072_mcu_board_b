// bus：静态链表数据总线，模块之间唯一的数据通道
// 一槽一个写者：BUS_LINK(link) / BUS_PEER(link) / BUS_LED(app) / BUS_SRV(app)
#ifndef BUS_H
#define BUS_H

#include <stdint.h>

#define BUS_NODE_MAX 8          // 节点池容量，留余量
#define BUS_BUF_LEN  32         // 每槽定长载荷上限

enum
{
    BUS_LINK = 0,       // uint8_t：1=对端在线
    BUS_PEER,           // LinkState：A 板下发的完整状态
    BUS_LED,            // LedCmd_t
    BUS_SRV,            // SrvCmd_t
    BUS_SLOT_MAX
};

// 链表节点 = 一个数据槽
typedef struct BusNode
{
    struct BusNode *next;
    uint8_t id;                 // 槽编号
    uint8_t len;                // 有效字节数，0=还没人写过
    uint8_t buf[BUS_BUF_LEN];   // 定长载荷
} BusNode;

void    BusInit();
void    BusWrite(uint8_t id, const void *src, uint8_t n);
void    BusRead(uint8_t id, void *dst, uint8_t n);
uint8_t BusHad(uint8_t id);

#endif // BUS_H
