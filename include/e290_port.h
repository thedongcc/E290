#ifndef E290_STM32_H_
#define E290_STM32_H_

#include "main.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
} port_e290_gpio_t;

typedef UART_HandleTypeDef port_e290_uart_t;


void e290_port_gpio_set_value(void *gpio, uint8_t value);
uint8_t e290_port_gpio_get_value(void *gpio);
int32_t e290_port_uart_send(void *com_port, const uint8_t *data, uint32_t length, uint32_t timeout_ms);
int32_t e290_port_uart_send_it(void *com_port, const uint8_t *data, uint32_t length);
int32_t e290_port_uart_send_dma(void *com_port, const uint8_t *data, uint32_t length);
void e290_port_delay_ms(uint32_t ms);
int32_t e290_port_uart_receive(void *com_port, uint8_t *data, uint32_t length, uint32_t timeout_ms);
int32_t e290_port_uart_receive_it(void *com_port, uint8_t *data, uint32_t length);
int32_t e290_port_uart_receive_dma(void *com_port, uint8_t *data, uint32_t length);

#endif
