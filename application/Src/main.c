#include "system.h"
#include "stm32f103xx.h"
#include "lcd1602.h"
#include "l298n.h"
#include "led.h"

volatile uint8_t  lcd_ok         = 0U;  /*!< 1 if PCF8574 detected via RXNE read  */
volatile uint8_t  lcd_addr_found = 0U;  /*!< Detected 7-bit address (0x27 / 0x3F) */
volatile uint32_t tim2_ticks     = 0U;  /*!< Total 20 Hz (50 ms) TIM2 ticks       */

int main(void)
{
	System_Init();
	l298n_set_speed(50U);               /*!< Medium fan speed (50% PWM)           */

	lcd_ok         = lcd1602_init();
	lcd_addr_found = lcd1602_get_addr();

	if (lcd_ok)
	{
		lcd1602_set_cursor(0U, 0U);
		lcd1602_print("STM32F103 I2C OK");
		lcd1602_set_cursor(1U, 0U);
		lcd1602_print("LCD1602 READY!");
	}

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
