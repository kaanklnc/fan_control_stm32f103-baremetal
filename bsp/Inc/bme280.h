#ifndef INC_BME280_H_
#define INC_BME280_H_

#include "stm32f103xx.h"

/*
 * @def_group BME280_SPI1_Pins (GPIOA: PA4=CSB, PA5=SCK, PA6=MISO, PA7=MOSI)
 */
#define BME280_SPI_PORT         GPIOA
#define BME280_CS_PIN           GPIO_PIN_4      /*!< Chip Select (active LOW)           */
#define BME280_SCK_PIN          GPIO_PIN_5      /*!< SPI1_SCK                           */
#define BME280_MISO_PIN         GPIO_PIN_6      /*!< SPI1_MISO                          */
#define BME280_MOSI_PIN         GPIO_PIN_7      /*!< SPI1_MOSI                          */

/*
 * @def_group BME280_Registers (Bosch BME280/BMP280 Datasheet)
 */
#define BME280_REG_CALIB_T1     (0x88U)         /*!< Temperature calib base (0x88..0x8D)*/
#define BME280_REG_ID           (0xD0U)         /*!< Chip ID register                   */
#define BME280_REG_RESET        (0xE0U)         /*!< Soft reset register (write 0xB6)   */
#define BME280_REG_CTRL_MEAS    (0xF4U)         /*!< Temp/Press oversampling & mode     */
#define BME280_REG_CONFIG       (0xF5U)         /*!< Standby time & IIR filter          */
#define BME280_REG_TEMP_MSB     (0xFAU)         /*!< Raw temp base (0xFA..0xFC)         */

/*
 * @def_group BME280_Constants
 */
#define BME280_CHIP_ID          (0x60U)         /*!< BME280 Chip ID                     */
#define BMP280_CHIP_ID          (0x58U)         /*!< BMP280 Chip ID                     */
#define BME280_SOFT_RESET_CMD   (0xB6U)         /*!< Power-on reset command             */
#define BME280_SPI_READ_MASK    (0x80U)         /*!< Bit 7 = 1 for SPI read             */
#define BME280_SPI_WRITE_MASK   (0x7FU)         /*!< Bit 7 = 0 for SPI write            */


uint8_t bme280_init(void);
uint8_t bme280_read_id(void);
uint8_t bme280_is_alive(void);
int32_t bme280_read_temp_x100(void);

#endif /* INC_BME280_H_ */
