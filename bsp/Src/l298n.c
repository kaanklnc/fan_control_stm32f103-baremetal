#include "l298n.h"

static uint8_t prev_duty = 0U;          /*!< Tracks stopped->running transition   */

/*
 * @brief  l298n_init , configures PA8 (TIM1_CH1 PWM) and PB10/PB11 (direction)
 * @param  None
 * @retval Void
 */
void l298n_init(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOA_CLK_ENABLE();
	RCC_GPIOB_CLK_ENABLE();

	pin_cfg.pinNumber = L298N_PWM_PIN;
	pin_cfg.mode      = GPIO_MODE_AF_PP;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(L298N_PWM_PORT, &pin_cfg);        /*!< PA8 as TIM1_CH1 AF Push-Pull         */

	pin_cfg.pinNumber = L298N_IN1_PIN | L298N_IN2_PIN;
	pin_cfg.mode      = GPIO_MODE_OUTPUT_PP;
	pin_cfg.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(L298N_DIR_PORT, &pin_cfg);        /*!< PB10/PB11 as direction outputs       */

	tim1_pwm_init();
	l298n_stop();
}

/*
 * @brief  l298n_set_speed , drives fan forward at requested PWM duty (with kick-start from 0%)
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

	GPIO_WritePin(L298N_DIR_PORT, L298N_IN1_PIN, GPIO_Pin_Set);     /*!< IN1 = HIGH (forward) */
	GPIO_WritePin(L298N_DIR_PORT, L298N_IN2_PIN, GPIO_Pin_Reset);   /*!< IN2 = LOW            */

	/* Kick-start pulse (100% for 120 ms) to overcome static friction from dead stop */
	if ((prev_duty == 0U) && (percent < 75U))
	{
		tim1_pwm_set_duty(100U);
		tim4_delay_ms(120U);
	}

	tim1_pwm_set_duty(percent);
	prev_duty = percent;
}

/*
 * @brief  l298n_stop , stops DC motor and sets PWM duty to 0%
 * @param  None
 * @retval Void
 */
void l298n_stop(void)
{
	tim1_pwm_set_duty(0U);
	prev_duty = 0U;
	GPIO_WritePin(L298N_DIR_PORT, L298N_IN1_PIN, GPIO_Pin_Reset);   /*!< IN1 = LOW            */
	GPIO_WritePin(L298N_DIR_PORT, L298N_IN2_PIN, GPIO_Pin_Reset);   /*!< IN2 = LOW            */
}
