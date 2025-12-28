#ifndef E290_HAL_H_
#define E290_HAL_H_
#include <stdint.h>


#define E290_DEFAULT_RX_BUFFER_SIZE 256U
#define E290_DEFAULT_TX_BUFFER_SIZE 256U

#define E290_MODE_SWITCH_DELAY      50U
#define E290_AUX_READY_TIMEOUT      1000U


typedef struct {
    void* com_port;
    void* m0_gpio;
    void* m1_gpio;
    void* aux_gpio;

    int32_t (*uart_send)(void *com_port, const uint8_t *data, uint32_t len, uint32_t timeout_ms);
    int32_t (*uart_send_it)(void *com_port, const uint8_t *data, uint32_t len);
    int32_t (*uart_send_dma)(void *com_port, const uint8_t *data, uint32_t len);

    int32_t (*uart_receive)(void *com_port, uint8_t *data, uint32_t len, uint32_t timeout_ms);
    int32_t (*uart_receive_it)(void *com_port, uint8_t *data, uint32_t len);
    int32_t (*uart_receive_dma)(void *com_port, uint8_t *data, uint32_t len);

    void (*gpio_set_value)(void *gpio, uint8_t value);
    uint8_t (*gpio_get_value)(void *gpio);
} e290_hal_config_t;


// 位域映射宏
//REG0
#define E290_BAUD_RATE_Pos        (5U)                                //偏移量
#define E290_BAUD_RATE_1200       (0UL << E290_BAUD_RATE_Pos)          /*!< 0b 000_00000 */
#define E290_BAUD_RATE_2400       (1UL << E290_BAUD_RATE_Pos)          /*!< 0b 001_00000 */
#define E290_BAUD_RATE_4800       (2UL << E290_BAUD_RATE_Pos)          /*!< 0b 010_00000 */
#define E290_BAUD_RATE_9600       (3UL << E290_BAUD_RATE_Pos)          /*!< 0b 011_00000 -default*/
#define E290_BAUD_RATE_19200      (4UL << E290_BAUD_RATE_Pos)          /*!< 0b 100_00000 */
#define E290_BAUD_RATE_38400      (5UL << E290_BAUD_RATE_Pos)          /*!< 0b 101_00000 */
#define E290_BAUD_RATE_57600      (6UL << E290_BAUD_RATE_Pos)          /*!< 0b 110_00000 */
#define E290_BAUD_RATE_115200     (7UL << E290_BAUD_RATE_Pos)          /*!< 0b 111_00000 */

#define E290_PARITY_Pos           (3U)
#define E290_PARITY_8N1           (0UL << E290_PARITY_Pos)             /*!< 0b 000_00_000 -default*/
#define E290_PARITY_8O1           (1UL << E290_PARITY_Pos)             /*!< 0b 000_01_00 */
#define E290_PARITY_8E1           (2UL << E290_PARITY_Pos)             /*!< 0b 000_10_000 */

#define E290_AIR_RATE_Pos         (0U)
#define E290_AIR_RATE_2P4K        (2UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_010 -default*/
#define E290_AIR_RATE_4P8K        (3UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_011 */
#define E290_AIR_RATE_9P6K        (4UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_100 */
#define E290_AIR_RATE_19P2K       (5UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_101 */
#define E290_AIR_RATE_38P4K       (6UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_110 */
#define E290_AIR_RATE_62P5K       (7UL << E290_AIR_RATE_Pos)           /*!< 0b 00000_111 */

//REG1
#define E290_SUB_PACK_Pos         (6U)
#define E290_SUB_PACK_240BYTE     (0UL << E290_PARITY_Pos)             /*!< 0b 00_000000 -default*/
#define E290_SUB_PACK_128BYTE     (1UL << E290_PARITY_Pos)             /*!< 0b 01_000000 */
#define E290_SUB_PACK_64BYTE      (2UL << E290_PARITY_Pos)             /*!< 0b 10_000000 */
#define E290_SUB_PACK_32BYTE      (3UL << E290_PARITY_Pos)             /*!< 0b 11_000000 */

#define E290_POWER_MODE_Pos       (5U)
#define E290_POWER_MODE_DCDC      (0UL << E290_POWER_MODE_Pos)            /*!< 0b 00_0_00000 -default*/
#define E290_POWER_MODE_LDO       (1UL << E290_POWER_MODE_Pos)            /*!< 0b 00_0_00000 */

#define E290_RSSI_NOISE_Pos       (4U)
#define E290_RSSI_NOISE_DIS       (0UL << E290_RSSI_NOISE_Pos)          /*!< 0b 000_0_0000 -default*/
#define E290_RSSI_NOISE_EN        (1UL << E290_RSSI_NOISE_Pos)          /*!< 0b 000_0_0000 */

#define E290_REG1_UNUSED_Pos      (2U)
#define E290_REG1_UNUSED_DEFAULT  (0UL << E290_REG1_UNUSED_Pos)        /*!-default*/

#define E290_dBm_Pos              (0U)
#define E290_dBm_20               (0UL << E290_dBm_Pos)                /*!< 22dBm -default*/
#define E290_dBm_18               (1UL << E290_dBm_Pos)                /*!< 17dBm */
#define E290_dBm_14               (2UL << E290_dBm_Pos)                /*!< 13dBm */
#define E290_dBm_10               (3UL << E290_dBm_Pos)                /*!< 10dBm */

//REG3
#define E290_RSSI_BYTE_Pos        (7U)
#define E290_RSSI_BYTE_DIS        (0UL << E290_RSSI_BYTE_Pos)          /*!<  -default*/
#define E290_RSSI_BYTE_EN         (1UL << E290_RSSI_BYTE_Pos)          /*!< */

#define E290_TX_MODE_Pos          (6U)
#define E290_TX_MODE_TRANS        (0UL << E290_TX_MODE_Pos)            /*!< 透明传输-default*/
#define E290_TX_MODE_POINT        (1UL << E290_TX_MODE_Pos)            /*!< 定点传输*/

#define E290_RELAY_Pos            (5U)
#define E290_RELAY_DIS            (0UL << E290_RELAY_Pos)              /*!< 禁用中继-default*/
#define E290_RELAY_EN             (1UL << E290_RELAY_Pos)              /*!< */

#define E290_LBT_Pos              (4U)
#define E290_LBT_DIS              (0UL << E290_LBT_Pos)                /*!< 禁用LBT功能 -default*/
#define E290_LBT_EN               (1UL << E290_LBT_Pos)                /*!< */

#define E290_WOR_ROLE_Pos         (3U)
#define E290_WOR_ROLE_RX          (0UL << E290_WOR_ROLE_Pos)           /*!< WOR接收方 -default*/
#define E290_WOR_ROLE_TX          (1UL << E290_WOR_ROLE_Pos)           /*!< WOR发送方*/

#define E290_WOR_PERIOD_Pos       (0U)
#define E290_WOR_PERIOD_500MS     (0UL << E290_WOR_PERIOD_Pos)         /*!< WOR周期500ms -default*/
#define E290_WOR_PERIOD_1000MS    (1UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_1500MS    (2UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_2000MS    (3UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_2500MS    (4UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_3000MS    (5UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_3500MS    (6UL << E290_WOR_PERIOD_Pos)         /*!< */
#define E290_WOR_PERIOD_4000MS    (7UL << E290_WOR_PERIOD_Pos)         /*!< */

#endif
