#include "e290_port.h"
#include "usart.h"

static void e290_stm32_gpio_set_value(e290_gpio_port_t gpio, uint8_t value)
{
    HAL_GPIO_WritePin(gpio.port, gpio.pin, (GPIO_PinState)value);
}

static uint8_t e290_stm32_gpio_get_value(e290_gpio_port_t gpio)
{
    return HAL_GPIO_ReadPin(gpio.port, gpio.pin);
}

static int32_t e290_stm32_uart_send(e290_uart_port_t uart, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return HAL_UART_Transmit(uart.huart, (uint8_t*)data, length, timeout_ms);
}

static int32_t e290_stm32_uart_receive(e290_uart_port_t uart, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return HAL_UART_Receive(uart.huart, data, length, timeout_ms);
}






void e290_port_gpio_set_value(e290_gpio_port_t gpio, uint8_t value)
{
    e290_stm32_gpio_set_value(gpio, value);
}

uint8_t e290_port_gpio_get_value(e290_gpio_port_t gpio)
{
    return e290_stm32_gpio_get_value(gpio);
}

int32_t e290_port_uart_send(e290_uart_port_t uart, const uint8_t *data, const uint32_t length, const uint32_t timeout_ms)
{
    return e290_stm32_uart_send(uart, data, length, timeout_ms);
}

int32_t e290_port_uart_receive(e290_uart_port_t uart, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return e290_stm32_uart_receive(uart, data, length, timeout_ms);
}


