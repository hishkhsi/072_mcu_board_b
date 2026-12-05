// link：UART 收发适配层；协议本体在 board_link.c，与 A 板共用同一份
#ifndef LINK_H
#define LINK_H

void LinkInit();
void LinkService();     // 主循环每圈都调：收字节、应答、发布状态

#endif // LINK_H
