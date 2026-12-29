#ifndef APPLICATION_INC_SYSTEM_H_
#define APPLICATION_INC_SYSTEM_H_

#include <stdint.h>

/*
 * @def_group System_Modes
 */
typedef enum
{
	SYSTEM_MODE_STANDBY = 0U,   /*!< Fan stopped (PWM = 0%)                 */
	SYSTEM_MODE_LOW     = 1U,   /*!< Low speed range (PWM = 30% - 65%)      */
	SYSTEM_MODE_HIGH    = 2U    /*!< High speed range (PWM = 65% - 100%)    */
} System_Mode_t;


void          System_Init(void);
void          System_Task(void);

void          system_set_mode(System_Mode_t mode);
void          system_set_temp_limit(uint8_t limit_c);
void          system_reset_defaults(void);

System_Mode_t system_get_mode(void);
uint8_t       system_get_temp_limit(void);
int32_t       system_get_temp_x100(void);
uint16_t      system_get_pot_mv(void);
uint8_t       system_get_pwm(void);
uint8_t       system_is_comm_ok(void);

#endif /* APPLICATION_INC_SYSTEM_H_ */
