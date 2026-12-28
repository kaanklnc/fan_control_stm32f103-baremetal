#include "system.h"
#include "stm32f103xx.h"
#include "led.h"
#include "button.h"
#include "l298n.h"

void System_Init(void)
{
	RCC_SystemClock_72MHz();
	tim4_init_1us();
	tim2_init_20hz();
	LED_Init();
	Button_Init();
	GPIO_ButtonInterruptConfig();
	l298n_init();
}
