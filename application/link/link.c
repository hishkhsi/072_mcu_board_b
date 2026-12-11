#include "link.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"
#include "usart.h"
#include "main.h"

#define RING_SIZE 64            // 接收环容量

static LinkPeer peer;           // 协议状态机本体
static uint8_t  rx_byte;        // 中断落地字节，必须 static
static uint8_t  ring[RING_SIZE];// 接收环
static uint8_t  ring_head;      // 中断写入位置
static uint8_t  ring_tail;      // 主循环读出位置

void LinkInit()
{
    Link_PeerInit(&peer);
    ring_head = 0;
    ring_tail = 0;
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart != &huart2) { return; }

    uint8_t next = (uint8_t)((ring_head + 1) % RING_SIZE);
    if (next != ring_tail)      // 环满则丢新字节
    {
        ring[ring_head] = rx_byte;
        ring_head = next;
    }
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

void LinkService()
{
    uint8_t ack[LINK_ACK_SIZE]; // 7 字节应答缓冲
    uint8_t ok;                 // 在线标志

    while (ring_tail != ring_head)
    {
        uint8_t b = ring[ring_tail];
        ring_tail = (uint8_t)((ring_tail + 1) % RING_SIZE);
        if (Link_PeerByte(&peer, HAL_GetTick(), b, ack))
        {
            HAL_UART_Transmit(&huart2, ack, LINK_ACK_SIZE, 5);   // 约 0.6ms
        }
    }

    Link_PeerTick(&peer, HAL_GetTick());    // 400ms 超时归初始

    ok = peer.online ? 1 : 0;
    BusWrite(BUS_LINK, &ok, 1);
    BusWrite(BUS_PEER, &peer.state, sizeof(peer.state));
}
