#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "stm32f103xx.h"

/*
 * @def_group BUTTON_Pin (PB1 = EXTI1, Input Pull-Up, active LOW to GND)
 */
#define BUTTON_PORT             GPIOB
#define BUTTON_PIN              GPIO_PIN_1
#define BUTTON_EXTI_PORT        EXTI_portSource_GPIOB
#define BUTTON_EXTI_LINE        EXTI_lineSource_1
#define BUTTON_IRQn             EXTI1_IRQn


void    Button_Init(void);
void    GPIO_ButtonInterruptConfig(void);
uint8_t button_consume_event(void);
void    button_tick_debounce(void);

#endif /* INC_BUTTON_H_ */
