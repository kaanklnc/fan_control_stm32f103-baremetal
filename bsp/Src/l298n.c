#include "l298n.h"

/*
 * @brief  l298n_init , configures PB0 (PWM) and PB10/PB11 (direction) and starts TIM3 1 kHz PWM
 * @param  None
 * @retval Void
 */
void l298n_init(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOB_CLK_ENABLE();

	pin_cfg.pinNumber = L298N_ENA_PIN;
	pin_cfg.mode      = GPIO_MODE_AF_PP;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(L298N_PORT, &pin_cfg);            /*!< PB0 as TIM3_CH3 AF Push-Pull         */

	pin_cfg.pinNumber = L298N_IN1_PIN | L298N_IN2_PIN;
	pin_cfg.mode      = GPIO_MODE_OUTPUT_PP;
	pin_cfg.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(L298N_PORT, &pin_cfg);            /*!< PB10/PB11 as direction outputs       */

	tim3_pwm_init_1khz();
	l298n_stop();
}

/*
 * @brief  l298n_set_speed , drives fan forward at requested PWM duty percentage
 * @param  percent = Fan speed percentage (0 - 100)
 * @retval Void
 */
void l298n_set_speed(uint8_t percent)
{
	if (percent == 0U)
	{
		l298n_stop();
		return;
	}

	GPIO_WritePin(L298N_PORT, L298N_IN1_PIN, GPIO_Pin_Set);     /*!< IN1 = HIGH (forward) */
	GPIO_WritePin(L298N_PORT, L298N_IN2_PIN, GPIO_Pin_Reset);   /*!< IN2 = LOW            */
	tim3_pwm_set_duty(percent);
}

/*
 * @brief  l298n_stop , stops DC motor and sets PWM duty to 0%
 * @param  None
 * @retval Void
 */
void l298n_stop(void)
{
	tim3_pwm_set_duty(0U);
	GPIO_WritePin(L298N_PORT, L298N_IN1_PIN, GPIO_Pin_Reset);   /*!< IN1 = LOW            */
	GPIO_WritePin(L298N_PORT, L298N_IN2_PIN, GPIO_Pin_Reset);   /*!< IN2 = LOW            */
}
