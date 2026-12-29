#include "bme280.h"

/* Temperature calibration parameters loaded from sensor NVM (0x88..0x8D) */
static uint16_t dig_t1 = 0U;
static int16_t  dig_t2 = 0;
static int16_t  dig_t3 = 0;

/*
 * @brief  bme280_cs_low , asserts Chip Select (PA4 = LOW) to start SPI frame
 * @param  None
 * @retval Void
 */
static void bme280_cs_low(void)
{
	GPIO_WritePin(BME280_SPI_PORT, BME280_CS_PIN, GPIO_Pin_Reset);
}

/*
 * @brief  bme280_cs_high , waits for SPI idle and deasserts Chip Select (PA4 = HIGH)
 * @param  None
 * @retval Void
 */
static void bme280_cs_high(void)
{
	spi_wait_not_busy(SPI1);
	GPIO_WritePin(BME280_SPI_PORT, BME280_CS_PIN, GPIO_Pin_Set);
}

/*
 * @brief  bme280_write_reg , writes a single register over SPI1
 * @param  reg = Register address (bit 7 automatically cleared for write)
 * @param  val = Value to write
 * @retval Void
 */
static void bme280_write_reg(uint8_t reg, uint8_t val)
{
	bme280_cs_low();
	(void)spi_transfer_byte(SPI1, (uint8_t)(reg & BME280_SPI_WRITE_MASK));
	(void)spi_transfer_byte(SPI1, val);
	bme280_cs_high();
}

/*
 * @brief  bme280_read_burst , reads consecutive registers over SPI1
 * @param  reg = Start register address (bit 7 automatically set for read)
 * @param  buf = Destination buffer
 * @param  len = Number of bytes to read
 * @retval Void
 */
static void bme280_read_burst(uint8_t reg, uint8_t *buf, uint8_t len)
{
	bme280_cs_low();
	(void)spi_transfer_byte(SPI1, (uint8_t)(reg | BME280_SPI_READ_MASK));
	for (uint8_t i = 0U; i < len; i++)
	{
		buf[i] = spi_transfer_byte(SPI1, 0x00U);    /*!< Send dummy byte to clock RX */
	}
	bme280_cs_high();
}

/*
 * @brief  bme280_read_id , reads Chip ID register (0xD0)
 * @param  None
 * @retval uint8_t = 0x60 (BME280) or 0x58 (BMP280)
 */
uint8_t bme280_read_id(void)
{
	uint8_t id = 0U;
	bme280_read_burst(BME280_REG_ID, &id, 1U);
	return id;
}

/*
 * @brief  bme280_is_alive , verifies BME280/BMP280 still responds with valid Chip ID
 * @param  None
 * @retval uint8_t = 1 if alive (0x60 or 0x58), 0 otherwise
 */
uint8_t bme280_is_alive(void)
{
	uint8_t id = bme280_read_id();
	return ((id == BME280_CHIP_ID) || (id == BMP280_CHIP_ID)) ? 1U : 0U;
}

/*
 * @brief  bme280_init , configures SPI1 pins, verifies Chip ID, soft-resets, loads calibration, starts Normal mode
 * @param  None
 * @retval uint8_t = 1 if BME280/BMP280 detected, 0 otherwise
 */
uint8_t bme280_init(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };
	uint8_t calib[6] = { 0 };
	uint8_t id = 0U;

	RCC_GPIOA_CLK_ENABLE();

	pin_cfg.pinNumber = BME280_CS_PIN;
	pin_cfg.mode      = GPIO_MODE_OUTPUT_PP;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(BME280_SPI_PORT, &pin_cfg);           /*!< PA4 as manual CS output      */
	GPIO_WritePin(BME280_SPI_PORT, BME280_CS_PIN, GPIO_Pin_Set);   /*!< CS idle HIGH */

	pin_cfg.pinNumber = BME280_SCK_PIN | BME280_MOSI_PIN;
	pin_cfg.mode      = GPIO_MODE_AF_PP;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(BME280_SPI_PORT, &pin_cfg);           /*!< PA5/PA7 as AF Push-Pull      */

	pin_cfg.pinNumber = BME280_MISO_PIN;
	pin_cfg.mode      = GPIO_MODE_INPUT_FLOATING;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(BME280_SPI_PORT, &pin_cfg);           /*!< PA6 as Input Floating        */

	spi_config();
	tim4_delay_ms(5U);                              /*!< Wait for sensor power-on     */

	id = bme280_read_id();
	if ((id != BME280_CHIP_ID) && (id != BMP280_CHIP_ID))
	{
		return 0U;                                  /*!< Sensor not found             */
	}

	/* Soft-reset sensor to guarantee clean register state */
	bme280_write_reg(BME280_REG_RESET, BME280_SOFT_RESET_CMD);
	tim4_delay_ms(5U);

	/* Read temperature calibration coefficients (little-endian) */
	bme280_read_burst(BME280_REG_CALIB_T1, calib, 6U);
	dig_t1 = (uint16_t)((uint16_t)calib[0] | ((uint16_t)calib[1] << 8U));
	dig_t2 = (int16_t)((uint16_t)calib[2]  | ((uint16_t)calib[3] << 8U));
	dig_t3 = (int16_t)((uint16_t)calib[4]  | ((uint16_t)calib[5] << 8U));

	/* Standby 125 ms (010), IIR filter coeff 4 (010), 4-wire SPI (0) */
	bme280_write_reg(BME280_REG_CONFIG, 0x48U);

	/* Temp oversampling x1 (001), Press x1 (001), Normal mode (11) */
	bme280_write_reg(BME280_REG_CTRL_MEAS, 0x27U);

	return 1U;
}

static int32_t last_valid_temp = 2500;              /*!< Fallback if sensor glitches     */

/*
 * @brief  bme280_read_temp_x100 , reads raw 20-bit temp and returns compensated temp in 0.01 C
 *         Auto-recovers sensor if raw data reads all-zero or 0x80000 (reset/sleep glitch).
 * @param  None
 * @retval int32_t = Temperature x 100 (e.g. 2450 means 24.50 C)
 */
int32_t bme280_read_temp_x100(void)
{
	uint8_t raw[3] = { 0 };
	int32_t adc_t  = 0;
	int32_t var1   = 0;
	int32_t var2   = 0;
	int32_t t_fine = 0;
	int32_t temp   = 0;

	bme280_read_burst(BME280_REG_TEMP_MSB, raw, 3U);

	adc_t = ((int32_t)raw[0] << 12U) | ((int32_t)raw[1] << 4U) | ((int32_t)raw[2] >> 4U);

	/* Detect SPI glitch or sensor reset (0x00000, 0x80000 skipped, or 0xFFFFF) */
	if ((adc_t == 0) || (adc_t == 0x80000) || (adc_t == 0xFFFFF))
	{
		(void)bme280_init();                        /*!< Re-initialize sensor registers  */
		return last_valid_temp;
	}

	/* Bosch official integer compensation formula (BME280/BMP280 Datasheet) */
	var1   = ((((adc_t >> 3) - ((int32_t)dig_t1 << 1))) * ((int32_t)dig_t2)) >> 11;
	var2   = (((((adc_t >> 4) - ((int32_t)dig_t1)) * ((adc_t >> 4) - ((int32_t)dig_t1))) >> 12) * ((int32_t)dig_t3)) >> 14;
	t_fine = var1 + var2;
	temp   = (t_fine * 5 + 128) >> 8;

	/* Sanity filter (-10.00 C .. 85.00 C) against transient SPI noise */
	if ((temp >= -1000) && (temp <= 8500))
	{
		last_valid_temp = temp;
	}

	return last_valid_temp;
}
