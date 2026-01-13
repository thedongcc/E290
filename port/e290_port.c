#include "E290_port.h"
#include "usart.h"

static void E290_stm32_gpio_set_value(E290_gpio_port_t gpio, uint8_t value)
{
    HAL_GPIO_WritePin(gpio.port, gpio.pin, (GPIO_PinState)value);
}

static uint8_t E290_stm32_gpio_get_value(E290_gpio_port_t gpio)
{
    return HAL_GPIO_ReadPin(gpio.port, gpio.pin);
}

static int32_t E290_stm32_uart_send(E290_uart_port_t uart, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return HAL_UART_Transmit(uart.huart, (uint8_t*)data, length, timeout_ms);
}

static int32_t E290_stm32_uart_receive(E290_uart_port_t uart, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return HAL_UART_Receive(uart.huart, data, length, timeout_ms);
}






void E290_port_gpio_set_value(E290_gpio_port_t gpio, uint8_t value)
{
    E290_stm32_gpio_set_value(gpio, value);
}

uint8_t E290_port_gpio_get_value(E290_gpio_port_t gpio)
{
    return E290_stm32_gpio_get_value(gpio);
}

int32_t E290_port_uart_send(E290_uart_port_t uart, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return E290_stm32_uart_send(uart, data, length, timeout_ms);
}

int32_t E290_port_uart_receive(E290_uart_port_t uart, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return E290_stm32_uart_receive(uart, data, length, timeout_ms);
}


