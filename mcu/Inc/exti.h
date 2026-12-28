#ifndef INC_EXTI_H_
#define INC_EXTI_H_

#include "stm32f103xx.h"


/*
 *
 *  @def_group PORT_Values
 *
 */
#define EXTI_portSource_GPIOA      ( (uint8_t)(0x0) )
#define EXTI_portSource_GPIOB      ( (uint8_t)(0x1) )
#define EXTI_portSource_GPIOC      ( (uint8_t)(0x2) )
#define EXTI_portSource_GPIOD      ( (uint8_t)(0x3) )
#define EXTI_portSource_GPIOE      ( (uint8_t)(0x4) )
#define EXTI_portSource_GPIOF      ( (uint8_t)(0x5) )
#define EXTI_portSource_GPIOG      ( (uint8_t)(0x6) )

/*
 *
 *  @def_group EXTI_Line_Values
 *
 */
#define EXTI_lineSource_0          ( (uint8_t)(0x0) )
#define EXTI_lineSource_1          ( (uint8_t)(0x1) )
#define EXTI_lineSource_2          ( (uint8_t)(0x2) )
#define EXTI_lineSource_3          ( (uint8_t)(0x3) )
#define EXTI_lineSource_4          ( (uint8_t)(0x4) )
#define EXTI_lineSource_5          ( (uint8_t)(0x5) )
#define EXTI_lineSource_6          ( (uint8_t)(0x6) )
#define EXTI_lineSource_7          ( (uint8_t)(0x7) )
#define EXTI_lineSource_8          ( (uint8_t)(0x8) )
#define EXTI_lineSource_9          ( (uint8_t)(0x9) )
#define EXTI_lineSource_10         ( (uint8_t)(0xA) )
#define EXTI_lineSource_11         ( (uint8_t)(0xB) )
#define EXTI_lineSource_12         ( (uint8_t)(0xC) )
#define EXTI_lineSource_13         ( (uint8_t)(0xD) )
#define EXTI_lineSource_14         ( (uint8_t)(0xE) )
#define EXTI_lineSource_15         ( (uint8_t)(0xF) )

void EXTI_LineConfig(uint8_t portSource, uint8_t lineSource);
/*
 *
 *  @def_group EXTI_Modes
 *
 */
#define EXTI_MODE_Interrupt  (0x00U)
#define EXTI_MODE_Event      (0x04U)

/*
 *
 *  @def_group EXTI_Modes
 *
 */
#define EXTI_Trigger_Rising  (0x08U)
#define EXTI_Trigger_Falling (0x0CU)
#define EXTI_Trigger_RF      (0x10U)


typedef struct
{
   uint8_t  EXTI_LineNumber ;          /*!< EXTI lines number for valid GPIO pin @def_group EXTI_Line_Values  */
   uint8_t  TriggerSelection;
   uint8_t  EXTI_Mode;                 /*!< EXTI Mode values @def_group EXTI_Modes                            */
   Functional_State_t EXTI_LineCmd;    /*!< Mask or Unmask  the line number                                   */

}EXTI_InitTypeDef_t;

void EXTI_Init(EXTI_InitTypeDef_t *EXTI_InitStruct);




#endif /* INC_EXTI_H_ */
