#ifndef INC_POT_H_
#define INC_POT_H_

#include "stm32f103xx.h"

/*
 * @def_group POT_Pin (PA0 = ADC1_IN0)
 */
#define POT_PORT                GPIOA
#define POT_PIN                 GPIO_PIN_0      /*!< Analog input pin (ADC1_IN0)        */

#define POT_ADC_MAX             (4095U)         /*!< 12-bit ADC full-scale value        */
#define POT_VREF_MV             (3300U)         /*!< Reference voltage in millivolts    */


void     pot_init(void);
uint16_t pot_read_raw(void);
uint16_t pot_read_mv(void);
uint8_t  pot_read_percent(void);

#endif /* INC_POT_H_ */
