#include "led.h"

/*
 * @brief  LED_Init , configures PC13 (onboard heartbeat) and PB13 (external green comm LED)
 * @param  None
 * @retval Void
 */
void LED_Init(void)
{
	GPIO_Init_TypeDef_t led = { 0 };

	RCC_GPIOC_CLK_ENABLE();
	RCC_GPIOB_CLK_ENABLE();

	led.pinNumber = LED_PIN;
	led.mode      = GPIO_MODE_OUTPUT_PP;
	led.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(LED_PORT, &led);                  /*!< PC13 as Output Push-Pull           */

	led.pinNumber = LED_COMM_PIN;
	led.mode      = GPIO_MODE_OUTPUT_PP;
	led.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(LED_COMM_PORT, &led);             /*!< PB13 as Output Push-Pull           */

	LED_Off();
	led_comm_off();
}

void LED_On(void)
{
	GPIO_WritePin(LED_PORT, LED_PIN, GPIO_Pin_Reset);
}

void LED_Off(void)
{
	GPIO_WritePin(LED_PORT, LED_PIN, GPIO_Pin_Set);
}

void LED_Toggle(void)
{
	GPIO_TogglePin(LED_PORT, LED_PIN);
}

/*
 * @brief  led_comm_on , turns ON external green communication status LED (PB13 = HIGH)
 * @param  None
 * @retval Void
 */
void led_comm_on(void)
{
	GPIO_WritePin(LED_COMM_PORT, LED_COMM_PIN, GPIO_Pin_Set);
}

/*
 * @brief  led_comm_off , turns OFF external green communication status LED (PB13 = LOW)
 * @param  None
 * @retval Void
 */
void led_comm_off(void)
{
	GPIO_WritePin(LED_COMM_PORT, LED_COMM_PIN, GPIO_Pin_Reset);
}

/*
 * @brief  led_comm_toggle , toggles external green communication status LED (PB13)
 * @param  None
 * @retval Void
 */
void led_comm_toggle(void)
{
	GPIO_TogglePin(LED_COMM_PORT, LED_COMM_PIN);
}
