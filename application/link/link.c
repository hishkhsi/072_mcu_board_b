#include "link.h"
#include "bus.h"
#include "app_types.h"
#include "board_link.h"
#include "usart.h"
#include "main.h"

#define RING_SIZE 64

static LinkPeer peer;
static uint8_t  rx_byte;
static uint8_t  ring[RING_SIZE];
static uint8_t  ring_head;
static uint8_t  ring_tail;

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
    if (next != ring_tail)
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

    while (ring_tail != ring_head)
    {
        uint8_t b = ring[ring_tail];
        ring_tail = (uint8_t)((ring_tail + 1) % RING_SIZE);
        if (Link_PeerByte(&peer, HAL_GetTick(), b, ack))
        {
            HAL_UART_Transmit(&huart2, ack, LINK_ACK_SIZE, 5);
        }
    }

    Link_PeerTick(&peer, HAL_GetTick());

    ok = peer.online ? 1 : 0;
    BusWrite(BUS_LINK, &ok, 1);
    BusWrite(BUS_PEER, &peer.state, sizeof(peer.state));
}
