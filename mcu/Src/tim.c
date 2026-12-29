#include "tim.h"

volatile uint8_t tim2_tick_flag = 0U;

/*
 * @brief  tim4_init_1us , configures TIM4 as a 1 us free-running counter (72 MHz / 72 = 1 MHz)
 * @param  None
 * @retval Void
 */
void tim4_init_1us(void)
{
	RCC_TIM4_CLK_ENABLE();

	TIM4->CR1 = 0U;                     /*!< Stop counter, default upcounting     */
	TIM4->PSC = 71U;                    /*!< 72 MHz / (71 + 1) = 1 MHz (1 us)     */
	TIM4->ARR = 0xFFFFU;                /*!< Free-run 0..65535 us                 */

	TIM4->EGR |= TIM_EGR_UG;            /*!< Load PSC into shadow register        */
	TIM4->SR  &= ~TIM_SR_UIF;           /*!< Clear update flag raised by UG       */
	TIM4->CNT  = 0U;

	TIM4->CR1 |= TIM_CR1_CEN;           /*!< Start TIM4                           */
}

/*
 * @brief  tim4_get_us , returns current 16-bit microsecond counter value
 * @param  None
 * @retval uint16_t = Current TIM4->CNT value in microseconds
 */
uint16_t tim4_get_us(void)
{
	return (uint16_t)TIM4->CNT;
}

/*
 * @brief  tim4_delay_us , blocking microsecond delay using TIM4->CNT (wrap-around safe)
 * @param  us = Delay duration in microseconds (0 - 65535)
 * @retval Void
 */
void tim4_delay_us(uint16_t us)
{
	uint16_t start = (uint16_t)TIM4->CNT;
	while ((uint16_t)(TIM4->CNT - start) < us)      /*!< Wrap-around safe 16-bit elapsed check */
	{
	}
}

/*
 * @brief  tim4_delay_ms , blocking millisecond delay built on tim4_delay_us
 * @param  ms = Delay duration in milliseconds
 * @retval Void
 */
void tim4_delay_ms(uint32_t ms)
{
	while (ms--)
	{
		tim4_delay_us(1000U);
	}
}

/*
 * @brief  tim2_init_20hz , configures TIM2 for 20 Hz (50 ms) periodic update interrupt
 * @param  None
 * @retval Void
 */
void tim2_init_20hz(void)
{
	RCC_TIM2_CLK_ENABLE();

	TIM2->CR1  = 0U;                    /*!< Stop counter                         */
	TIM2->PSC  = 7199U;                 /*!< 72 MHz / (7199 + 1) = 10 kHz         */
	TIM2->ARR  = 499U;                  /*!< 500 ticks @ 10 kHz = 50 ms (20 Hz)   */

	TIM2->EGR |= TIM_EGR_UG;            /*!< Load PSC and ARR                     */
	TIM2->SR  &= ~TIM_SR_UIF;           /*!< Clear pending UIF                    */
	TIM2->CNT  = 0U;

	TIM2->DIER |= TIM_DIER_UIE;         /*!< Enable update interrupt              */

	NVIC_SetPriority(TIM2_IRQn, 2U);
	NVIC_EnableInterrupt(TIM2_IRQn);

	TIM2->CR1 |= TIM_CR1_ARPE | TIM_CR1_CEN;   /*!< Enable ARR preload and start TIM2 */
}

/*
 * @brief  TIM2_IRQHandler , clears UIF flag and raises 20 Hz task flag
 * @param  None
 * @retval Void
 */
void TIM2_IRQHandler(void)
{
	if (TIM2->SR & TIM_SR_UIF)
	{
		TIM2->SR &= ~TIM_SR_UIF;        /*!< Clear UIF flag                       */
		tim2_tick_flag = 1U;
	}
}

/*
 * @brief  tim1_pwm_init , configures TIM1_CH1 (PA8) as 100 Hz PWM output (MOE enabled)
 * @param  None
 * @retval Void
 */
void tim1_pwm_init(void)
{
	RCC_TIM1_CLK_ENABLE();

	TIM1->CR1  = 0U;                    /*!< Stop counter                         */
	TIM1->PSC  = 719U;                  /*!< 72 MHz / 720 = 100 kHz               */
	TIM1->ARR  = 999U;                  /*!< 1000 ticks = 100 Hz PWM              */
	TIM1->CCR1 = 0U;                    /*!< Start at 0% duty                     */

	TIM1->CCMR1 &= ~(TIM_CCMR1_CC1S_Msk | TIM_CCMR1_OC1M_Msk);
	TIM1->CCMR1 |=  (TIM_CCMR1_OC1M_PWM1 | TIM_CCMR1_OC1PE);   /*!< CH1 PWM Mode 1 + preload */

	TIM1->CCER  &= ~TIM_CCER_CC1P;      /*!< Active high polarity                 */
	TIM1->CCER  |=  TIM_CCER_CC1E;      /*!< Enable CH1 output                    */

	TIM1->BDTR  |=  TIM_BDTR_MOE;       /*!< Main output enable (TIM1 required)   */

	TIM1->EGR   |=  TIM_EGR_UG;         /*!< Load PSC, ARR, CCR1                  */
	TIM1->SR    &= ~TIM_SR_UIF;         /*!< Clear update flag                    */
	TIM1->CNT    =  0U;

	TIM1->CR1   |=  TIM_CR1_ARPE | TIM_CR1_CEN;   /*!< Enable ARR preload and start TIM1 */
}

/*
 * @brief  tim1_pwm_set_duty , updates TIM1_CH1 PWM duty cycle
 * @param  percent = Desired duty cycle percentage (0 - 100)
 * @retval Void
 */
void tim1_pwm_set_duty(uint8_t percent)
{
	if (percent > 100U)
	{
		percent = 100U;
	}
	TIM1->CCR1 = (uint32_t)percent * 10U;
}

/*
 * @brief  tim3_pwm_init_1khz , configures TIM3_CH3 as 1 kHz PWM output (GPIO configured in BSP)
 * @param  None
 * @retval Void
 */
void tim3_pwm_init_1khz(void)
{
	RCC_TIM3_CLK_ENABLE();

	TIM3->CR1  = 0U;                    /*!< Stop counter                         */
	TIM3->PSC  = 719U;                  /*!< 72 MHz / 720 = 100 kHz               */
	TIM3->ARR  = 999U;                  /*!< 1000 ticks = 100 Hz PWM (DC motor)   */
	TIM3->CCR3 = 0U;                    /*!< Start at 0% duty                     */

	TIM3->CCMR2 &= ~(TIM_CCMR2_CC3S_Msk | TIM_CCMR2_OC3M_Msk);
	TIM3->CCMR2 |=  (TIM_CCMR2_OC3M_PWM1 | TIM_CCMR2_OC3PE);   /*!< CH3 PWM Mode 1 + preload */

	TIM3->CCER  &= ~TIM_CCER_CC3P;      /*!< Active high polarity                 */
	TIM3->CCER  |=  TIM_CCER_CC3E;      /*!< Enable CH3 output                    */

	TIM3->EGR   |=  TIM_EGR_UG;         /*!< Load PSC, ARR, CCR3                  */
	TIM3->SR    &= ~TIM_SR_UIF;         /*!< Clear update flag                    */
	TIM3->CNT    =  0U;

	TIM3->CR1   |=  TIM_CR1_ARPE | TIM_CR1_CEN;   /*!< Enable ARR preload and start TIM3 */
}

/*
 * @brief  tim3_pwm_set_duty , updates TIM3_CH3 PWM duty cycle
 * @param  percent = Desired duty cycle percentage (0 - 100)
 * @retval Void
 */
void tim3_pwm_set_duty(uint8_t percent)
{
	if (percent > 100U)
	{
		percent = 100U;
	}
	TIM3->CCR3 = (uint32_t)percent * 10U;
}
