#ifndef E290_HAL_H_
#define E290_HAL_H_

#include <stdint.h>

#define E290_DEFAULT_RX_BUFFER_SIZE 256U
#define E290_DEFAULT_TX_BUFFER_SIZE 256U

#define E290_MODE_SWITCH_DELAY      50U
#define E290_AUX_READY_TIMEOUT      1000U

typedef enum {
    E290_MODE_NORMAL = 0,
    E290_MODE_WOR    = 1,
    E290_MODE_CFG    = 2,
    E290_MODE_SLEEP  = 3
} e290_mode_t;

typedef enum
{
    E290_BAUD_RATE_POS    = 5U,
    E290_BAUD_RATE_1200   = 0U << E290_BAUD_RATE_POS,   /*!< 波特率1200    */
    E290_BAUD_RATE_2400   = 1U << E290_BAUD_RATE_POS,   /*!< 波特率2400    */
    E290_BAUD_RATE_4800   = 2U << E290_BAUD_RATE_POS,   /*!< 波特率4800    */
    E290_BAUD_RATE_9600   = 3U << E290_BAUD_RATE_POS,   /*!< 波特率9600    -default*/
    E290_BAUD_RATE_19200  = 4U << E290_BAUD_RATE_POS,   /*!< 波特率19200   */
    E290_BAUD_RATE_38400  = 5U << E290_BAUD_RATE_POS,   /*!< 波特率38400   */
    E290_BAUD_RATE_57600  = 6U << E290_BAUD_RATE_POS,   /*!< 波特率57600   */
    E290_BAUD_RATE_115200 = 7U << E290_BAUD_RATE_POS,   /*!< 波特率115200  */
} e290_baud_rate_t;

typedef enum
{
    E290_PARITY_POS      = 3U,
    E290_PARITY_8N1      = 0U << E290_PARITY_POS, /*!< 串口校验位8N1 -default*/
    E290_PARITY_8O1      = 1U << E290_PARITY_POS, /*!< 串口校验位8O1 */
    E290_PARITY_8E1      = 2U << E290_PARITY_POS, /*!< 串口校验位8E1 */
    E290_PARITY_8N1_SAME = 3U << E290_PARITY_POS, /*!< 串口校验位8N1  */
} e290_parity_t;

typedef enum
{
    E290_AIR_RATE_POS   = 0U,
    E290_AIR_RATE_2P4K  = 2UL << E290_AIR_RATE_POS, /*!< 无线空中速率2.4k -default*/
    E290_AIR_RATE_4P8K  = 3UL << E290_AIR_RATE_POS, /*!< 无线空中速率4.8k  */
    E290_AIR_RATE_9P6K  = 4UL << E290_AIR_RATE_POS, /*!< 无线空中速率9.6k  */
    E290_AIR_RATE_19P2K = 5UL << E290_AIR_RATE_POS, /*!< 无线空中速率19.2k */
    E290_AIR_RATE_38P4K = 6UL << E290_AIR_RATE_POS, /*!< 无线空中速率38.4k */
    E290_AIR_RATE_62P5K = 7UL << E290_AIR_RATE_POS, /*!< 无线空中速率62.5k */
} e290_air_rate_t;
typedef enum
{
    E290_SUB_PACK_POS     = 6U,
    E290_SUB_PACK_240BYTE = 0UL << E290_SUB_PACK_POS, /*!< 分包设定240字节 -default*/
    E290_SUB_PACK_128BYTE = 1UL << E290_SUB_PACK_POS, /*!< 分包设定128字节    */
    E290_SUB_PACK_64BYTE  = 2UL << E290_SUB_PACK_POS, /*!< 分包设定64字节     */
    E290_SUB_PACK_32BYTE  = 3UL << E290_SUB_PACK_POS, /*!< 分包设定32字节     */
} e290_sub_pack_t;

typedef enum
{
    E290_RF_POWER_MODE_POS  = 5U,
    E290_RF_POWER_MODE_DCDC = 0UL << E290_RF_POWER_MODE_POS, /*!< 射频电源模式DCDC */
    E290_RF_POWER_MODE_LDO  = 1UL << E290_RF_POWER_MODE_POS, /*!< 射频电源模式LDO  -default*/
} e290_rf_power_mode_t;

typedef enum
{
    E290_RSSI_NOISE_POS = 4U,
    E290_RSSI_NOISE_DIS = 0UL << E290_RSSI_NOISE_POS, /*!< RSSI环境噪声使能 -default*/
    E290_RSSI_NOISE_EN  = 1UL << E290_RSSI_NOISE_POS, /*!< RSSI环境噪声使能 */
} e290_rssi_noise_t;
typedef enum
{
    E290_REG1_UNUSED_POS     = 2U,
    E290_REG1_UNUSED_DEFAULT = 0UL << E290_REG1_UNUSED_POS, /*!-default*/
} e290_reg1_unused_t;

typedef enum
{
    E290_DBM_POS = 0U,
    E290_DBM_20  = 0UL << E290_DBM_POS, /*!< 20dBm -default*/
    E290_DBM_18  = 1UL << E290_DBM_POS, /*!< 18dBm */
    E290_DBM_14  = 2UL << E290_DBM_POS, /*!< 14dBm */
    E290_DBM_10  = 3UL << E290_DBM_POS, /*!< 10dBm */
} e290_tx_power_t;
typedef enum
{
    E290_RSSI_BYTE_POS = 7U,
    E290_RSSI_BYTE_DIS = 0UL << E290_RSSI_BYTE_POS, /*!< 禁用RSSI字节 -default*/
    E290_RSSI_BYTE_EN  = 1UL << E290_RSSI_BYTE_POS, /*!< 启用RSSI字节*/
} e290_rssi_byte_enable_t;

typedef enum
{
    E290_TX_MODE_POS         = 6U,
    E290_TX_MODE_TRANSPARENT = 0UL << E290_TX_MODE_POS,     /*!< 透明传输-default*/
    E290_TX_MODE_ADDRESSED   = 1UL << E290_TX_MODE_POS,     /*!< 定点传输*/
} e290_tx_mode_t;

typedef enum
{
    E290_RELAY_POS = 5U,
    E290_RELAY_DIS = 0UL << E290_RELAY_POS, /*!< 禁用中继-default*/
    E290_RELAY_EN  = 1UL << E290_RELAY_POS, /*!< 启用中继*/
} e290_relay_t;

typedef enum
{
    E290_LBT_POS = 4U,
    E290_LBT_DIS = 0UL << E290_LBT_POS, /*!< 禁用LBT功能 -default*/
    E290_LBT_EN  = 1UL << E290_LBT_POS, /*!< 启用LBT功能*/
} e290_lbt_t;

typedef enum
{
    E290_WOR_ROLE_POS = 3U,
    E290_WOR_ROLE_RX  = 0UL << E290_WOR_ROLE_POS, /*!< WOR接收方 -default*/
    E290_WOR_ROLE_TX  = 1UL << E290_WOR_ROLE_POS, /*!< WOR发送方*/
} e290_wor_role_t;

typedef enum
{
    E290_WOR_PERIOD_POS    = 0U,
    E290_WOR_PERIOD_500MS  = 0UL << E290_WOR_PERIOD_POS, /*!< WOR周期500ms -default*/
    E290_WOR_PERIOD_1000MS = 1UL << E290_WOR_PERIOD_POS, /*!< WOR周期1000ms*/
    E290_WOR_PERIOD_1500MS = 2UL << E290_WOR_PERIOD_POS, /*!< WOR周期1500ms*/
    E290_WOR_PERIOD_2000MS = 3UL << E290_WOR_PERIOD_POS, /*!< WOR周期2000ms*/
    E290_WOR_PERIOD_2500MS = 4UL << E290_WOR_PERIOD_POS, /*!< WOR周期2500ms*/
    E290_WOR_PERIOD_3000MS = 5UL << E290_WOR_PERIOD_POS, /*!< WOR周期3000ms*/
    E290_WOR_PERIOD_3500MS = 6UL << E290_WOR_PERIOD_POS, /*!< WOR周期3500ms*/
    E290_WOR_PERIOD_4000MS = 7UL << E290_WOR_PERIOD_POS, /*!< WOR周期4000ms*/
} e290_wor_period_t;

#endif /* E290_HAL_H_ */
