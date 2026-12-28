#include "system.h"
#include "stm32f103xx.h"
#include "l298n.h"
#include "led.h"

volatile uint32_t tim2_ticks = 0U;      /*!< Total 20 Hz (50 ms) TIM2 ticks       */

int main(void)
{
	System_Init();
	l298n_set_speed(100U);              /*!< Constant 100% PWM for simple test    */

	for (;;)
	{
		if (tim2_tick_flag != 0U)
		{
			tim2_tick_flag = 0U;
			tim2_ticks++;

			if ((tim2_ticks % 10U) == 0U)
			{
				LED_Toggle();           /*!< 1 Hz heartbeat on PC13               */
			}
		}
	}
}
