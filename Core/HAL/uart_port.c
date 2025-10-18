#include "uart_port.h"

UartPort* UartPort_Init(UART_HandleTypeDef *huart){
    UartPort* obj = malloc(sizeof(UartPort));
    memset(obj, 0, sizeof(UartPort));
    obj->huart = huart;
    obj->rx_queue = malloc(UARTPORT_RX_INIT_SIZE * sizeof(uint16_t));
    obj->rx_queue_size = UARTPORT_RX_INIT_SIZE;
    obj->rx_queue_now_index = 0;
    
    return obj;
}