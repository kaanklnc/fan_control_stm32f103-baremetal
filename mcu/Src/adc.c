#include "adc.h"

static volatile uint16_t adc1_dma_buffer = 0U;          /*!< Circular DMA target in .bss (SRAM) */

/*
 * @brief  adc1_dma_init , configures DMA1_Channel1 (Circular, 16-bit) and ADC1_IN0 continuous mode
 * @param  None
 * @retval Void
 */
void adc1_dma_init(void)
{
	uint32_t timeout = 100000U;

	/* 1. Configure DMA1 Channel 1 (ADC1 fixed hardware mapping, RM0008 Table 78) */
	RCC_DMA1_CLK_ENABLE();

	DMA1_Channel1->CCR   = 0U;                                  /*!< Disable channel before config   */
	DMA1_Channel1->CPAR  = (uint32_t)&(ADC1->DR);               /*!< Source: ADC1->DR register       */
	DMA1_Channel1->CMAR  = (uint32_t)&adc1_dma_buffer;          /*!< Destination: SRAM variable      */
	DMA1_Channel1->CNDTR = 1U;                                  /*!< 1 half-word per circular cycle  */
	DMA1_Channel1->CCR   = DMA_CCR_PSIZE_16BIT
	                     | DMA_CCR_MSIZE_16BIT
	                     | DMA_CCR_CIRC
	                     | DMA_CCR_EN;                          /*!< P->M, 16-bit, Circular, Enable  */

	/* 2. Configure ADC1 Channel 0 (ADC clock = 72 MHz / 6 = 12 MHz set in rcc.c) */
	RCC_ADC1_CLK_ENABLE();

	ADC1->CR1   = 0U;
	ADC1->CR2   = ADC_CR2_CONT
	            | ADC_CR2_DMA
	            | ADC_CR2_EXTSEL_SWSTART
	            | ADC_CR2_EXTTRIG;                              /*!< Continuous + DMA + SWSTART      */
	ADC1->SMPR2 = ADC_SMPR2_SMP0_239_5;                         /*!< CH0 sample time = 239.5 cycles  */
	ADC1->SQR1  = 0U;                                           /*!< Regular sequence length = 1     */
	ADC1->SQR3  = 0U;                                           /*!< 1st conversion = Channel 0      */

	/* 3. Power up ADC1 and execute mandatory RM0008 calibration sequence */
	ADC1->CR2 |= ADC_CR2_ADON;                                  /*!< Wake ADC1 from power-down       */
	tim4_delay_us(10U);                                         /*!< Wait t_STAB (>= 1 us)           */

	ADC1->CR2 |= ADC_CR2_RSTCAL;                                /*!< Reset calibration registers     */
	while (((ADC1->CR2 & ADC_CR2_RSTCAL) != 0U) && (timeout-- > 0U));

	timeout = 100000U;
	ADC1->CR2 |= ADC_CR2_CAL;                                   /*!< Start self-calibration          */
	while (((ADC1->CR2 & ADC_CR2_CAL) != 0U) && (timeout-- > 0U));

	/* 4. Start continuous regular conversions (DMA updates adc1_dma_buffer automatically) */
	ADC1->CR2 |= ADC_CR2_ADON | ADC_CR2_SWSTART;
}

/*
 * @brief  adc1_get_raw , returns latest 12-bit ADC1 conversion updated by DMA1_Channel1
 * @param  None
 * @retval uint16_t = 12-bit raw ADC value (0 - 4095)
 */
uint16_t adc1_get_raw(void)
{
	return (uint16_t)(adc1_dma_buffer & 0x0FFFU);
}
