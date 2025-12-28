#ifndef E290_API_H_
#define E290_API_H_
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "e290_hal.h"
#include "e290_port.h"

#ifndef E290_AT_TABLE_ENABLE
#define E290_AT_TABLE_ENABLE 0
#endif

#define E290_TX_HUART                0
#define E290_HOST_ADDR               0x00FFUL
#define E290_HOST_CHANNEL            23U

#define E290_DEFAULT_ADDR_H          0x00U                   // 地址高8位
#define E290_DEFAULT_ADDR_L          0xFFU                   // 地址低8位

#define E290_DEFAULT_NET_ID          0x01U                   // 网络id

#define E290_DEFAULT_CHANNEL         23U                     // 信道:13 - 32 , 423M-443MHz

#define E290_DEFAULT_TX_MODE         E290_TX_MODE_POINT      // 传输模式-透明/定点
#define E290_DEFAULT_WOR_ROLE        E290_WOR_ROLE_RX        // WOR角色-发送/接收
#define E290_DEFAULT_WOR_PERIOD      E290_WOR_PERIOD_3000MS  // WOR周期
#define E290_DEFAULT_WK_UP_DELAY     2000UL                  // WOR唤醒延时-ms

typedef enum {
    E290_OK = 0,
    E290_ERR = 1,
    E290_ERR_TIMEOUT = 2,
    E290_ERR_PARAM = 3,
    E290_ERR_RESPONSE = 4,
    E290_ERR_MODE = 5,
    E290_ERR_MEMORY = 13
} e290_err_t;

typedef struct e290_dev e290_dev_handle_t;

typedef enum {
    E290_MODE_NORMAL = 0,
    E290_MODE_WOR    = 1,
    E290_MODE_CFG    = 2,
    E290_MODE_SLEEP  = 3
} e290_mode_t;

typedef enum  {
    E290_REG_ADDR_H  = 0x00,
    E290_REG_ADDR_L  = 0x01,
    E290_REG_NET_ID  = 0x02,
    E290_REG_EGO     = 0x03,
    E290_REG_REG1    = 0x04,
    E290_REG_REG2    = 0x05,
    E290_REG_REG3    = 0x06,
    E290_REG_CRYPT_H = 0x07,        //只写
    E290_REG_CRYPT_L = 0x08,        //只写
    E290_REG_WK_UP_DELAY_H = 0x09,  //只写
    E290_REG_WK_UP_DELAY_L = 0x0A,  //只写
    E290_REG_MAX
} E290_REG_ADDR_t;

typedef struct {
    uint8_t addr_h;
    uint8_t addr_l;
    uint8_t net_id;
    uint8_t ego;
    uint8_t reg1;
    uint8_t reg2;
    uint8_t reg3;
    uint8_t crypt_h;
    uint8_t crypt_l;
} e290_regs_t;

typedef struct {
    e290_hal_config_t hal_config;
    e290_mode_t mode; // 状态：NORMAL/WOR/CFG/SLEEP
    e290_regs_t regs; // 寄存器参数集
    uint16_t wk_up_delay_ms; // WOR唤醒延时（可选），0表示不配置
} e290_device_config_t;

e290_err_t e290_device_init(e290_dev_handle_t *dev);
void e290_deinit(e290_dev_handle_t *dev);
e290_err_t e290_send(e290_dev_handle_t *dev, const uint8_t* data, uint32_t len, uint32_t timeout_ms);
e290_err_t e290_send_it(e290_dev_handle_t *dev, const uint8_t* data, uint32_t len);
e290_err_t e290_send_dma(e290_dev_handle_t *dev, const uint8_t* data, uint32_t len);
e290_err_t e290_receive(e290_dev_handle_t *dev, uint8_t* data, uint32_t len, uint32_t timeout_ms);
e290_err_t e290_receive_it(e290_dev_handle_t *dev, uint8_t* data, uint32_t len);
e290_err_t e290_receive_dma(e290_dev_handle_t *dev, uint8_t* data, uint32_t len);

void e290_reg_set_default(e290_regs_t* regs);
void e290_hal_config_set_default(e290_hal_config_t* hal_config);
bool e290_get_aux_status(e290_dev_handle_t* dev);

void e290_change_mode(e290_dev_handle_t *dev, e290_mode_t mode);
e290_err_t e290_set_wk_up_delay(e290_dev_handle_t *dev);

e290_err_t e290_send_addressed(e290_dev_handle_t* dev, uint16_t target_addr, uint8_t target_channel,const uint8_t* data, uint8_t d_size);
e290_err_t e290_send_transparent(e290_dev_handle_t* dev, const uint8_t* data, uint8_t d_size);
e290_err_t e290_device_register(const e290_device_config_t* config, e290_dev_handle_t **handle);


#endif
