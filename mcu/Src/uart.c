#include "uart.h"

static volatile char    rx_buf[UART_RX_BUF_SIZE];       /*!< ISR-filled CLI line buffer in .bss */
static volatile uint8_t rx_idx        = 0U;
static volatile uint8_t rx_line_ready = 0U;

/*
 * @brief  usart1_get_flag_status , returns current state of the requested USART1_SR flag
 * @param  flag = Bit mask in USART1->SR (USART_SR_TXE, RXNE, TC, ORE)
 * @retval UART_FlagStatus_t = UART_FLAG_SET or UART_FLAG_RESET
 */
UART_FlagStatus_t usart1_get_flag_status(uint16_t flag)
{
	return (USART1->SR & flag) ? UART_FLAG_SET : UART_FLAG_RESET;
}

/*
 * @brief  usart1_init_115200 , initializes USART1 at 115200 8N1 with RXNEIE interrupt (APB2 = 72 MHz)
 * @param  None
 * @retval Void
 */
void usart1_init_115200(void)
{
	RCC_USART1_CLK_ENABLE();

	USART1->CR1 = 0U;                                   /*!< Disable USART1 before config       */
	USART1->CR2 = 0U;                                   /*!< 1 stop bit                         */
	USART1->CR3 = 0U;                                   /*!< No hardware flow control           */
	USART1->BRR = USART1_BRR_115200;                    /*!< 115200 baud @ 72 MHz APB2          */

	rx_idx        = 0U;
	rx_line_ready = 0U;

	USART1->CR1 = USART_CR1_UE
	            | USART_CR1_TE
	            | USART_CR1_RE
	            | USART_CR1_RXNEIE;                     /*!< Enable USART1, TX, RX, RXNE IRQ    */

	NVIC_SetPriority(USART1_IRQn, 1U);                  /*!< Higher priority than TIM2 (2)      */
	NVIC_EnableInterrupt(USART1_IRQn);
}

/*
 * @brief  usart1_send_char , transmits a single byte over USART1 with TXE timeout
 * @param  c = Character to transmit
 * @retval Void
 */
void usart1_send_char(char c)
{
	uint32_t timeout = 50000U;

	while ((usart1_get_flag_status(USART_SR_TXE) == UART_FLAG_RESET) && (timeout-- > 0U));
	USART1->DR = (uint8_t)c;
}

/*
 * @brief  usart1_send_string , transmits a null-terminated ASCII string over USART1
 * @param  str = Pointer to null-terminated string
 * @retval Void
 */
void usart1_send_string(const char *str)
{
	while (*str != '\0')
	{
		usart1_send_char(*str);
		str++;
	}
}

/*
 * @brief  usart1_send_int , formats and transmits a signed 32-bit integer over USART1
 * @param  val = Signed integer value
 * @retval Void
 */
void usart1_send_int(int32_t val)
{
	char tmp[12];
	uint8_t i = 0U;

	if (val < 0)
	{
		usart1_send_char('-');
		val = -val;
	}

	if (val == 0)
	{
		usart1_send_char('0');
		return;
	}

	while ((val > 0) && (i < sizeof(tmp)))
	{
		tmp[i++] = (char)('0' + (val % 10));
		val /= 10;
	}

	while (i > 0U)
	{
		usart1_send_char(tmp[--i]);
	}
}

/*
 * @brief  usart1_read_line , copies a completed ISR command line into caller buffer
 * @param  out_buf = Destination string buffer
 * @param  max_len = Capacity of out_buf including null terminator
 * @retval uint8_t = 1 if a new line was copied, 0 if none pending
 */
uint8_t usart1_read_line(char *out_buf, uint8_t max_len)
{
	uint8_t i = 0U;

	if ((rx_line_ready == 0U) || (max_len == 0U))
	{
		return 0U;
	}

	while ((i < (uint8_t)(max_len - 1U)) && (rx_buf[i] != '\0'))
	{
		out_buf[i] = rx_buf[i];
		i++;
	}
	out_buf[i]    = '\0';
	rx_idx        = 0U;
	rx_line_ready = 0U;

	return 1U;
}

/*
 * @brief  USART1_IRQHandler , interrupt-driven RX line accumulator (handles CR/LF, backspace, ORE)
 * @param  None
 * @retval Void
 */
void USART1_IRQHandler(void)
{
	uint32_t sr = USART1->SR;

	if ((sr & (USART_SR_RXNE | USART_SR_ORE)) != 0U)
	{
		char ch = (char)(USART1->DR & 0xFFU);           /*!< Reading SR then DR clears RXNE/ORE */

		if (rx_line_ready != 0U)
		{
			return;                                     /*!< Drop chars until main consumes line*/
		}

		if ((ch == '\r') || (ch == '\n'))
		{
			if (rx_idx > 0U)
			{
				rx_buf[rx_idx] = '\0';
				rx_line_ready  = 1U;                    /*!< Signal completed command line      */
			}
		}
		else if ((ch == '\b') || (ch == 0x7F))
		{
			if (rx_idx > 0U)
			{
				rx_idx--;                               /*!< Handle terminal backspace          */
			}
		}
		else if (rx_idx < (uint8_t)(UART_RX_BUF_SIZE - 1U))
		{
			rx_buf[rx_idx++] = ch;
		}
	}
}
