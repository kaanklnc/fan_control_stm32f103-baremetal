#include "nvic.h"

/*
 * @brief NVIC_EnableInterrupt , enables the given IRQ in NVIC
 * @param IRQNumber = IRQ Number of Line
 * @retval Void
 */
void NVIC_EnableInterrupt(uint8_t IRQNumber)
{
	uint32_t tempValue = 0;
	tempValue = * ((IRQNumber >> 5U) + NVIC_ISER0);
	tempValue &= ~(0x1U << (IRQNumber & 0x1FU));
	tempValue |=  (0x1U << (IRQNumber & 0x1FU));
	*( (IRQNumber >> 5U) + NVIC_ISER0) = tempValue;
}

void NVIC_DisableInterrupt(uint8_t IRQNumber)
{
	uint32_t tempValue = 0;
	tempValue = (0x1U << (IRQNumber & 0x1FU));
	*( (IRQNumber >> 5U) + NVIC_ICER0) = tempValue;
}

void NVIC_SetPriority(uint8_t IRQNumber, uint8_t priority)
{
	uint32_t tempValue = 0;
	uint32_t shiftAmount = ((IRQNumber & 0x03U) * 8U);

	tempValue = * ((IRQNumber >> 2U) + NVIC_IPR0);
	tempValue &= ~(0xFFU << shiftAmount);
	tempValue |=  ((uint32_t)(priority & 0x0FU) << (shiftAmount + 4U));
	*( (IRQNumber >> 2U) + NVIC_IPR0) = tempValue;
}
