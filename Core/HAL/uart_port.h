#ifndef _UART_PORT_H
#define _UART_PORT_H

#define UARTPORT_RX_INIT_SIZE 16

#include "usart.h"

#include "string.h"
#include "malloc.h"
#include "stdint.h"


typedef struct{
    UART_HandleTypeDef *huart;

    // 消息队列管理
    uint16_t rx_queue;
    uint16_t rx_queue_size;
    uint16_t rx_queue_now_index;

}UartPort;

#endif