#ifndef E290_API_H_
#define E290_API_H_
#include <stdint.h>
#include "e290_hal.h"
#include "../port/e290_port.h"

typedef enum {
    E290_OK = 0,
    E290_ERR = 1,
    E290_ERR_TIMEOUT = 2,
    E290_ERR_PARAM = 3,
    E290_ERR_RESPONSE = 4,
    E290_ERR_MODE = 5,
    E290_ERR_REG = 6,
    E290_ERR_MEMORY = 13
} e290_err_t;

typedef enum  {
    E290_REG_ADDR_H  = 0x00,
    E290_REG_ADDR_L  = 0x01,
    E290_REG_NET_ID  = 0x02,
    E290_REG_EGO     = 0x03,
    E290_REG_REG1    = 0x04,
    E290_REG_REG2    = 0x05,
    E290_REG_REG3    = 0x06,
    E290_REG_MAX     = 0x07,

    E290_REG_CRYPT_H = 0x07,        //write only 只写
    E290_REG_CRYPT_L = 0x08,        //write only 只写
    E290_REG_WK_UP_DELAY_H = 0x09,  //write only 只写
    E290_REG_WK_UP_DELAY_L = 0x0A,  //write only 只写
} E290_REG_ADDR_t;

typedef struct {
    uint8_t addr_h;
    uint8_t addr_l;
    uint8_t net_id;
    uint8_t reg0;
    uint8_t reg1;
    uint8_t reg2;
    uint8_t reg3;
    uint8_t crypt_h;          // write only 只写
    uint8_t crypt_l;          // write only 只写
    uint8_t wk_up_delay_ms_l; // write only 只写, WOR唤醒延时（可选），0表示不配置
    uint8_t wk_up_delay_ms_h; // write only 只写
} e290_regs_t;

typedef struct {
    e290_uart_port_t uart;
    e290_gpio_port_t M1;
    e290_gpio_port_t M0;
    e290_gpio_port_t AUX;

    int32_t (*uart_send)(e290_uart_port_t uart, const uint8_t *data, uint32_t len, uint32_t timeout_ms);
    int32_t (*uart_receive)(e290_uart_port_t uart, uint8_t *data, uint32_t len, uint32_t timeout_ms);

    void (*gpio_set_value)(e290_gpio_port_t gpio, uint8_t value);
    uint8_t (*gpio_get_value)(e290_gpio_port_t gpio);

    e290_regs_t regs;
} e290_handle_t;


void e290_port_gpio_set_value(e290_gpio_port_t gpio, uint8_t value);
uint8_t e290_port_gpio_get_value(e290_gpio_port_t gpio);
int32_t e290_port_uart_send(e290_uart_port_t uart, const uint8_t *data, uint32_t length, uint32_t timeout_ms);
int32_t e290_port_uart_receive(e290_uart_port_t uart, uint8_t *data, uint32_t length, uint32_t timeout_ms);

e290_err_t e290_init(e290_handle_t* handle);
e290_err_t e290_update_regs(e290_handle_t *handle);

e290_err_t e290_receive(e290_handle_t *handle, uint8_t* data, uint32_t len, uint32_t timeout_ms);
e290_err_t e290_send_addressed(e290_handle_t* handle, uint16_t target_addr, uint8_t target_channel, const uint8_t* data,
                               uint8_t d_size, uint32_t timeout_ms);
e290_err_t e290_send_transparent(e290_handle_t* handle, const uint8_t* data, uint8_t d_size, uint32_t timeout_ms);

uint8_t e290_get_aux_status(e290_handle_t* handle);

e290_err_t e290_change_mode(e290_handle_t *handle, e290_mode_t mode);
e290_err_t e290_set_wk_up_delay(e290_handle_t *handle);


void e290_set_baudrate(e290_handle_t* handle, e290_baud_rate_t baudrate);
void e290_set_parity(e290_handle_t* handle, e290_parity_t parity);
void e290_set_air_rate(e290_handle_t* handle, e290_air_rate_t air_rate);
void e290_set_sub_pack(e290_handle_t* handle, e290_sub_pack_t sub_pack);
void e290_set_rf_power_mode(e290_handle_t* handle, e290_rf_power_mode_t rf_power_mode);
void e290_set_rssi_noise(e290_handle_t* handle, e290_rssi_noise_t rssi);
void e290_set_tx_power(e290_handle_t* handle, e290_tx_power_t tx_power);
void e290_set_rssi_enable(e290_handle_t* handle, e290_rssi_byte_enable_t rssi_enable);
void e290_set_tx_mode(e290_handle_t* handle, e290_tx_mode_t tx_mode);
void e290_set_relay(e290_handle_t* handle, e290_relay_t relay);
void e290_set_lbt(e290_handle_t* handle, e290_lbt_t lbt);
void e290_set_wor_role(e290_handle_t* handle, e290_wor_role_t wor_role);
void e290_set_wor_period(e290_handle_t* handle, e290_wor_period_t wor_period);
#endif
