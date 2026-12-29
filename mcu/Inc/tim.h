#ifndef INC_TIM_H_
#define INC_TIM_H_

#include "stm32f103xx.h"

/*
 * @def_group TIM_CR1_Bits (RM0008 15.4.1)
 */
#define TIM_CR1_CEN_Pos         (0U)
#define TIM_CR1_CEN             (0x1U << TIM_CR1_CEN_Pos)   /*!< Counter enable                     */

#define TIM_CR1_ARPE_Pos        (7U)
#define TIM_CR1_ARPE            (0x1U << TIM_CR1_ARPE_Pos)  /*!< Auto-reload preload enable         */

/*
 * @def_group TIM_DIER_Bits (RM0008 15.4.4)
 */
#define TIM_DIER_UIE_Pos        (0U)
#define TIM_DIER_UIE            (0x1U << TIM_DIER_UIE_Pos)  /*!< Update interrupt enable            */

/*
 * @def_group TIM_SR_Bits (RM0008 15.4.5)
 */
#define TIM_SR_UIF_Pos          (0U)
#define TIM_SR_UIF              (0x1U << TIM_SR_UIF_Pos)    /*!< Update interrupt flag              */

/*
 * @def_group TIM_EGR_Bits (RM0008 15.4.6)
 */
#define TIM_EGR_UG_Pos          (0U)
#define TIM_EGR_UG              (0x1U << TIM_EGR_UG_Pos)    /*!< Update generation                  */

/*
 * @def_group TIM_CCMR2_Bits (RM0008 15.4.8)
 */
#define TIM_CCMR2_CC3S_Msk      (0x3U << 0U)                /*!< CC3S[1:0] = 00 -> Output           */
#define TIM_CCMR2_OC3PE         (0x1U << 3U)                /*!< Output compare 3 preload enable    */
#define TIM_CCMR2_OC3M_Msk      (0x7U << 4U)                /*!< OC3M[2:0] bit mask                 */
#define TIM_CCMR2_OC3M_PWM1     (0x6U << 4U)                /*!< 110: PWM mode 1 (CNT < CCR3 HIGH)  */

/*
 * @def_group TIM_CCMR1_Bits — Channel 1 Output Compare (RM0008 14.4.7)
 */
#define TIM_CCMR1_CC1S_Msk      (0x3U << 0U)                /*!< CC1S[1:0] = 00 -> Output           */
#define TIM_CCMR1_OC1PE         (0x1U << 3U)                /*!< Output compare 1 preload enable    */
#define TIM_CCMR1_OC1M_Msk      (0x7U << 4U)                /*!< OC1M[2:0] bit mask                 */
#define TIM_CCMR1_OC1M_PWM1     (0x6U << 4U)                /*!< 110: PWM mode 1 (CNT < CCR1 HIGH)  */

/*
 * @def_group TIM_CCER_Bits (RM0008 14.4.9 / 15.4.9)
 */
#define TIM_CCER_CC1E           (0x1U << 0U)                /*!< Capture/Compare 1 output enable    */
#define TIM_CCER_CC1P           (0x1U << 1U)                /*!< Capture/Compare 1 output polarity  */
#define TIM_CCER_CC3E           (0x1U << 8U)                /*!< Capture/Compare 3 output enable    */
#define TIM_CCER_CC3P           (0x1U << 9U)                /*!< Capture/Compare 3 output polarity  */

/*
 * @def_group TIM1_BDTR_Bits (RM0008 14.4.18)
 */
#define TIM_BDTR_MOE            (0x1U << 15U)               /*!< Main output enable (TIM1 required) */


extern volatile uint8_t tim2_tick_flag;                     /*!< Set to 1 every 50 ms by TIM2 ISR   */


void     tim4_init_1us(void);
uint16_t tim4_get_us(void);
void     tim4_delay_us(uint16_t us);
void     tim4_delay_ms(uint32_t ms);

void     tim2_init_20hz(void);

void     tim1_pwm_init(void);
void     tim1_pwm_set_duty(uint8_t percent);

void     tim3_pwm_init_1khz(void);
void     tim3_pwm_set_duty(uint8_t percent);

#endif /* INC_TIM_H_ */
