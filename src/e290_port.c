#include "e290_port.h"
#include <string.h>
#include "usart.h"

static void e290_stm32_gpio_set_value(void *gpio, uint8_t value)
{
    const port_e290_gpio_t* info = (port_e290_gpio_t*)gpio;
    HAL_GPIO_WritePin(info->port, info->pin, (GPIO_PinState)value);
}

static uint8_t e290_stm32_gpio_get_value(void *gpio)
{
    const port_e290_gpio_t* info = (port_e290_gpio_t*)gpio;
    return HAL_GPIO_ReadPin(info->port, info->pin);
}

static int32_t e290_stm32_uart_send(void *com_port, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return HAL_UART_Transmit(com_port, (uint8_t*)data, length, timeout_ms);
}
static int32_t e290_stm32_uart_send_it(void *com_port, const uint8_t *data, const uint32_t length)
{
    return HAL_UART_Transmit_IT(com_port, (uint8_t*)data, length);
}
static int32_t e290_stm32_uart_send_dma(void *com_port, const uint8_t *data, const uint32_t length)
{
    return HAL_UART_Transmit_DMA(com_port, (uint8_t*)data, length);
}



static int32_t e290_stm32_uart_receive(void *com_port, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return HAL_UART_Receive(com_port, data, length, timeout_ms);
}

static int32_t e290_stm32_uart_receive_it(void *com_port, uint8_t *data, uint32_t length)
{
    return HAL_UART_Receive_IT(com_port, data, length);
}

static int32_t e290_stm32_uart_receive_dma(void *com_port, uint8_t *data, uint32_t length)
{
    UNUSED(com_port);
    UNUSED(data);
    UNUSED(length);

    return 0;
}



void e290_port_gpio_set_value(void *gpio, uint8_t value)
{
    e290_stm32_gpio_set_value(gpio, value);
}

uint8_t e290_port_gpio_get_value(void *gpio)
{
    return e290_stm32_gpio_get_value(gpio);
}

int32_t e290_port_uart_send(void *com_port, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return e290_stm32_uart_send(com_port, data, length, timeout_ms);
}
int32_t e290_port_uart_send_it(void *com_port, const uint8_t *data, const uint32_t length)
{
    return e290_stm32_uart_send_it(com_port, data, length);
}
int32_t e290_port_uart_send_dma(void *com_port, const uint8_t *data, const uint32_t length)
{
    return e290_stm32_uart_send_dma(com_port, data, length);
}

void e290_port_delay_ms(uint32_t ms)
{
    // HAL_Delay(ms);
}

int32_t e290_port_uart_receive(void *com_port, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return e290_stm32_uart_receive(com_port, data, length, timeout_ms);
}

int32_t e290_port_uart_receive_it(void *com_port, uint8_t *data, uint32_t length)
{
    return e290_stm32_uart_receive_it(com_port, data, length);
}

int32_t e290_port_uart_receive_dma(void *com_port, uint8_t *data, const uint32_t length)
{
    return e290_stm32_uart_receive_dma(com_port, data, length);
}

