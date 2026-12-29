#include "button.h"

#define BUTTON_DEBOUNCE_TICKS   (4U)            /*!< 4 x 50 ms = 200 ms post-release lockout */

static volatile uint8_t button_pending_check = 0U; /*!< Set by EXTI1 ISR; verified 50 ms later  */
static volatile uint8_t button_event_flag    = 0U; /*!< Confirmed human press event             */
static volatile uint8_t button_lockout_cnt   = 0U;

/*
 * @brief  Button_Init , configures PB1 as Input Pull-Up for tactile mode push-button
 * @param  None
 * @retval Void
 */
void Button_Init(void)
{
	GPIO_Init_TypeDef_t buttonPin = { 0 };

	RCC_GPIOB_CLK_ENABLE();

	buttonPin.pinNumber = BUTTON_PIN;
	buttonPin.mode      = GPIO_MODE_INPUT_PULLUP;
	GPIO_Init(BUTTON_PORT, &buttonPin);
}

/*
 * @brief  GPIO_ButtonInterruptConfig , maps PB1 to EXTI1 falling edge and enables NVIC IRQ
 * @param  None
 * @retval Void
 */
void GPIO_ButtonInterruptConfig(void)
{
	EXTI_InitTypeDef_t extiConfig = { 0 };

	RCC_AFIO_CLK_ENABLE();

	EXTI_LineConfig(BUTTON_EXTI_PORT, BUTTON_EXTI_LINE);

	extiConfig.EXTI_LineNumber  = BUTTON_EXTI_LINE;
	extiConfig.EXTI_Mode        = EXTI_MODE_Interrupt;
	extiConfig.TriggerSelection = EXTI_Trigger_Falling;
	extiConfig.EXTI_LineCmd     = ENABLE;
	EXTI_Init(&extiConfig);

	EXTI->EXTI_PR = (0x1U << BUTTON_EXTI_LINE);

	NVIC_SetPriority(BUTTON_IRQn, 2U);
	NVIC_EnableInterrupt(BUTTON_IRQn);
}

/*
 * @brief  button_consume_event , returns 1 once when a confirmed button press occurred
 * @param  None
 * @retval uint8_t = 1 if press pending, 0 otherwise
 */
uint8_t button_consume_event(void)
{
	if (button_event_flag != 0U)
	{
		button_event_flag = 0U;
		return 1U;
	}
	return 0U;
}

/*
 * @brief  button_tick_debounce , confirms EXTI1 trigger is a sustained LOW (filters motor EMI)
 * @param  None
 * @retval Void
 */
void button_tick_debounce(void)
{
	uint8_t is_pressed = (GPIO_ReadPin(BUTTON_PORT, BUTTON_PIN) == GPIO_Pin_Reset) ? 1U : 0U;

	if (button_pending_check != 0U)
	{
		button_pending_check = 0U;
		if ((is_pressed != 0U) && (button_lockout_cnt == 0U))
		{
			button_event_flag  = 1U;                    /*!< Confirmed real press (>= 50 ms) */
			button_lockout_cnt = BUTTON_DEBOUNCE_TICKS; /*!< Start 200 ms lockout            */
		}
	}

	if (is_pressed != 0U)
	{
		button_lockout_cnt = BUTTON_DEBOUNCE_TICKS;     /*!< Keep locked while held LOW      */
	}
	else if (button_lockout_cnt > 0U)
	{
		button_lockout_cnt--;                           /*!< Count down after release        */
	}
}

/*
 * @brief  EXTI1_IRQHandler , flags PB1 falling edge for 50 ms sustained-LOW verification
 * @param  None
 * @retval Void
 */
void EXTI1_IRQHandler(void)
{
	if (EXTI->EXTI_PR & (0x1U << BUTTON_EXTI_LINE))
	{
		EXTI->EXTI_PR = (0x1U << BUTTON_EXTI_LINE);     /*!< Clear EXTI1 pending flag        */
		if (button_lockout_cnt == 0U)
		{
			button_pending_check = 1U;                  /*!< Verify in 20 Hz task (EMI safe) */
		}
	}
}
