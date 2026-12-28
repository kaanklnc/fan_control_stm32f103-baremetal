#ifndef INC_L298N_H_
#define INC_L298N_H_

#include "stm32f103xx.h"

/*
 * @def_group L298N_Pins (GPIOB: PB0=ENA/PWM, PB10=IN1, PB11=IN2)
 */
#define L298N_PORT          GPIOB
#define L298N_ENA_PIN       GPIO_PIN_0      /*!< TIM3_CH3 PWM output (ENA)            */
#define L298N_IN1_PIN       GPIO_PIN_10     /*!< Motor direction pin IN1              */
#define L298N_IN2_PIN       GPIO_PIN_11     /*!< Motor direction pin IN2              */


void l298n_init(void);
void l298n_set_speed(uint8_t percent);
void l298n_stop(void);

#endif /* INC_L298N_H_ */
