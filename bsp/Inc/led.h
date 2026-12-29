#ifndef INC_LED_H_
#define INC_LED_H_

#include "stm32f103xx.h"

/*
 * @def_group LED_Pins (PC13 = onboard heartbeat active LOW, PB13 = external comm LED active HIGH)
 */
#define LED_PORT                GPIOC
#define LED_PIN                 GPIO_PIN_13     /*!< Onboard Blue Pill LED (active LOW) */

#define LED_COMM_PORT           GPIOB
#define LED_COMM_PIN            GPIO_PIN_13     /*!< Green comm status LED (active HIGH)*/


void LED_Init(void);
void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);

void led_comm_on(void);
void led_comm_off(void);
void led_comm_toggle(void);

#endif /* INC_LED_H_ */
