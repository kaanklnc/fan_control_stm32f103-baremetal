#ifndef INC_L298N_H_
#define INC_L298N_H_

#include "stm32f103xx.h"

/*
 * @def_group L298N_Pins (PA8=TIM1_CH1 PWM, PB10=IN1/IN3, PB11=IN2/IN4)
 */
#define L298N_PWM_PORT      GPIOA
#define L298N_PWM_PIN       GPIO_PIN_8      /*!< TIM1_CH1 PWM output (PA8)            */

#define L298N_DIR_PORT      GPIOB
#define L298N_IN1_PIN       GPIO_PIN_10     /*!< Motor direction pin IN1/IN3          */
#define L298N_IN2_PIN       GPIO_PIN_11     /*!< Motor direction pin IN2/IN4          */


void l298n_init(void);
void l298n_set_speed(uint8_t percent);
void l298n_stop(void);

#endif /* INC_L298N_H_ */
