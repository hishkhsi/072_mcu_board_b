// link：把 USART2 的字节流喂给 board_link 的状态机，并立刻回应答
#include "link.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"
#include "usart.h"
#include "main.h"

#define RING_SIZE 64

static LinkPeer peer;               // 协议状态机本体：synced / online / state 都在里面
static uint8_t  rx_byte;            // 中断落地处，回调没有形参，必须 static
static uint8_t  ring[RING_SIZE];
static uint8_t  ring_head;
static uint8_t  ring_tail;

void LinkInit()
{
    Link_PeerInit(&peer);           // 状态归初始：灯灭、舵机 90、synced=0
    ring_head = 0;
    ring_tail = 0;
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart != &huart2) { return; }

    uint8_t next = (uint8_t)((ring_head + 1) % RING_SIZE);
    if (next != ring_tail)          // 环满了就丢新字节，绝不覆盖还没处理的
    {
        ring[ring_head] = rx_byte;
        ring_head = next;
    }
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void LinkService()
{
    uint8_t ack[LINK_ACK_SIZE];
    uint8_t ok;

    while (ring_tail != ring_head)  // 先清接收队列，A 要求应答在 5ms 内
    {
        uint8_t b = ring[ring_tail];
        ring_tail = (uint8_t)((ring_tail + 1) % RING_SIZE);
        if (Link_PeerByte(&peer, HAL_GetTick(), b, ack))
        {
            HAL_UART_Transmit(&huart2, ack, LINK_ACK_SIZE, 5);   // 7 字节约 0.6ms
        }
    }

    Link_PeerTick(&peer, HAL_GetTick());                     // 400ms 超时归位

    ok = peer.online ? 1 : 0;
    BusWrite(BUS_LINK, &ok, 1);
    BusWrite(BUS_PEER, &peer.state, sizeof(peer.state));
}
