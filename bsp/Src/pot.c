#include "pot.h"

/*
 * @brief  pot_init , configures PA0 as analog input and starts ADC1 + DMA1 circular conversion
 * @param  None
 * @retval Void
 */
void pot_init(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOA_CLK_ENABLE();

	pin_cfg.pinNumber = POT_PIN;
	pin_cfg.mode      = GPIO_MODE_INPUT_ANALOG;                 /*!< PA0 as Analog Input (CNF=00)    */
	GPIO_Init(POT_PORT, &pin_cfg);

	adc1_dma_init();
}

/*
 * @brief  pot_read_raw , returns 12-bit raw ADC sample (0 - 4095)
 * @param  None
 * @retval uint16_t = Raw ADC value
 */
uint16_t pot_read_raw(void)
{
	return adc1_get_raw();
}

/*
 * @brief  pot_read_mv , converts raw ADC value to millivolts (0 - 3300 mV)
 * @param  None
 * @retval uint16_t = Measured voltage in millivolts
 */
uint16_t pot_read_mv(void)
{
	uint32_t raw = (uint32_t)adc1_get_raw();
	return (uint16_t)((raw * POT_VREF_MV) / POT_ADC_MAX);
}

/*
 * @brief  pot_read_percent , converts raw ADC value to 0 - 100 percentage
 * @param  None
 * @retval uint8_t = Percentage (0 - 100)
 */
uint8_t pot_read_percent(void)
{
	uint32_t raw = (uint32_t)adc1_get_raw();
	return (uint8_t)((raw * 100U) / POT_ADC_MAX);
}
