#include "lcd1602.h"

static I2C_HandleTypeDef_t hi2c1 = { 0 };
static uint8_t lcd_addr   = LCD1602_ADDR_PCF8574;
static uint8_t lcd_comm_ok = 0U;

/*
 * @brief  lcd1602_gpio_init_af , configures PB6/PB7 as Alternate Function Open-Drain for I2C1
 * @param  None
 * @retval Void
 */
static void lcd1602_gpio_init_af(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOB_CLK_ENABLE();

	pin_cfg.pinNumber = LCD1602_SCL_PIN | LCD1602_SDA_PIN;
	pin_cfg.mode      = GPIO_MODE_AF_OD;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(LCD1602_I2C_PORT, &pin_cfg);          /*!< PB6/PB7 as AF Open-Drain          */
}

/*
 * @brief  lcd1602_i2c_recover , clocks SCL 9 times in GPIO mode to release a stuck SDA slave
 * @param  None
 * @retval Void
 */
static void lcd1602_i2c_recover(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOB_CLK_ENABLE();

	pin_cfg.pinNumber = LCD1602_SCL_PIN | LCD1602_SDA_PIN;
	pin_cfg.mode      = GPIO_MODE_OUTPUT_OD;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(LCD1602_I2C_PORT, &pin_cfg);          /*!< Switch PB6/PB7 to GPIO Open-Drain */

	GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SDA_PIN, GPIO_Pin_Set);
	for (uint8_t i = 0U; i < 9U; i++)
	{
		GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SCL_PIN, GPIO_Pin_Reset);
		tim4_delay_us(5U);
		GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SCL_PIN, GPIO_Pin_Set);
		tim4_delay_us(5U);
	}

	/* Generate manual STOP condition (SCL=HIGH, SDA: LOW -> HIGH) */
	GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SDA_PIN, GPIO_Pin_Reset);
	tim4_delay_us(5U);
	GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SCL_PIN, GPIO_Pin_Set);
	tim4_delay_us(5U);
	GPIO_WritePin(LCD1602_I2C_PORT, LCD1602_SDA_PIN, GPIO_Pin_Set);
	tim4_delay_us(5U);

	lcd1602_gpio_init_af();                         /*!< Restore AF Open-Drain             */
	i2c_bus_recovery(&hi2c1);                       /*!< SWRST and re-init I2C1            */
}

/*
 * @brief  lcd1602_write_nibble , sends 4-bit nibble with EN pulse over PCF8574
 * @param  nibble = Upper 4 bits (D7..D4) already positioned in bits [7:4]
 * @param  rs_bit = 0 for command, LCD1602_BIT_RS for data
 * @retval Void
 */
static void lcd1602_write_nibble(uint8_t nibble, uint8_t rs_bit)
{
	uint8_t base = (uint8_t)((nibble & 0xF0U) | LCD1602_BIT_BL | rs_bit);
	uint8_t seq[2];

	seq[0] = (uint8_t)(base | LCD1602_BIT_EN);      /*!< EN = 1 (latch setup)              */
	seq[1] = (uint8_t)(base & ~LCD1602_BIT_EN);     /*!< EN = 0 (falling edge latches data)*/

	if (i2c_write(&hi2c1, lcd_addr, seq, 2U) != I2C_OK)
	{
		lcd_comm_ok = 0U;
		lcd1602_i2c_recover();                      /*!< Recover bus on timeout/NACK       */
	}
	else
	{
		lcd_comm_ok = 1U;
	}
	tim4_delay_us(50U);                             /*!< HD44780 command execution time    */
}

/*
 * @brief  lcd1602_send_byte , sends full 8-bit command or character as two 4-bit nibbles
 * @param  val    = Byte to transmit
 * @param  rs_bit = 0 for command, LCD1602_BIT_RS for character data
 * @retval Void
 */
static void lcd1602_send_byte(uint8_t val, uint8_t rs_bit)
{
	lcd1602_write_nibble((uint8_t)(val & 0xF0U), rs_bit);         /*!< High nibble first */
	lcd1602_write_nibble((uint8_t)((val << 4U) & 0xF0U), rs_bit); /*!< Low nibble second */
}

/*
 * @brief  lcd1602_init , initializes I2C1, probes PCF8574 via RXNE read, runs 4-bit HD44780 init
 * @param  None
 * @retval uint8_t = 1 if LCD1602 detected and initialized, 0 otherwise
 */
uint8_t lcd1602_init(void)
{
	uint8_t port_val = 0U;

	hi2c1.Instance           = I2C1;
	hi2c1.Init.clock_speed   = I2C_SCL_SPEED_SM;    /*!< 100 kHz Standard Mode             */
	hi2c1.Init.ack_control   = I2C_ACK_ENABLE;
	hi2c1.Init.fm_duty_cycle = I2C_FM_DUTY_2;

	lcd1602_gpio_init_af();
	i2c_init(&hi2c1);

	tim4_delay_ms(50U);                             /*!< Wait >= 40 ms after LCD power-on  */

	/* Probe 0x27 then 0x3F using 1-byte read (verifies I2C RXNE path) */
	if (i2c_read_byte(&hi2c1, LCD1602_ADDR_PCF8574, &port_val) == I2C_OK)
	{
		lcd_addr = LCD1602_ADDR_PCF8574;
	}
	else if (i2c_read_byte(&hi2c1, LCD1602_ADDR_PCF8574A, &port_val) == I2C_OK)
	{
		lcd_addr = LCD1602_ADDR_PCF8574A;
	}
	else
	{
		lcd_comm_ok = 0U;
		return 0U;                                  /*!< LCD not found on I2C1             */
	}

	lcd_comm_ok = 1U;

	/* HD44780 4-bit reset sequence (datasheet Fig. 24) */
	lcd1602_write_nibble(0x30U, 0U);
	tim4_delay_ms(5U);
	lcd1602_write_nibble(0x30U, 0U);
	tim4_delay_us(150U);
	lcd1602_write_nibble(0x30U, 0U);
	lcd1602_write_nibble(0x20U, 0U);                /*!< Switch to 4-bit interface         */

	lcd1602_send_byte(LCD1602_CMD_FUNC_4BIT, 0U);   /*!< 4-bit, 2 lines, 5x8 font          */
	lcd1602_send_byte(LCD1602_CMD_DISP_OFF, 0U);    /*!< Display OFF                       */
	lcd1602_clear();                                /*!< Clear display                     */
	lcd1602_send_byte(LCD1602_CMD_ENTRY_MODE, 0U);  /*!< Cursor increment, no shift        */
	lcd1602_send_byte(LCD1602_CMD_DISP_ON, 0U);     /*!< Display ON, cursor OFF            */

	return lcd_comm_ok;
}

/*
 * @brief  lcd1602_clear , clears display and returns cursor to (0, 0)
 * @param  None
 * @retval Void
 */
void lcd1602_clear(void)
{
	lcd1602_send_byte(LCD1602_CMD_CLEAR, 0U);
	tim4_delay_ms(2U);                              /*!< Clear command requires >= 1.52 ms */
}

/*
 * @brief  lcd1602_set_cursor , moves HD44780 DDRAM cursor to specified row and column
 * @param  row = Display row (0 or 1)
 * @param  col = Display column (0 - 15)
 * @retval Void
 */
void lcd1602_set_cursor(uint8_t row, uint8_t col)
{
	uint8_t addr = (row == 0U) ? (0x00U + col) : (0x40U + col);
	lcd1602_send_byte((uint8_t)(LCD1602_CMD_SET_DDRAM | addr), 0U);
}

/*
 * @brief  lcd1602_print , writes a null-terminated ASCII string starting at current cursor
 * @param  str = Pointer to null-terminated string
 * @retval Void
 */
void lcd1602_print(const char *str)
{
	while (*str != '\0')
	{
		lcd1602_send_byte((uint8_t)(*str), LCD1602_BIT_RS);
		str++;
	}
}

/*
 * @brief  lcd1602_is_ok , returns current I2C communication status with LCD1602
 * @param  None
 * @retval uint8_t = 1 if healthy, 0 if last transfer failed
 */
uint8_t lcd1602_is_ok(void)
{
	return lcd_comm_ok;
}

/*
 * @brief  lcd1602_get_addr , returns detected 7-bit PCF8574 I2C address
 * @param  None
 * @retval uint8_t = 0x27 or 0x3F
 */
uint8_t lcd1602_get_addr(void)
{
	return lcd_addr;
}
