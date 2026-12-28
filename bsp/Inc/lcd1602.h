#ifndef INC_LCD1602_H_
#define INC_LCD1602_H_

#include "stm32f103xx.h"

/*
 * @def_group LCD1602_I2C_Pins (GPIOB: PB6=I2C1_SCL, PB7=I2C1_SDA)
 */
#define LCD1602_I2C_PORT        GPIOB
#define LCD1602_SCL_PIN         GPIO_PIN_6      /*!< I2C1_SCL (5V-tolerant FT pin)      */
#define LCD1602_SDA_PIN         GPIO_PIN_7      /*!< I2C1_SDA (5V-tolerant FT pin)      */

/*
 * @def_group LCD1602_PCF8574_Addresses
 */
#define LCD1602_ADDR_PCF8574    (0x27U)         /*!< Default 7-bit address (PCF8574T)   */
#define LCD1602_ADDR_PCF8574A   (0x3FU)         /*!< Alternate 7-bit address (PCF8574AT)*/

/*
 * @def_group LCD1602_PCF8574_BitMap (P0=RS, P1=RW, P2=EN, P3=BL, P4..P7=D4..D7)
 */
#define LCD1602_BIT_RS          (0x01U)         /*!< Register Select (0: Cmd, 1: Data)  */
#define LCD1602_BIT_RW          (0x02U)         /*!< Read/Write (0: Write)              */
#define LCD1602_BIT_EN          (0x04U)         /*!< Enable strobe                      */
#define LCD1602_BIT_BL          (0x08U)         /*!< Backlight control (1: ON)          */

/*
 * @def_group LCD1602_HD44780_Commands
 */
#define LCD1602_CMD_CLEAR       (0x01U)         /*!< Clear display (needs >= 1.52 ms)   */
#define LCD1602_CMD_HOME        (0x02U)         /*!< Return cursor home                 */
#define LCD1602_CMD_ENTRY_MODE  (0x06U)         /*!< Increment cursor, no shift         */
#define LCD1602_CMD_DISP_OFF    (0x08U)         /*!< Display OFF                        */
#define LCD1602_CMD_DISP_ON     (0x0CU)         /*!< Display ON, cursor OFF, blink OFF  */
#define LCD1602_CMD_FUNC_4BIT   (0x28U)         /*!< 4-bit interface, 2 lines, 5x8 font */
#define LCD1602_CMD_SET_DDRAM   (0x80U)         /*!< Set DDRAM address base             */


uint8_t lcd1602_init(void);
void    lcd1602_clear(void);
void    lcd1602_set_cursor(uint8_t row, uint8_t col);
void    lcd1602_print(const char *str);
uint8_t lcd1602_is_ok(void);
uint8_t lcd1602_get_addr(void);

#endif /* INC_LCD1602_H_ */
