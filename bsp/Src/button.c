#include "button.h"
#include "led.h"

void Button_Init(void)
{
	GPIO_Init_TypeDef_t buttonPin = {0};

	RCC_GPIOB_CLK_ENABLE();

	buttonPin.pinNumber = BUTTON_PIN;
	buttonPin.mode      = GPIO_MODE_INPUT_PULLUP;
	GPIO_Init(BUTTON_PORT, &buttonPin);
}

void GPIO_ButtonInterruptConfig(void)
{
	EXTI_InitTypeDef_t extiConfig = {0};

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

void EXTI1_IRQHandler(void)
{
	if (EXTI->EXTI_PR & (0x1U << BUTTON_EXTI_LINE))
	{
		EXTI->EXTI_PR = (0x1U << BUTTON_EXTI_LINE);
		LED_Toggle();
	}
}
