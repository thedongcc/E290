#include "e290_api.h"
#include "../port/e290_port.h"
#include <stdlib.h>
#include <string.h>


uint8_t e290_get_aux_status(e290_handle_t* handle)
{
    if (handle == NULL || handle->gpio_get_value == NULL)
    {
        //because when E290 is operable, aux level is high,so return 0 means failed
        return 0;
    }
    return handle->gpio_get_value(handle->AUX);
}

static e290_err_t e290_send(e290_handle_t* handle, const uint8_t* data, const uint32_t len, const uint32_t timeout_ms)
{
    if (!handle || !data || len == 0 || handle->uart_send == NULL)
    {
        return E290_ERR_PARAM;
    }

    const int ret = handle->uart_send(handle->uart, data, len, timeout_ms);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_receive(e290_handle_t* handle, uint8_t* data, const uint32_t len, const uint32_t timeout_ms)
{
    if (handle == NULL || handle->uart_receive == NULL || !data || len == 0 )
    {
        return E290_ERR_PARAM;
    }
    const int ret = handle->uart_receive(handle->uart, data, len, timeout_ms);
    if (ret != 0)
    {
        return E290_ERR;
    }
    return ret;
}

e290_err_t e290_change_mode(e290_handle_t* handle, const e290_mode_t mode)
{
    if (!handle || handle->gpio_set_value == NULL)
    {
        return E290_ERR_PARAM;
    }

    uint8_t m0_val = 0;
    uint8_t m1_val = 0;
    if (mode == E290_MODE_NORMAL)
    {
        m1_val = 0;
        m0_val = 0;
    } else if (mode == E290_MODE_WOR)
    {
        m1_val = 0;
        m0_val = 1;
    } else if (mode == E290_MODE_CFG)
    {
        m1_val = 1;
        m0_val = 0;
    } else
    {
        m1_val = 1;
        m0_val = 1;
    }

    handle->gpio_set_value(handle->M0, m0_val);
    handle->gpio_set_value(handle->M1, m1_val);

    return E290_OK;
}

e290_err_t e290_send_addressed(e290_handle_t* handle, const uint16_t target_addr, const uint8_t target_channel,
                               const uint8_t* data, const uint8_t d_size, const uint32_t timeout_ms)
{
    if (handle == NULL || !data || d_size == 0)
    {
        return E290_ERR_PARAM;
    }

    uint8_t buf[64] = {0};

    buf[0] = (uint8_t)(target_addr >> 8);
    buf[1] = (uint8_t)(target_addr & 0xFF);
    buf[2] = target_channel;
    memcpy(&buf[3], data, d_size);

    return e290_send(handle, buf, (uint32_t)d_size + 3, timeout_ms);
}

e290_err_t e290_send_transparent(e290_handle_t* handle, const uint8_t* data, const uint8_t d_size, const uint32_t timeout_ms)
{
    return e290_send(handle, data, d_size, timeout_ms);
}

e290_err_t e290_set_reg(e290_handle_t* handle, const E290_REG_ADDR_t start_reg, const uint8_t reg_sum,
                        const uint8_t* param)
{
    if (handle == NULL || !param || reg_sum == 0 || start_reg + reg_sum > E290_REG_MAX)
    {
        return E290_ERR_PARAM;
    }

    const uint8_t len = reg_sum + 3;//this is decided by reference manual's set reg format

    uint8_t frame[E290_REG_MAX+3] = {0};
    frame[0] = 0xC0;
    frame[1] = start_reg;
    frame[2] = reg_sum;
    memcpy(&frame[3], param, reg_sum);

    e290_err_t ret = e290_send(handle, frame, len, 200);
    if (ret != E290_OK)
    {
        return ret;
    }

    uint8_t resp[E290_REG_MAX+3] = {0};
    ret = e290_receive(handle, resp, len, 200);
    if (ret != E290_OK)
    {
        return ret;
    }

    if (memcmp(&frame[1], &resp[1], len - 1) != 0)
    {
        return E290_ERR_REG;
    }

    return E290_OK;
}

e290_err_t e290_get_reg(e290_handle_t* handle, const E290_REG_ADDR_t start_reg, const uint8_t reg_sum,
                        uint8_t* out_buf)
{
    if (handle == NULL || !out_buf || reg_sum == 0 || start_reg + reg_sum > E290_REG_MAX) //the last four regs are write-only
    {
        return E290_ERR_PARAM;
    }

    const uint8_t frame[3] = {0xC1, start_reg, reg_sum};
    const e290_err_t r = e290_send(handle, frame, sizeof(frame) / sizeof(frame[0]), 100);
    if (r != E290_OK)
    {
        return r;
    }

    uint8_t resp[50] = {0};
    const int rr = e290_receive(handle, resp, (uint32_t)reg_sum + 3, 100);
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

e290_err_t e290_set_wk_up_delay(e290_handle_t* handle)
{
    if (!handle || handle->gpio_set_value == NULL)
    {
        return E290_ERR_PARAM;
    }
    const e290_err_t ret = e290_get_reg(handle, E290_REG_WK_UP_DELAY_H, 2, (uint8_t*)&handle->regs.wk_up_delay_ms_l);
    if (ret != E290_OK)
    {
        return ret;
    }

    return E290_OK;
}

void e290_set_baudrate(e290_handle_t* handle, const e290_baud_rate_t baudrate)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg0 |= baudrate;
}

void e290_set_parity(e290_handle_t* handle, const e290_parity_t parity)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg0 |= parity;
}

void e290_set_air_rate(e290_handle_t* handle, const e290_air_rate_t air_rate)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg0 |= air_rate;
}

void e290_set_sub_pack(e290_handle_t* handle, const e290_sub_pack_t sub_pack)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg1 |= sub_pack;
}

void e290_set_rf_power_mode(e290_handle_t* handle, const e290_rf_power_mode_t rf_power_mode)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg1 |= rf_power_mode;
}

void e290_set_rssi_noise(e290_handle_t* handle, const e290_rssi_noise_t rssi)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg1 |= rssi;
}

void e290_set_tx_power(e290_handle_t* handle, const e290_tx_power_t tx_power)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg1 |= tx_power;
}

void e290_set_rssi_enable(e290_handle_t* handle, const e290_rssi_byte_enable_t rssi_enable)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= rssi_enable;
}

void e290_set_tx_mode(e290_handle_t* handle, const e290_tx_mode_t tx_mode)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= tx_mode;
}

void e290_set_relay(e290_handle_t* handle, const e290_relay_t relay)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= relay;
}

void e290_set_lbt(e290_handle_t* handle, const e290_lbt_t lbt)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= lbt;
}

void e290_set_wor_role(e290_handle_t* handle, const e290_wor_role_t wor_role)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= wor_role;
}

void e290_set_wor_period(e290_handle_t* handle, const e290_wor_period_t wor_period)
{
    if (handle == NULL)
    {
        return;
    }
    handle->regs.reg3 |= wor_period;
}

__attribute__((weak)) e290_err_t e290_init(e290_handle_t* handle)
{
    if (handle == NULL)
    {
        return E290_ERR_PARAM;
    }

    handle->gpio_get_value = e290_port_gpio_get_value;
    handle->gpio_set_value = e290_port_gpio_set_value;
    handle->uart_send      = e290_port_uart_send;
    handle->uart_receive   = e290_port_uart_receive;

    return E290_OK;
}

e290_err_t e290_update_regs(e290_handle_t* handle)
{
    e290_err_t ret = E290_OK;

    if (handle == NULL)
    {
        return E290_ERR_PARAM;
    }

    ret = e290_set_reg(handle, E290_REG_ADDR_H, E290_REG_MAX, (uint8_t*)&handle->regs);
    if (ret != E290_OK)
    {
        return ret;
    }

    if (handle->regs.wk_up_delay_ms_h > 0U || handle->regs.wk_up_delay_ms_l > 0U) {
        ret = e290_set_wk_up_delay(handle);
        if (ret != E290_OK)
        {
            return ret;
        }
    }

    return E290_OK;
}

void e290_deinit(e290_handle_t* handle)
{
    if (handle == NULL)
    {
        return;
    }

    memset(handle, 0, sizeof(e290_handle_t));
}

#define E290_AT_TABLE_ENABLE 0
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
