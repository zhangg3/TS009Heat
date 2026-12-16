#ifndef BSP_DRIVER_CP_CIRCULARQUEUE_H_
#define BSP_DRIVER_CP_CIRCULARQUEUE_H_

#include "usart.h"

#define UART_RX_BUF_SIZE  256   /* 必须是 2 的幂 */
typedef struct
{
    uint8_t  buf[UART_RX_BUF_SIZE];
    volatile uint16_t head;   /* 写指针（中断里写） */
    volatile uint16_t tail;   /* 读指针（主循环读） */
} uart_ring_t;

void My_UART_RxCpltCallback(UART_HandleTypeDef *huart);

void uart1_rx_start(void);

void CP_esp32_to_stm32_data_check(void);

void CP_to_stm32_data_process(uint8_t *data, uint16_t data_len);


#endif /* BSP_DRIVER_CP_CIRCULARQUEUE_H_ */
