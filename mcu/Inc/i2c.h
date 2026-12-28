#ifndef INC_I2C_H_
#define INC_I2C_H_

#include "stm32f103xx.h"

/*
 * @def_group I2C_CR1_Bits (RM0008 26.6.1)
 */
#define I2C_CR1_PE_Pos          (0U)
#define I2C_CR1_PE              (0x1U << I2C_CR1_PE_Pos)        /*!< Peripheral enable                  */

#define I2C_CR1_START_Pos       (8U)
#define I2C_CR1_START           (0x1U << I2C_CR1_START_Pos)     /*!< Start generation                   */

#define I2C_CR1_STOP_Pos        (9U)
#define I2C_CR1_STOP            (0x1U << I2C_CR1_STOP_Pos)      /*!< Stop generation                    */

#define I2C_CR1_ACK_Pos         (10U)
#define I2C_CR1_ACK             (0x1U << I2C_CR1_ACK_Pos)       /*!< Acknowledge enable                 */

#define I2C_CR1_POS_Pos         (11U)
#define I2C_CR1_POS             (0x1U << I2C_CR1_POS_Pos)       /*!< Acknowledge/PEC position           */

#define I2C_CR1_SWRST_Pos       (15U)
#define I2C_CR1_SWRST           (0x1U << I2C_CR1_SWRST_Pos)     /*!< Software reset                     */

/*
 * @def_group I2C_CR2_Bits (RM0008 26.6.2)
 */
#define I2C_CR2_FREQ_Msk        (0x3FU << 0U)                   /*!< Peripheral clock frequency [5:0]   */

/*
 * @def_group I2C_SR1_Flags (RM0008 26.6.6)
 */
#define I2C_SR1_SB              (0x1U << 0U)                    /*!< Start bit (Master mode)            */
#define I2C_SR1_ADDR            (0x1U << 1U)                    /*!< Address sent (Master) / matched    */
#define I2C_SR1_BTF             (0x1U << 2U)                    /*!< Byte transfer finished             */
#define I2C_SR1_STOPF           (0x1U << 4U)                    /*!< Stop detection (Slave mode)        */
#define I2C_SR1_RXNE            (0x1U << 6U)                    /*!< Data register not empty (receivers)*/
#define I2C_SR1_TXE             (0x1U << 7U)                    /*!< Data register empty (transmitters) */
#define I2C_SR1_BERR            (0x1U << 8U)                    /*!< Bus error                          */
#define I2C_SR1_ARLO            (0x1U << 9U)                    /*!< Arbitration lost (Master mode)     */
#define I2C_SR1_AF              (0x1U << 10U)                   /*!< Acknowledge failure (NACK)         */
#define I2C_SR1_OVR             (0x1U << 11U)                   /*!< Overrun / Underrun                 */

/*
 * @def_group I2C_SR2_Flags (RM0008 26.6.7)
 */
#define I2C_SR2_MSL             (0x1U << 0U)                    /*!< Master/Slave mode (1: Master)      */
#define I2C_SR2_BUSY            (0x1U << 1U)                    /*!< Bus busy                           */
#define I2C_SR2_TRA             (0x1U << 2U)                    /*!< Transmitter/Receiver (1: Tx)       */

/*
 * @def_group I2C_CCR_Bits (RM0008 26.6.8)
 */
#define I2C_CCR_CCR_Msk         (0xFFFU << 0U)                  /*!< Clock control register [11:0]      */
#define I2C_CCR_DUTY            (0x1U << 14U)                   /*!< Fast mode duty cycle (0:2, 1:16/9) */
#define I2C_CCR_FS              (0x1U << 15U)                   /*!< Master mode selection (0:Sm, 1:Fm) */

/*
 * @def_group I2C_Config_Options
 */
#define I2C_SCL_SPEED_SM        (100000U)                       /*!< Standard Mode: 100 kHz             */
#define I2C_SCL_SPEED_FM        (400000U)                       /*!< Fast Mode: 400 kHz                 */

#define I2C_ACK_DISABLE         (0x0U)                          /*!< ACK disabled                       */
#define I2C_ACK_ENABLE          (I2C_CR1_ACK)                   /*!< ACK enabled                        */

#define I2C_FM_DUTY_2           (0x0U)                          /*!< Fast mode Tlow/Thigh = 2           */
#define I2C_FM_DUTY_16_9        (I2C_CCR_DUTY)                  /*!< Fast mode Tlow/Thigh = 16/9        */

/*
 * @def_group I2C_Enums
 */
typedef enum
{
	I2C_FLAG_RESET = 0x0U,                                      /*!< Status flag cleared                */
	I2C_FLAG_SET   = !I2C_FLAG_RESET                            /*!< Status flag set                    */
} I2C_FlagStatus_t;

typedef enum
{
	I2C_OK          = 0x0U,                                     /*!< Transfer succeeded                 */
	I2C_ERR_TIMEOUT = 0x1U,                                     /*!< Polling timeout expired            */
	I2C_ERR_NACK    = 0x2U,                                     /*!< Acknowledge failure (AF set)       */
	I2C_ERR_BUSY    = 0x3U                                      /*!< Bus locked busy                    */
} I2C_Status_t;

/*
 * @def_group I2C_Handle_Structures
 */
typedef struct
{
	uint32_t clock_speed;                                       /*!< SCL speed @def_group I2C_Config_Options */
	uint32_t ack_control;                                       /*!< ACK state @def_group I2C_Config_Options */
	uint32_t fm_duty_cycle;                                     /*!< FM duty   @def_group I2C_Config_Options */
} I2C_InitTypeDef_t;

typedef struct
{
	I2C_TypeDef_t     *Instance;                                /*!< Peripheral base address (I2C1/I2C2)     */
	I2C_InitTypeDef_t  Init;                                    /*!< User configuration parameters           */
} I2C_HandleTypeDef_t;




void             i2c_init(I2C_HandleTypeDef_t *i2c_handle);
I2C_FlagStatus_t i2c_get_flag_status(I2C_HandleTypeDef_t *i2c_handle, uint16_t i2c_flag);
I2C_Status_t     i2c_write(I2C_HandleTypeDef_t *i2c_handle, uint8_t dev_addr, const uint8_t *data, uint16_t len);
I2C_Status_t     i2c_read_byte(I2C_HandleTypeDef_t *i2c_handle, uint8_t dev_addr, uint8_t *out_byte);
void             i2c_bus_recovery(I2C_HandleTypeDef_t *i2c_handle);

#endif /* INC_I2C_H_ */
