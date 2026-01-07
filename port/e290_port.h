#ifndef E290_STM32_H_
#define E290_STM32_H_

#include "main.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
} e290_gpio_port_t;

typedef struct
{
    UART_HandleTypeDef *huart;
}e290_uart_port_t;




#endif
