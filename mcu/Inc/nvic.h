#ifndef INC_NVIC_H_
#define INC_NVIC_H_

#include "stm32f103xx.h"

void NVIC_EnableInterrupt(uint8_t IRQNumber);
void NVIC_DisableInterrupt(uint8_t IRQNumber);
void NVIC_SetPriority(uint8_t IRQNumber, uint8_t priority);

#endif /* INC_NVIC_H_ */
