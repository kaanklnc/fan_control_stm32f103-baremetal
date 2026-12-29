/*
 * rcc.h
 *
 *  Created on: 18 Ara 2026
 *
 */

#ifndef INC_RCC_H_
#define INC_RCC_H_

#include "stm32f103xx.h"


/*
 *
 *
 *  RCC APB2 Peripherals Clock Control Macro Definitions
 *
 * */
#define RCC_AFIO_CLK_ENABLE()        do{ uint32_t tempValue = 0U; \
		                             SET_BIT(RCC->APB2ENR, RCC_APB2ENR_AFIOEN); \
		                             tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_AFIOEN); \
		                             UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOA_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
		                             SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPAEN); \
		                             tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPAEN); \
		                             UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOB_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
		                             SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPBEN); \
		                             tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPBEN); \
		                             UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOC_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
		                             SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPCEN); \
		                             tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPCEN); \
		                             UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOD_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
		                                SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPDEN); \
		                                tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPDEN); \
		                                UNUSED(tempValue); \
                                        }while(0)

#define RCC_AFIO_CLK_DISABLE()        CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_AFIOEN)
#define RCC_GPIOA_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPAEN)
#define RCC_GPIOB_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPBEN)
#define RCC_GPIOC_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPCEN)
#define RCC_GPIOD_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPDEN)

 #define RCC_SPI1_CLK_ENABLE()         do{  uint32_t tempValue = 0U;    \
		                             SET_BIT(RCC->APB2ENR, RCC_APB2ENR_SPI1EN);   \
		                             tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_SPI1EN);   \
		                             UNUSED(tempValue);  \
                                     }while(0)

#define RCC_SPI1EN_CLK_DISABLE()        CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_SPI1EN)

#define RCC_TIM1_CLK_ENABLE()         do{ uint32_t tempValue = 0U; \
		                              SET_BIT(RCC->APB2ENR, RCC_APB2ENR_TIM1EN); \
		                              tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_TIM1EN); \
		                              UNUSED(tempValue); \
                                      }while(0)

#define RCC_TIM1_CLK_DISABLE()        CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_TIM1EN)

/*
 *
 *  RCC APB1 Peripherals Clock Control Macro Definitions
 *
 */
#define RCC_TIM2_CLK_ENABLE()         do{ uint32_t tempValue = 0U; \
		                              SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM2EN); \
		                              tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM2EN); \
		                              UNUSED(tempValue); \
                                      }while(0)

#define RCC_TIM3_CLK_ENABLE()         do{ uint32_t tempValue = 0U; \
		                              SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN); \
		                              tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN); \
		                              UNUSED(tempValue); \
                                      }while(0)

#define RCC_TIM4_CLK_ENABLE()         do{ uint32_t tempValue = 0U; \
		                              SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM4EN); \
		                              tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM4EN); \
		                              UNUSED(tempValue); \
                                      }while(0)

#define RCC_TIM2_CLK_DISABLE()        CLEAR_BIT(RCC->APB1ENR ,  RCC_APB1ENR_TIM2EN)
#define RCC_TIM3_CLK_DISABLE()        CLEAR_BIT(RCC->APB1ENR ,  RCC_APB1ENR_TIM3EN)
#define RCC_TIM4_CLK_DISABLE()        CLEAR_BIT(RCC->APB1ENR ,  RCC_APB1ENR_TIM4EN)



#define RCC_I2C1_CLK_ENABLE()         do { uint32_t tempValue = 0U; \
                                           SET_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN); \
                                           tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN); \
                                           UNUSED(tempValue); \
                                         } while(0)

#define RCC_I2C1_CLK_DISABLE()        CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN)

#define RCC_ADC1_CLK_ENABLE()         do { uint32_t tempValue = 0U; \
                                           SET_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN); \
                                           tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN); \
                                           UNUSED(tempValue); \
                                         } while(0)

#define RCC_ADC1_CLK_DISABLE()        CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN)

#define RCC_DMA1_CLK_ENABLE()         do { uint32_t tempValue = 0U; \
                                           SET_BIT(RCC->AHBENR, RCC_AHBENR_DMA1EN); \
                                           tempValue = READ_BIT(RCC->AHBENR, RCC_AHBENR_DMA1EN); \
                                           UNUSED(tempValue); \
                                         } while(0)

#define RCC_DMA1_CLK_DISABLE()        CLEAR_BIT(RCC->AHBENR, RCC_AHBENR_DMA1EN)

#define RCC_USART1_CLK_ENABLE()       do { uint32_t tempValue = 0U; \
                                           SET_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN); \
                                           tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN); \
                                           UNUSED(tempValue); \
                                         } while(0)

#define RCC_USART1_CLK_DISABLE()      CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN)
/*
 *
 *  RCC System Clock Configuration Function Prototypes
 *
 */
void RCC_SystemClock_72MHz(void);

#endif /* INC_RCC_H_ */
