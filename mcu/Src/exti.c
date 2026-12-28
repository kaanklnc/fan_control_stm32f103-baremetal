#include "exti.h"

/*
 * @brief EXTI_Init  for valid GPIO port and Line Number
 * @param EXTI_InitStruct    =  User Config Structure
 * @retva Void
 *
 *
 */

void EXTI_Init(EXTI_InitTypeDef_t *EXTI_InitStruct) // Fonksiyona gönderilen  structın adresini alır.
                                                    // Pointer sayesinde yapı içerisindeki ayarlara erişebiliriz.
{

	uint32_t tempValue ;                            // EXTI register bloğunun başlangıç adresini tempValue değişkenine atar.
 	tempValue = (uint32_t)EXTI_BASE_ADDR;           // Böylece register adresleri üzerinde işlem yapabiliriz.


	EXTI->EXTI_IMR &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);  // İlgili EXTI hattının Interrupt Mask Register (IMR) bitini temizler.
	                                                                // Böylece kesmenin CPU'ya iletilmesini geçici olarak engeller.

	EXTI->EXTI_EMR &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);  // İlgili EXTI hattının Interrupt Mask Register (IMR) bitini temizler.
	                                                                // Böylece ilgili hattın event üretmesi engellenir.


	if(EXTI_InitStruct->EXTI_LineCmd != DISABLE)                    // EXTI hattının etkinleştirilip etkinleştirilmeyeceğini kontrol eder.
	{
		tempValue += EXTI_InitStruct->EXTI_Mode;                    // EXTI_Mode değerini başlangıç adresine ekler.
                                                                    // Böylece ayarlanacak register'ın adresini elde eder.


		*( (__IO uint32_t *)tempValue) |= (0x01U << EXTI_InitStruct->EXTI_LineNumber);

		EXTI->EXTI_RTSR &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);
		EXTI->EXTI_FTSR &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);

		if(EXTI_InitStruct->TriggerSelection == EXTI_Trigger_RF)    // Kullanıcının hem yükselen hem düşen kenarı seçip seçmediğini kontrol eder.
		{
			EXTI->EXTI_RTSR |=  (0x1U << EXTI_InitStruct->EXTI_LineNumber);
			EXTI->EXTI_FTSR |=  (0x1U << EXTI_InitStruct->EXTI_LineNumber);

		}
		else
		{
			tempValue = (uint32_t)EXTI_BASE_ADDR;
			tempValue += EXTI_InitStruct->TriggerSelection;
			*( (__IO uint32_t*)tempValue) |= (0x1U << EXTI_InitStruct->EXTI_LineNumber);
		}

	}
	else
	{
		tempValue = (uint32_t)EXTI_BASE_ADDR;
		tempValue += EXTI_InitStruct->EXTI_Mode;
        *( (__IO uint32_t*)tempValue) &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);

	}
}

	/*
	 * @brief exti_lineConfig , configures the port and pin for AFIO
	 * @param portSource     = Port Value A - I  @def_group PORT_Values
	 * @param lineSource     = Pin Numbers & Line Numbers @def_group EXTI_Line_Values
	 * @retval GPIO_Write_Pin
	 *
	 *
	 */
void EXTI_LineConfig(uint8_t portSource, uint8_t lineSource)
{
	uint32_t regIndex;
	uint32_t bitPos;
	uint32_t regValue;

	regIndex = (lineSource >> 2U);
	bitPos   = (lineSource & 0x03U) * 4U;

	regValue = AFIO->AFIO_EXTICR[regIndex];
	regValue &= ~(0xFU << bitPos);
	regValue |= ((uint32_t)portSource << bitPos);
	AFIO->AFIO_EXTICR[regIndex] = regValue;
}



























