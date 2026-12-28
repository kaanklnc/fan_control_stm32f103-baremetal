#include "led.h"

void LED_Init(void)
{
	GPIO_Init_TypeDef_t led = {0};

	RCC_GPIOC_CLK_ENABLE();

	led.pinNumber = LED_PIN;
	led.mode      = GPIO_MODE_OUTPUT_PP;
	led.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(LED_PORT, &led);

	LED_Off();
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
