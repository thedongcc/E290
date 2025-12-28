#include "e290_api.h"
#include "e290_port.h"
#include <stdlib.h>
#include <string.h>

struct e290_dev
{
    e290_hal_config_t hal_config;
    e290_mode_t mode;
    e290_regs_t regs;
    uint16_t wk_up_delay_ms;
    bool is_registered;
    bool is_activated;
};

#define E290_FRAME_HEAD 0xEE
#define E290_FRAME_TAIL 0xFF
#define E290_FRAME_HEAD_INDEX 0
#define E290_FRAME_LENGTH_INDEX 1
#define E290_FRAME_CMD_INDEX 2
#define E290_FRAME_CLIENT_ADDR_H_INDEX 3
#define E290_FRAME_CLIENT_ADDR_L_INDEX 4

bool e290_get_aux_status(e290_dev_handle_t* dev)
{
    if (!dev || !dev->hal_config.aux_gpio || !dev->hal_config.gpio_get_value)
    {
        return false;
    }
    return dev->hal_config.gpio_get_value(dev->hal_config.aux_gpio);
}

e290_err_t e290_send(e290_dev_handle_t* dev, const uint8_t* data, const uint32_t len, const uint32_t timeout_ms)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_send == NULL)
    {
        return E290_ERR_PARAM;
    }

    const int ret = dev->hal_config.uart_send(dev->hal_config.com_port, data, len, timeout_ms);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_send_it(e290_dev_handle_t* dev, const uint8_t* data, const uint32_t len)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_send == NULL)
    {
        return E290_ERR_PARAM;
    }

    const int ret = dev->hal_config.uart_send_it(dev->hal_config.com_port, data, len);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_send_dma(e290_dev_handle_t* dev, const uint8_t* data, const uint32_t len)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_send_dma == NULL)
    {
        return E290_ERR_PARAM;
    }

    const int ret = dev->hal_config.uart_send_dma(dev->hal_config.com_port, data, len);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_receive(e290_dev_handle_t* dev, uint8_t* data, const uint32_t len, const uint32_t timeout_ms)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_receive == NULL)
    {
        return E290_ERR_PARAM;
    }
    const int ret = dev->hal_config.uart_receive(dev->hal_config.com_port, data, len, timeout_ms);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_receive_it(e290_dev_handle_t* dev, uint8_t* data, const uint32_t len)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_receive_it == NULL)
    {
        return E290_ERR_PARAM;
    }
    const int ret = dev->hal_config.uart_receive_it(dev->hal_config.com_port, data, len);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_receive_dma(e290_dev_handle_t* dev, uint8_t* data, const uint32_t len)
{
    if (!dev || !data || len == 0 || dev->hal_config.uart_receive_dma == NULL)
    {
        return E290_ERR_PARAM;
    }
    const int ret = dev->hal_config.uart_receive_dma(dev->hal_config.com_port, data, len);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

void e290_change_mode(e290_dev_handle_t* dev, const e290_mode_t mode)
{
    if (!dev || dev->hal_config.gpio_set_value == NULL)
    {
        return;
    }

    uint8_t m0 = 0;
    uint8_t m1 = 0;
    if (mode == E290_MODE_NORMAL)
    {
        m1 = 0;
        m0 = 0;
    } else if (mode == E290_MODE_WOR)
    {
        m1 = 0;
        m0 = 1;
    } else if (mode == E290_MODE_CFG)
    {
        m1 = 1;
        m0 = 0;
    } else
    {
        m1 = 1;
        m0 = 1;
    }

    dev->hal_config.gpio_set_value(dev->hal_config.m0_gpio, m0);
    dev->hal_config.gpio_set_value(dev->hal_config.m1_gpio, m1);
}

e290_err_t e290_send_addressed(e290_dev_handle_t* dev, const uint16_t target_addr, const uint8_t target_channel,
                               const uint8_t* data, const uint8_t d_size)
{
    if (!dev || !data || d_size == 0)
    {
        return E290_ERR_PARAM;
    }

    uint8_t buf[64] = {0};

    buf[0] = (uint8_t)(target_addr >> 8);
    buf[1] = (uint8_t)(target_addr & 0xFF);
    buf[2] = target_channel;
    memcpy(&buf[3], data, d_size);

    return e290_send(dev, buf, (uint32_t)d_size + 3,100);
}

e290_err_t e290_send_transparent(e290_dev_handle_t* dev, const uint8_t* data, const uint8_t d_size)
{
    return e290_send_dma(dev, data, d_size);
}

e290_err_t e290_set_reg(e290_dev_handle_t* dev, const E290_REG_ADDR_t start_reg, const uint8_t reg_sum,
                        const uint8_t* param)
{
    if (!dev || !param || reg_sum == 0 || start_reg + reg_sum > E290_REG_MAX)
    {
        return E290_ERR_PARAM;
    }

    uint8_t frame[16] = {0};
    frame[0] = 0xC0;
    frame[1] = start_reg;
    frame[2] = reg_sum;
    memcpy(&frame[3], param, reg_sum);

    const e290_err_t r = e290_send(dev, frame, (uint32_t)reg_sum + 3, 100);
    if (r != E290_OK)
    {
        return r;
    }

    uint8_t resp[50] = {0};
    const int rr = e290_receive(dev, resp, (uint32_t)reg_sum + 3, 100);
    if (rr != 0)
    {
        return E290_ERR_TIMEOUT;
    }

    if (memcmp(&frame[1], &resp[1], reg_sum + 2) != 0)
    {
        return E290_ERR_RESPONSE;
    }
    return E290_OK;
}

e290_err_t e290_get_reg(e290_dev_handle_t* dev, const E290_REG_ADDR_t start_reg, const uint8_t reg_sum,
                        uint8_t* out_buf)
{
    if (!dev || !out_buf || reg_sum == 0 || start_reg + reg_sum > E290_REG_MAX - 4) //最后4个寄存器是只写的
    {
        return E290_ERR_PARAM;
    }

    const uint8_t frame[3] = {0xC1, start_reg, reg_sum};
    const e290_err_t r = e290_send(dev, frame, sizeof(frame) / sizeof(frame[0]), 100);
    if (r != E290_OK)
    {
        return r;
    }

    uint8_t resp[50] = {0};
    const int rr = e290_receive(dev, resp, (uint32_t)reg_sum + 3, 100);
    if (rr != 0)
    {
        return E290_ERR_TIMEOUT;
    }

    if (memcmp(frame, resp, 3) != 0)
    {
        return E290_ERR_RESPONSE;
    }
    memcpy(out_buf, &resp[3], reg_sum);
    return E290_OK;
}

e290_err_t e290_device_register(const e290_device_config_t* config, e290_dev_handle_t** handle)
{
    if (config == NULL)
    {
        return E290_ERR_PARAM;
    }
    if (config->hal_config.com_port == NULL)
    {
        return E290_ERR_PARAM;
    }
    if (config->hal_config.uart_send == NULL || config->hal_config.uart_receive == NULL)
    {
        return E290_ERR_PARAM;
    }
    if (config->hal_config.gpio_set_value == NULL || config->hal_config.gpio_get_value == NULL)
    {
        return E290_ERR_PARAM;
    }
    if (config->hal_config.m0_gpio == NULL || config->hal_config.m1_gpio == NULL)
    {
        return E290_ERR_PARAM;
    }

    e290_dev_handle_t* _dev = (e290_dev_handle_t*)malloc(sizeof(struct e290_dev));
    if (_dev == NULL)
    {
        return E290_ERR_MEMORY;
    }
    memset(_dev, 0, sizeof(*_dev));
    _dev->hal_config = config->hal_config;
    _dev->mode = config->mode;
    _dev->regs = config->regs;
    _dev->wk_up_delay_ms = config->wk_up_delay_ms;
    _dev->is_registered = true;
    _dev->is_activated = false;
    *handle = _dev;

    return E290_OK;
}

e290_err_t e290_set_wk_up_delay(e290_dev_handle_t* dev)
{
    if (!dev || !dev->is_registered)
    {
        return E290_ERR_PARAM;
    }
    const e290_err_t r = e290_get_reg(dev, E290_REG_WK_UP_DELAY_H, 2, (uint8_t*)&dev->wk_up_delay_ms);
    if (r != E290_OK)
    {
        return r;
    }

    return E290_OK;
}

void e290_hal_config_set_default(e290_hal_config_t* hal_config)
{
    if (hal_config == NULL)
    {
        return;
    }

    hal_config->com_port = NULL;
    hal_config->m0_gpio = NULL;
    hal_config->m1_gpio = NULL;
    hal_config->aux_gpio = NULL;
    hal_config->gpio_set_value = e290_port_gpio_set_value;
    hal_config->gpio_get_value = e290_port_gpio_get_value;
    hal_config->uart_send = e290_port_uart_send;
    hal_config->uart_send_it = e290_port_uart_send_it;
    hal_config->uart_send_dma = e290_port_uart_send_dma;
    hal_config->uart_receive = e290_port_uart_receive;
    hal_config->uart_receive_it = e290_port_uart_receive_it;
    hal_config->uart_receive_dma = e290_port_uart_receive_dma;
}

void e290_reg_set_default(e290_regs_t* regs)
{
    if (!regs)
    {
        return;
    }

    regs->addr_h = E290_DEFAULT_ADDR_H;
    regs->addr_l = E290_DEFAULT_ADDR_L;
    regs->net_id = E290_DEFAULT_NET_ID;
    regs->ego = E290_BAUD_RATE_9600 | E290_PARITY_8N1 | E290_AIR_RATE_2P4K;
    regs->reg1 = E290_SUB_PACK_240BYTE | E290_POWER_MODE_LDO | E290_RSSI_NOISE_DIS |
        E290_REG1_UNUSED_DEFAULT | E290_dBm_20;
    regs->reg2 = E290_DEFAULT_CHANNEL;
    regs->reg3 = E290_RSSI_BYTE_DIS | E290_DEFAULT_TX_MODE | E290_RELAY_DIS |
        E290_LBT_DIS | E290_DEFAULT_WOR_ROLE | E290_DEFAULT_WOR_PERIOD;
}

__attribute__((weak)) e290_err_t e290_device_init(e290_dev_handle_t* dev)
{
    e290_err_t r = E290_OK;

    r = e290_set_reg(dev, E290_REG_ADDR_H, E290_REG_MAX, (uint8_t*)&dev->regs);
    if (r != E290_OK)
    {
        return r;
    }

    if (dev->wk_up_delay_ms > 0U) {
        r = e290_set_wk_up_delay(dev);
        if (r != E290_OK) { return r; }
    }

    dev->is_activated = true;
    return E290_OK;
}

void e290_deinit(e290_dev_handle_t* dev)
{
    if (!dev || dev->is_registered == false)
    {
        return;
    }
    memset(dev, 0, sizeof(e290_dev_handle_t));
}


#if E290_AT_TABLE_ENABLE
static const e290_at_table_t at_table_cmd[] = {
    {"AT+IAP", "进入IAP升级模式"},
    {"AT+RESET", "设备重启"},

};

static const e290_at_table_t at_table_setting[] = {
    {"AT+ADDR=%ld\r\n", "设置设备地址"},
    {"AT+NETID=%ld\r\n", "设置网络ID"},
    {"AT+CHANNEL=%ld\r\n", "设置通信信道"},
    {"AT+UART=%ld,%c\r\n", "设置串口参数(波特率/校验/停止位)"},
    {"AT+AIRRATE=%ld\r\n", "设置空中速率"},
    {"AT+TXPOWER=%ld\r\n", "设置发射功率"},
    {"AT+SUBPACK=%ld\r\n", "设置包长上限"},
    {"AT+RSSI=%ld\r\n", "设置RSSI上报使能"},
    {"AT+TXMODE=%ld\r\n", "设置传输模式(透明/定点)"},
    {"AT+RELAY=%ld\r\n", "设置自动中继开关"},
    {"AT+LBT=%ld\r\n", "设置LBT侦听功能"},
    {"AT+WORROLE=%ld\r\n", "设置WOR角色"},
    {"AT+WORPERIOD=%ld\r\n", "设置WOR周期"},
};

static const e290_at_table_t at_table_inquire[] = {
    {"AT+VERSION?", "查询固件版本"},
    {"AT+ADDR?", "查询设备地址"},
    {"AT+NETID?", "查询网络ID"},
    {"AT+CHANNEL?", "查询通信信道"},
    {"AT+UART?", "查询串口参数"},
    {"AT+AIRRATE?", "查询空中速率"},
    {"AT+TXPOWER?", "查询发射功率"},
    {"AT+SUBPACK?", "查询包长上限"},
    {"AT+RSSI?", "查询RSSI上报"},
    {"AT+TXMODE?", "查询传输模式"},
    {"AT+RELAY?", "查询自动中继"},
    {"AT+LBT?", "查询LBT状态"},
    {"AT+WORROLE?", "查询WOR角色"},
    {"AT+WORPERIOD?", "查询WOR周期"},
};

static const e290_at_table_t at_table_param[] = {
    {"ADDR=<0~65535>", "设备地址"},
    {"NETID=<0~65535>", "网络ID"},
    {"CHANNEL=<0~83>", "通信信道"},
    {"UART=<1200|2400|4800|9600|19200|38400|57600|115200>,<N|O|E>,<1|2>", "串口参数"},
    {"AIRRATE=<2.4K|4.8K|9.6K|19.2K|38.4K|62.5K>", "空中速率"},
    {"TXPOWER=<22|17|13|10>", "发射功率dBm"},
    {"SUBPACK=<240|128|64|32>", "包长上限"},
    {"RSSI=<0|1>", "RSSI上报"},
    {"TXMODE=<0|1>", "传输模式"},
    {"RELAY=<0|1>", "自动中继"},
    {"LBT=<0|1>", "LBT侦听"},
    {"WORROLE=<0|1>", "WOR角色"},
    {"WORPERIOD=<0..7>", "WOR周期代码"},
};
#endif
