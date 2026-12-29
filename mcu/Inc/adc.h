#ifndef INC_ADC_H_
#define INC_ADC_H_

#include "stm32f103xx.h"

/*
 * @def_group ADC_CR2_Bits (RM0008 11.12.3)
 */
#define ADC_CR2_ADON            (0x1U << 0U)            /*!< A/D converter ON / wake up         */
#define ADC_CR2_CONT            (0x1U << 1U)            /*!< Continuous conversion mode         */
#define ADC_CR2_CAL             (0x1U << 2U)            /*!< A/D calibration start              */
#define ADC_CR2_RSTCAL          (0x1U << 3U)            /*!< Reset calibration                  */
#define ADC_CR2_DMA             (0x1U << 8U)            /*!< Direct memory access mode enable   */
#define ADC_CR2_EXTSEL_SWSTART  (0x7U << 17U)           /*!< SWSTART trigger for regular group  */
#define ADC_CR2_EXTTRIG         (0x1U << 20U)           /*!< External trigger conversion mode   */
#define ADC_CR2_SWSTART         (0x1U << 22U)           /*!< Start conversion of regular ch     */

/*
 * @def_group ADC_SMPR2_Bits (RM0008 11.12.5)
 */
#define ADC_SMPR2_SMP0_239_5    (0x7U << 0U)            /*!< CH0 sample time = 239.5 cycles     */

/*
 * @def_group DMA_CCR_Bits (RM0008 13.4.3)
 */
#define DMA_CCR_EN              (0x1U << 0U)            /*!< Channel enable                     */
#define DMA_CCR_CIRC            (0x1U << 5U)            /*!< Circular mode                      */
#define DMA_CCR_PSIZE_16BIT     (0x1U << 8U)            /*!< Peripheral size = 16-bit           */
#define DMA_CCR_MSIZE_16BIT     (0x1U << 10U)           /*!< Memory size = 16-bit               */


void     adc1_dma_init(void);
uint16_t adc1_get_raw(void);

#endif /* INC_ADC_H_ */
