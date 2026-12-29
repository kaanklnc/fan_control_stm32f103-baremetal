#ifndef INC_UART_H_
#define INC_UART_H_

#include "stm32f103xx.h"

/*
 * @def_group USART_SR_Flags (RM0008 27.6.1)
 */
#define USART_SR_ORE            (0x1U << 3U)            /*!< Overrun error flag                 */
#define USART_SR_RXNE           (0x1U << 5U)            /*!< Read data register not empty       */
#define USART_SR_TC             (0x1U << 6U)            /*!< Transmission complete              */
#define USART_SR_TXE            (0x1U << 7U)            /*!< Transmit data register empty       */

/*
 * @def_group USART_CR1_Bits (RM0008 27.6.4)
 */
#define USART_CR1_RE            (0x1U << 2U)            /*!< Receiver enable                    */
#define USART_CR1_TE            (0x1U << 3U)            /*!< Transmitter enable                 */
#define USART_CR1_RXNEIE        (0x1U << 5U)            /*!< RXNE interrupt enable              */
#define USART_CR1_UE            (0x1U << 13U)           /*!< USART enable                       */

/*
 * @def_group USART1_BaudRate (APB2 = 72 MHz -> 72000000 / (16 * 115200) = 39.0625 -> 0x0271)
 */
#define USART1_BRR_115200       (0x0271U)               /*!< Mantissa = 39 (0x27), Frac = 1     */

#define UART_RX_BUF_SIZE        (64U)                   /*!< Max CLI command line length        */

/*
 * @def_group USART_FlagStatus
 */
typedef enum
{
	UART_FLAG_RESET = 0x0U,                             /*!< Status flag cleared                */
	UART_FLAG_SET   = !UART_FLAG_RESET                  /*!< Status flag set                    */
} UART_FlagStatus_t;


void              usart1_init_115200(void);
UART_FlagStatus_t usart1_get_flag_status(uint16_t flag);
void              usart1_send_char(char c);
void              usart1_send_string(const char *str);
void              usart1_send_int(int32_t val);
uint8_t           usart1_read_line(char *out_buf, uint8_t max_len);

#endif /* INC_UART_H_ */
