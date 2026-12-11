#ifndef BUS_H
#define BUS_H

#include <stdint.h>

#define BUS_NODE_MAX 8
#define BUS_BUF_LEN  32

enum
{
    BUS_LINK = 0,
    BUS_PEER,
    BUS_LED,
    BUS_SRV,
    BUS_SLOT_MAX
};

typedef struct BusNode
{
    struct BusNode *next;
    uint8_t id;
    uint8_t len;
    uint8_t buf[BUS_BUF_LEN];
} BusNode;

void    BusInit();
void    BusWrite(uint8_t id, const void *src, uint8_t n);
void    BusRead(uint8_t id, void *dst, uint8_t n);
uint8_t BusHad(uint8_t id);

#endif
