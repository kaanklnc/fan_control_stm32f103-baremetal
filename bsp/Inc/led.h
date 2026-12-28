#ifndef INC_LED_H_
#define INC_LED_H_

#include "stm32f103xx.h"

#define LED_PORT        GPIOC
#define LED_PIN         GPIO_PIN_13

void LED_Init(void);
void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);

#endif /* INC_LED_H_ */
