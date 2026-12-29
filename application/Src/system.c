#include "system.h"
#include "stm32f103xx.h"
#include "led.h"
#include "button.h"
#include "l298n.h"
#include "pot.h"
#include "bme280.h"
#include "lcd1602.h"

#define SYSTEM_DEFAULT_LIMIT_C  (27U)   /*!< Default thermal protection limit (28 C) */
#define SYSTEM_MIN_LIMIT_C      (20U)   /*!< Minimum allowed limit (20 C)            */
#define SYSTEM_MAX_LIMIT_C      (40U)   /*!< Maximum allowed limit (40 C)            */

static System_Mode_t current_mode   = SYSTEM_MODE_STANDBY;
static uint8_t       temp_limit_c   = SYSTEM_DEFAULT_LIMIT_C;
static int32_t       temp_x100      = 0;
static uint16_t      pot_mv         = 0U;
static uint8_t       current_pwm    = 0U;
static uint8_t       thermal_active = 0U;
static uint8_t       bme_ok         = 0U;
static uint8_t       lcd_ok         = 0U;
static uint32_t      tick_count     = 0U;

/*
 * @brief  system_uart_gpio_init , configures PA9 (USART1_TX) and PA10 (USART1_RX)
 * @param  None
 * @retval Void
 */
static void system_uart_gpio_init(void)
{
	GPIO_Init_TypeDef_t pin_cfg = { 0 };

	RCC_GPIOA_CLK_ENABLE();

	pin_cfg.pinNumber = GPIO_PIN_9;
	pin_cfg.mode      = GPIO_MODE_AF_PP;
	pin_cfg.speed     = GPIO_SPEED_50MHZ;
	GPIO_Init(GPIOA, &pin_cfg);                             /*!< PA9 as USART1_TX AF Push-Pull */

	pin_cfg.pinNumber = GPIO_PIN_10;
	pin_cfg.mode      = GPIO_MODE_INPUT_FLOATING;
	GPIO_Init(GPIOA, &pin_cfg);                             /*!< PA10 as USART1_RX Floating    */
}

/*
 * @brief  system_to_upper , converts ASCII string to uppercase in place
 * @param  str = Null-terminated mutable string
 * @retval Void
 */
static void system_to_upper(char *str)
{
	while (*str != '\0')
	{
		if ((*str >= 'a') && (*str <= 'z'))
		{
			*str = (char)(*str - ('a' - 'A'));
		}
		str++;
	}
}

/*
 * @brief  system_starts_with , checks whether str begins with prefix
 * @param  str    = Input string
 * @param  prefix = Expected prefix
 * @retval uint8_t = 1 if matched, 0 otherwise
 */
static uint8_t system_starts_with(const char *str, const char *prefix)
{
	while (*prefix != '\0')
	{
		if (*str != *prefix)
		{
			return 0U;
		}
		str++;
		prefix++;
	}
	return 1U;
}

/*
 * @brief  system_str_eq , compares two null-terminated strings for exact equality
 * @param  a = First string
 * @param  b = Second string
 * @retval uint8_t = 1 if equal, 0 otherwise
 */
static uint8_t system_str_eq(const char *a, const char *b)
{
	while ((*a != '\0') && (*b != '\0'))
	{
		if (*a != *b)
		{
			return 0U;
		}
		a++;
		b++;
	}
	return (*a == *b) ? 1U : 0U;
}

/*
 * @brief  system_send_status , prints full telemetry line over USART1
 * @param  None
 * @retval Void
 */
static void system_send_status(void)
{
	int32_t  t_whole = temp_x100 / 100;
	int32_t  t_tenth = ((temp_x100 < 0 ? -temp_x100 : temp_x100) % 100) / 10;
	uint16_t v_whole = pot_mv / 1000U;
	uint16_t v_frac  = (pot_mv % 1000U) / 10U;

	usart1_send_string("MODE=");
	if (thermal_active != 0U)
	{
		usart1_send_string("OVR");
	}
	else if (current_mode == SYSTEM_MODE_LOW)
	{
		usart1_send_string("LOW");
	}
	else if (current_mode == SYSTEM_MODE_HIGH)
	{
		usart1_send_string("HIGH");
	}
	else
	{
		usart1_send_string("STANDBY");
	}

	usart1_send_string(" T=");
	usart1_send_int(t_whole);
	usart1_send_char('.');
	usart1_send_int(t_tenth);
	usart1_send_string("C LMT=");
	usart1_send_int((int32_t)temp_limit_c);
	usart1_send_string(".0C POT=");
	usart1_send_int((int32_t)v_whole);
	usart1_send_char('.');
	if (v_frac < 10U)
	{
		usart1_send_char('0');
	}
	usart1_send_int((int32_t)v_frac);
	usart1_send_string("V PWM=");
	usart1_send_int((int32_t)current_pwm);
	usart1_send_string("% COMM=");
	usart1_send_string(system_is_comm_ok() ? "OK\r\n" : "ERR\r\n");
}

/*
 * @brief  system_handle_cli , parses and executes STATUS, SET <val>, MODE <m>, RESET commands
 * @param  cmd = Mutable null-terminated command string
 * @retval Void
 */
static void system_handle_cli(char *cmd)
{
	led_comm_toggle();                                      /*!< Blink PB13 LED on CLI command */
	system_to_upper(cmd);

	if (system_str_eq(cmd, "STATUS"))
	{
		system_send_status();
	}
	else if (system_str_eq(cmd, "RESET"))
	{
		system_reset_defaults();
		usart1_send_string("OK: Defaults restored\r\n");
	}
	else if (system_str_eq(cmd, "MODE STANDBY"))
	{
		system_set_mode(SYSTEM_MODE_STANDBY);
		usart1_send_string("OK: Mode = STANDBY\r\n");
	}
	else if (system_str_eq(cmd, "MODE LOW"))
	{
		system_set_mode(SYSTEM_MODE_LOW);
		usart1_send_string("OK: Mode = LOW\r\n");
	}
	else if (system_str_eq(cmd, "MODE HIGH"))
	{
		system_set_mode(SYSTEM_MODE_HIGH);
		usart1_send_string("OK: Mode = HIGH\r\n");
	}
	else if (system_starts_with(cmd, "SET "))
	{
		uint32_t val = 0U;
		uint8_t  idx = 4U;
		uint8_t  valid = 0U;

		while ((cmd[idx] >= '0') && (cmd[idx] <= '9'))
		{
			val = (val * 10U) + (uint32_t)(cmd[idx] - '0');
			idx++;
			valid = 1U;
		}

		if ((valid != 0U) && (cmd[idx] == '\0') &&
		    (val >= SYSTEM_MIN_LIMIT_C) && (val <= SYSTEM_MAX_LIMIT_C))
		{
			system_set_temp_limit((uint8_t)val);
			usart1_send_string("OK: Temp Limit = ");
			usart1_send_int((int32_t)temp_limit_c);
			usart1_send_string(".0 C\r\n");
		}
		else
		{
			usart1_send_string("ERR: Range 20..40\r\n");
		}
	}
	else
	{
		usart1_send_string("ERR: Commands: STATUS | SET <20-40> | MODE STANDBY|LOW|HIGH | RESET\r\n");
	}
}

/*
 * @brief  system_format_line0 , formats "T:XX.XC PWM:XXX%" for LCD row 0
 * @param  buf    = Destination buffer (17 bytes)
 * @param  t_x100 = Temperature in 0.01 C units
 * @param  pwm    = Active PWM duty percentage (0 - 100)
 * @retval Void
 */
static void system_format_line0(char *buf, int32_t t_x100, uint8_t pwm)
{
	int32_t whole = t_x100 / 100;
	int32_t frac  = (t_x100 < 0 ? -t_x100 : t_x100) % 100;
	uint8_t tenth = (uint8_t)(frac / 10);

	if (whole < 0)  whole = 0;
	if (whole > 99) whole = 99;

	buf[0]  = 'T';
	buf[1]  = ':';
	buf[2]  = (char)('0' + (whole / 10));
	buf[3]  = (char)('0' + (whole % 10));
	buf[4]  = '.';
	buf[5]  = (char)('0' + tenth);
	buf[6]  = 'C';
	buf[7]  = ' ';
	buf[8]  = 'P';
	buf[9]  = 'W';
	buf[10] = 'M';
	buf[11] = ':';
	buf[12] = (pwm >= 100U) ? '1' : ' ';
	buf[13] = (pwm >= 10U)  ? (char)('0' + ((pwm / 10U) % 10U)) : ' ';
	buf[14] = (char)('0' + (pwm % 10U));
	buf[15] = '%';
	buf[16] = '\0';
}

/*
 * @brief  system_format_line1 , formats "MODE:XXXX LMT:XX" for LCD row 1
 * @param  buf      = Destination buffer (17 bytes)
 * @param  mode     = Active System_Mode_t
 * @param  override = 1 if thermal protection (>= limit) is active
 * @param  limit_c  = Thermal limit in degrees Celsius
 * @retval Void
 */
static void system_format_line1(char *buf, System_Mode_t mode, uint8_t override, uint8_t limit_c)
{
	const char *m = "STBY";

	if (override != 0U)
	{
		m = "OVR!";
	}
	else if (mode == SYSTEM_MODE_LOW)
	{
		m = "LOW ";
	}
	else if (mode == SYSTEM_MODE_HIGH)
	{
		m = "HIGH";
	}

	buf[0]  = 'M';
	buf[1]  = 'O';
	buf[2]  = 'D';
	buf[3]  = 'E';
	buf[4]  = ':';
	buf[5]  = m[0];
	buf[6]  = m[1];
	buf[7]  = m[2];
	buf[8]  = m[3];
	buf[9]  = ' ';
	buf[10] = 'L';
	buf[11] = 'M';
	buf[12] = 'T';
	buf[13] = ':';
	buf[14] = (char)('0' + ((limit_c / 10U) % 10U));
	buf[15] = (char)('0' + (limit_c % 10U));
	buf[16] = '\0';
}

/*
 * @brief  system_compute_pwm , maps potentiometer percentage to active mode range with thermal override
 * @param  pot_pct = Potentiometer percentage (0 - 100)
 * @retval uint8_t = Target fan PWM duty percentage (0 - 100)
 */
static uint8_t system_compute_pwm(uint8_t pot_pct)
{
	if (bme_ok && (temp_x100 >= ((int32_t)temp_limit_c * 100)))
	{
		thermal_active = 1U;
		return 100U;                                        /*!< Thermal protection override */
	}

	thermal_active = 0U;

	switch (current_mode)
	{
		case SYSTEM_MODE_LOW:
			return (uint8_t)(15U + (((uint32_t)pot_pct * 35U) / 100U));  /*!< 15% - 50%      */
		case SYSTEM_MODE_HIGH:
			return (uint8_t)(55U + (((uint32_t)pot_pct * 45U) / 100U));  /*!< 55% - 100%     */
		case SYSTEM_MODE_STANDBY:
		default:
			return 0U;                                                   /*!< Fan stopped    */
	}
}

/*
 * @brief  System_Init , initializes clock tree, timers, GPIO/EXTI, L298N, ADC1/DMA, BME280, LCD1602, USART1
 * @param  None
 * @retval Void
 */
void System_Init(void)
{
	RCC_SystemClock_72MHz();
	tim4_init_1us();
	tim2_init_20hz();

	LED_Init();
	Button_Init();
	GPIO_ButtonInterruptConfig();
	l298n_init();
	pot_init();

	system_uart_gpio_init();
	usart1_init_115200();

	bme_ok = bme280_init();
	lcd_ok = lcd1602_init();

	if (bme_ok && lcd_ok)
	{
		led_comm_on();                                      /*!< Green comm LED ON when OK   */
	}

	usart1_send_string("\r\nSTM32F103C8T6 Thermal Fan Control Ready (72 MHz)\r\n");
}

/*
 * @brief  System_Task , non-blocking control loop driven by EXTI1, USART1 RXNEIE, and 20 Hz TIM2
 * @param  None
 * @retval Void
 */
void System_Task(void)
{
	char cmd[UART_RX_BUF_SIZE];
	char line0[17];
	char line1[17];

	if (usart1_read_line(cmd, (uint8_t)sizeof(cmd)) != 0U)
	{
		system_handle_cli(cmd);
	}

	if (button_consume_event() != 0U)
	{
		current_mode = (System_Mode_t)(((uint8_t)current_mode + 1U) % 3U);
	}

	if (tim2_tick_flag != 0U)
	{
		tim2_tick_flag = 0U;
		tick_count++;

		button_tick_debounce();

		/* Sample pot via DMA and update fan PWM at 20 Hz */
		pot_mv      = pot_read_mv();
		current_pwm = system_compute_pwm(pot_read_percent());
		l298n_set_speed(current_pwm);

		/* Refresh BME280 and LCD every 250 ms (5 ticks) */
		if ((tick_count % 5U) == 0U)
		{
			if ((tick_count % 10U) == 0U)
			{
				LED_Toggle();                               /*!< 1 Hz heartbeat on PC13      */
			}

			/* Periodic BME280 health watchdog every 2 s (40 ticks) */
			if ((tick_count % 40U) == 0U)
			{
				if (!bme_ok || !bme280_is_alive())
				{
					bme_ok = bme280_init();         /*!< Auto-recover BME280 if reset */
				}
			}

			if (bme_ok)
			{
				temp_x100 = bme280_read_temp_x100();
			}

			if (lcd_ok)
			{
				system_format_line0(line0, temp_x100, current_pwm);
				system_format_line1(line1, current_mode, thermal_active, temp_limit_c);
				lcd1602_set_cursor(0U, 0U);
				lcd1602_print(line0);
				lcd1602_set_cursor(1U, 0U);
				lcd1602_print(line1);
			}
			else if ((tick_count % 40U) == 0U)
			{
				lcd_ok = lcd1602_init();                    /*!< Retry LCD1602 every 2 s     */
			}

			if (bme_ok && lcd1602_is_ok())
			{
				led_comm_on();
			}
			else
			{
				led_comm_off();
			}
		}
	}
}

void system_set_mode(System_Mode_t mode)
{
	if (mode <= SYSTEM_MODE_HIGH)
	{
		current_mode = mode;
	}
}

void system_set_temp_limit(uint8_t limit_c)
{
	if ((limit_c >= SYSTEM_MIN_LIMIT_C) && (limit_c <= SYSTEM_MAX_LIMIT_C))
	{
		temp_limit_c = limit_c;
	}
}

void system_reset_defaults(void)
{
	current_mode = SYSTEM_MODE_STANDBY;
	temp_limit_c = SYSTEM_DEFAULT_LIMIT_C;
}

System_Mode_t system_get_mode(void)       { return current_mode; }
uint8_t       system_get_temp_limit(void) { return temp_limit_c; }
int32_t       system_get_temp_x100(void)  { return temp_x100; }
uint16_t      system_get_pot_mv(void)     { return pot_mv; }
uint8_t       system_get_pwm(void)        { return current_pwm; }
uint8_t       system_is_comm_ok(void)     { return (bme_ok && lcd1602_is_ok()) ? 1U : 0U; }
