
#ifndef STM32F103XX_H_
#define STM32F103XX_H_
#include  <stdint.h>
#include  <string.h>

/*
 *
 * Microprocessor Defines
 *
 */

#define   __IO volatile

#define NVIC_ISER0                ((__IO uint32_t*)(0xE000E100UL))
#define NVIC_ICER0                ((__IO uint32_t*)(0xE000E180UL))
#define NVIC_IPR0                 ((__IO uint32_t*)(0xE000E400UL))


#define SET_BIT(REG , BIT)        ((REG)   |=   (BIT))
#define CLEAR_BIT(REG , BIT)      ((REG)   &=  ~(BIT))
#define READ_BIT(REG, BIT)        ((REG)   &    (BIT))
#define UNUSED(x)                 ((void)(x))


typedef enum
{
	DISABLE = 0x0U,
	ENABLE = !DISABLE,
}Functional_State_t;

typedef enum
{

	EXTI0_IRQn            = 6,
	EXTI1_IRQn            = 7,
	EXTI2_IRQn            = 8,
	EXTI3_IRQn            = 9,
	EXTI4_IRQn            = 10,
	TIM2_IRQn             = 28,
	TIM3_IRQn             = 29,
	TIM4_IRQn             = 30,
	USART1_IRQn           = 37,
} IRQNumber_TypeDef_t;


/*
 *
 * Memory Base Address
 *
 */

#define FLASH_BASE_ADDR    (0x08000000UL)                          /*!< Flash Base Address (medium density devices)(64 KB)    */
#define SRAM_BASE_ADDR     (0x20000000UL)                          /*!< SRAM  Base Address  (20 KB)                           */

/*
 *
 * Peripheral Base Addresses
 *
 */

#define PERIPH_BASE_ADDR   (0x40000000UL)                          /*!<  Base Addresses for all peripherals    */
#define APB1_BASE_ADDR     PERIPH_BASE_ADDR                        /*!<  APB1 Bus Domain Base Addresses        */
#define APB2_BASE_ADDR     (PERIPH_BASE_ADDR + (0x00010000UL) )    /*!<  APB2 Bus Domain Base Addresses        */
#define AHB_BASE_ADDR      (PERIPH_BASE_ADDR + (0x00018000UL) )    /*!<  AHB Bus Domain Base Addresses         */

/*
 *
 * APB1 Peripherals Base Addresses
 *
 */
#define TIM2_BASE_ADDR    (APB1_BASE_ADDR + (0x00000000UL) )       /*!< TIM2 Base Addresses        */
#define TIM3_BASE_ADDR    (APB1_BASE_ADDR + (0x00000400UL) )       /*!< TIM3 Base Addresses        */
#define TIM4_BASE_ADDR    (APB1_BASE_ADDR + (0x00000800UL) )       /*!< TIM4 Base Addresses        */


#define SPI2_BASE_ADDR    (APB1_BASE_ADDR + (0x00003800UL) )       /*!< SPI2 Base Addresses        */

#define USART2_BASE_ADDR  (APB1_BASE_ADDR + (0x00004400UL) )       /*!< USART2 Base Addresses      */

#define I2C1_BASE_ADDR    (APB1_BASE_ADDR + (0x00005400UL) )       /*!< I2C1 Base Addresses        */
#define I2C2_BASE_ADDR    (APB1_BASE_ADDR + (0x00005800UL) )       /*!< I2C2 Base Addresses        */


/*
 *
 * APB2 Peripherals Base Addresses
 *
 */

#define AFIO_BASE_ADDR     (APB2_BASE_ADDR + (0x00000000UL) )      /*!< AFIO Base Addresses       */
#define EXTI_BASE_ADDR     (APB2_BASE_ADDR + (0x00000400UL) )      /*!< EXTI Base Addresses       */

#define GPIOA_BASE_ADDR    (APB2_BASE_ADDR + (0x00000800UL) )      /*!< GPIOA Base Addresses      */
#define GPIOB_BASE_ADDR    (APB2_BASE_ADDR + (0x00000C00UL) )      /*!< GPIOB Base Addresses      */
#define GPIOC_BASE_ADDR    (APB2_BASE_ADDR + (0x00001000UL) )      /*!< GPIOC Base Addresses      */
#define GPIOD_BASE_ADDR    (APB2_BASE_ADDR + (0x00001400UL) )      /*!< GPIOD Base Addresses      */

#define ADC1_BASE_ADDR     (APB2_BASE_ADDR + (0x00002400UL) )       /*!< ADC1 Base Addresses       */
#define ADC2_BASE_ADDR     (APB2_BASE_ADDR + (0x00002800UL) )       /*!< ADC2 Base Addresses       */
#define TIM1_BASE_ADDR     (APB2_BASE_ADDR + (0x00002C00UL) )       /*!< TIM1 Base Addresses       */

/*
 *
 * AHB Peripherals Base Addresses
 *
 */

#define SDIO_BASE_ADDR               ( AHB_BASE_ADDR    + (0x00000000UL) )     /*!< SDIO Base Addresses                    */
#define DMA1_BASE_ADDR               ( PERIPH_BASE_ADDR + (0x00020000UL) )     /*!< DMA1 Base Addresses                    */
#define RCC_BASE_ADDR                ( DMA1_BASE_ADDR   + (0x00001000UL) )     /*!< RCC Base Addresses                     */
#define FLASH_MEM_INTRFC_BASE_ADDR   ( DMA1_BASE_ADDR   + (0x00002000UL) )     /*!< Flash Memory Interface Base Addresses  */
#define CRC_BASE_ADDR                ( DMA1_BASE_ADDR   + (0x00003000UL) )     /*!< CRC Base Addresses                     */

#define SYSTICK_BASE_ADDR            (0xE000E010UL)                            /*!< SysTick Base Addresses                 */
#define NVIC_BASE_ADDR               (0xE000E100UL)                            /*!< NVIC Base Addresses                    */
#define SPI1_BASE_ADDR               (APB2_BASE_ADDR + (0x00003000UL) )        /*!< SPI1 Base Addresses                    */
#define USART1_BASE_ADDR             (APB2_BASE_ADDR + (0x00003800UL) )        /*!< USART1 Base Addresses                  */

/*
 *
 *  Peripheral Structure Definitions
 *
 */

typedef struct
{
	__IO uint32_t CRL;         /*!< GPIO Port configuration register low     Address  Offset = 0x000> */
	__IO uint32_t CRH;         /*!< GPIO Port configuration register high    Address Offset  = 0x004> */
	__IO uint32_t IDR;         /*!< GPIO Port input  data register           Address  Offset = 0x008> */
	__IO uint32_t ODR;         /*!< GPIO Port output data register           Address  Offset = 0x00C> */
	__IO uint32_t BSRR;        /*!< GPIO Port bit set/reset register         Address  Offset = 0x010> */
	__IO uint32_t BRR;         /*!< GPIO Port bit reset register             Address  Offset = 0x014> */
	__IO uint32_t LCKR;        /*!< GPIO Port configuration lock register    Address  Offset = 0x018> */
} GPIO_TypeDef_t;


typedef struct
{
	__IO uint32_t CR;          /*!< RCC Clock control register            Address  Offset = 0x000> */
	__IO uint32_t CFGR;        /*!< RCC Clock configuration register      Address  Offset = 0x004> */
	__IO uint32_t CIR;         /*!< RCC Clock interrupt register          Address  Offset = 0x008> */
	__IO uint32_t APB2RSTR;    /*!< APB2 peripheral reset register        Address  Offset = 0x00C> */
	__IO uint32_t APB1RSTR;    /*!< APB1 peripheral reset register        Address  Offset = 0x010> */
	__IO uint32_t AHBENR;      /*!< AHB  Peripheral Clock enable register Address  Offset = 0x014> */
	__IO uint32_t APB2ENR;     /*!< APB2 peripheral clock enable register Address  Offset = 0x018> */
	__IO uint32_t APB1ENR;     /*!< APB1 peripheral clock enable register Address  Offset = 0x01C> */
	__IO uint32_t BDCR;        /*!< Backup domain control register        Address  Offset = 0x020> */
	__IO uint32_t CSR;         /*!< Control/status register               Address  Offset = 0x024> */
	__IO uint32_t AHBRSTR;     /*!< AHB peripheral clock reset register   Address  Offset = 0x028> */
	__IO uint32_t CFGR2;       /*!< Clock configuration register2         Address  Offset = 0x02C> */
} RCC_TypeDef_t;

typedef struct
{
	__IO uint32_t AFIO_EVCR;      /*!< Event control register                         Address  Offset = 0x00 */
	__IO uint32_t AFIO_MAPR;      /*!< AF remap and debug I/O configuration register  Address  Offset = 0x04 */
	__IO uint32_t AFIO_EXTICR[4]; /*!< External interrupt configuration register      Address  Offset = 0x08 */
	__IO uint32_t RESERVED0;
	__IO uint32_t AFIO_MAPR2;     /*!< AF remap and debug I/O configuration register2 Address  Offset = 0x1C */
} AFIO_TypeDef_t;

typedef struct
{
	__IO uint32_t EXTI_IMR;       /*!< Interrupt mask   register            Address  Offset = 0x00 */
	__IO uint32_t EXTI_EMR;       /*!< Event mask       register            Address  Offset = 0x04 */
	__IO uint32_t EXTI_RTSR;      /*!< Rising trigger   selection  register Address  Offset = 0x08 */
	__IO uint32_t EXTI_FTSR;      /*!< Falling trigger  selection register  Address  Offset = 0x0C */
	__IO uint32_t EXTI_SWIER;     /*!< Software interrupt event register    Address  Offset = 0x10 */
	__IO uint32_t EXTI_PR;        /*!< Pending register register            Address  Offset = 0x14 */
}EXTI_TypeDef_t;

typedef struct
{
	__IO uint32_t CR1;            /*!< TIM control register 1                   Address  Offset = 0x00 */
	__IO uint32_t CR2;            /*!< TIM control register 2                   Address  Offset = 0x04 */
	__IO uint32_t SMCR;           /*!< TIM slave mode control register          Address  Offset = 0x08 */
	__IO uint32_t DIER;           /*!< TIM DMA/interrupt enable register        Address  Offset = 0x0C */
	__IO uint32_t SR;             /*!< TIM status register                      Address  Offset = 0x10 */
	__IO uint32_t EGR;            /*!< TIM event generation register            Address  Offset = 0x14 */
	__IO uint32_t CCMR1;          /*!< TIM capture/compare mode register 1      Address  Offset = 0x18 */
	__IO uint32_t CCMR2;          /*!< TIM capture/compare mode register 2      Address  Offset = 0x1C */
	__IO uint32_t CCER;           /*!< TIM capture/compare enable register      Address  Offset = 0x20 */
	__IO uint32_t CNT;            /*!< TIM counter register                     Address  Offset = 0x24 */
	__IO uint32_t PSC;            /*!< TIM prescaler register                   Address  Offset = 0x28 */
	__IO uint32_t ARR;            /*!< TIM auto-reload register                 Address  Offset = 0x2C */
	__IO uint32_t Reserved0;      /*!< Reserved (TIM1: RCR)                     Address  Offset = 0x30 */
	__IO uint32_t CCR1;           /*!< TIM capture/compare register 1           Address  Offset = 0x34 */
	__IO uint32_t CCR2;           /*!< TIM capture/compare register 2           Address  Offset = 0x38 */
	__IO uint32_t CCR3;           /*!< TIM capture/compare register 3           Address  Offset = 0x3C */
	__IO uint32_t CCR4;           /*!< TIM capture/compare register 4           Address  Offset = 0x40 */
	__IO uint32_t Reserved1;      /*!< Reserved (TIM1: BDTR)                    Address  Offset = 0x44 */
	__IO uint32_t DCR;            /*!< TIM DMA control register                 Address  Offset = 0x48 */
	__IO uint32_t DMAR;           /*!< TIM DMA address for full transfer        Address  Offset = 0x4C */
} TIM_TypeDef_t;

typedef struct
{
	__IO uint32_t CR1;            /*!< SPI control           register 1     Address  Offset = 0x00 */
	__IO uint32_t CR2;            /*!< SPI control           register 2     Address  Offset = 0x04 */
	__IO uint32_t SR;             /*!< SPI status            register       Address  Offset = 0x08 */
	__IO uint32_t DR;             /*!< SPI data              register       Address  Offset = 0x0C */
	__IO uint32_t CRCPR;          /*!< SPI CRC polynomial    register       Address  Offset = 0x10 */
	__IO uint32_t RXCRCR;         /*!< SPI RX CRC            register       Address  Offset = 0x14 */
	__IO uint32_t TXCRCR;         /*!< SPI TX CRC register   register       Address  Offset = 0x18 */
	__IO uint32_t I2SCFGR;        /*!< SPI_I2S configuration register       Address  Offset = 0x1C */
	__IO uint32_t I2SPR;          /*!< SPI_I2S prescaler     register       Address  Offset = 0x20 */

}SPI_TypeDef_t;

typedef struct
{
	__IO uint32_t CR1;            /*!< I2C control register 1                   Address Offset = 0x00 */
	__IO uint32_t CR2;            /*!< I2C control register 2                   Address Offset = 0x04 */
	__IO uint32_t OAR1;           /*!< I2C own address register 1               Address Offset = 0x08 */
	__IO uint32_t OAR2;           /*!< I2C own address register 2               Address Offset = 0x0C */
	__IO uint32_t DR;             /*!< I2C data register                        Address Offset = 0x10 */
	__IO uint32_t SR1;            /*!< I2C status register 1                    Address Offset = 0x14 */
	__IO uint32_t SR2;            /*!< I2C status register 2                    Address Offset = 0x18 */
	__IO uint32_t CCR;            /*!< I2C clock control register               Address Offset = 0x1C */
	__IO uint32_t TRISE;          /*!< I2C TRISE register                       Address Offset = 0x20 */
} I2C_TypeDef_t;

typedef struct
{
	__IO uint32_t SR;             /*!< ADC status register                      Address Offset = 0x00 */
	__IO uint32_t CR1;            /*!< ADC control register 1                   Address Offset = 0x04 */
	__IO uint32_t CR2;            /*!< ADC control register 2                   Address Offset = 0x08 */
	__IO uint32_t SMPR1;          /*!< ADC sample time register 1               Address Offset = 0x0C */
	__IO uint32_t SMPR2;          /*!< ADC sample time register 2               Address Offset = 0x10 */
	__IO uint32_t JOFR1;          /*!< ADC injected channel data offset 1       Address Offset = 0x14 */
	__IO uint32_t JOFR2;          /*!< ADC injected channel data offset 2       Address Offset = 0x18 */
	__IO uint32_t JOFR3;          /*!< ADC injected channel data offset 3       Address Offset = 0x1C */
	__IO uint32_t JOFR4;          /*!< ADC injected channel data offset 4       Address Offset = 0x20 */
	__IO uint32_t HTR;            /*!< ADC watchdog high threshold register     Address Offset = 0x24 */
	__IO uint32_t LTR;            /*!< ADC watchdog low threshold register      Address Offset = 0x28 */
	__IO uint32_t SQR1;           /*!< ADC regular sequence register 1          Address Offset = 0x2C */
	__IO uint32_t SQR2;           /*!< ADC regular sequence register 2          Address Offset = 0x30 */
	__IO uint32_t SQR3;           /*!< ADC regular sequence register 3          Address Offset = 0x34 */
	__IO uint32_t JSQR;           /*!< ADC injected sequence register           Address Offset = 0x38 */
	__IO uint32_t JDR1;           /*!< ADC injected data register 1             Address Offset = 0x3C */
	__IO uint32_t JDR2;           /*!< ADC injected data register 2             Address Offset = 0x40 */
	__IO uint32_t JDR3;           /*!< ADC injected data register 3             Address Offset = 0x44 */
	__IO uint32_t JDR4;           /*!< ADC injected data register 4             Address Offset = 0x48 */
	__IO uint32_t DR;             /*!< ADC regular data register                Address Offset = 0x4C */
} ADC_TypeDef_t;

typedef struct
{
	__IO uint32_t CCR;            /*!< DMA channel configuration register       Address Offset = 0x00 */
	__IO uint32_t CNDTR;          /*!< DMA channel number of data register      Address Offset = 0x04 */
	__IO uint32_t CPAR;           /*!< DMA channel peripheral address register  Address Offset = 0x08 */
	__IO uint32_t CMAR;           /*!< DMA channel memory address register      Address Offset = 0x0C */
} DMA_Channel_TypeDef_t;

typedef struct
{
	__IO uint32_t SR;             /*!< USART status register                    Address Offset = 0x00 */
	__IO uint32_t DR;             /*!< USART data register                      Address Offset = 0x04 */
	__IO uint32_t BRR;            /*!< USART baud rate register                 Address Offset = 0x08 */
	__IO uint32_t CR1;            /*!< USART control register 1                 Address Offset = 0x0C */
	__IO uint32_t CR2;            /*!< USART control register 2                 Address Offset = 0x10 */
	__IO uint32_t CR3;            /*!< USART control register 3                 Address Offset = 0x14 */
	__IO uint32_t GTPR;           /*!< USART guard time and prescaler register  Address Offset = 0x18 */
} USART_TypeDef_t;


/* Bases address definitions of ports */
#define    GPIOA      ( (GPIO_TypeDef_t *)(GPIOA_BASE_ADDR) )
#define    GPIOB      ( (GPIO_TypeDef_t *)(GPIOB_BASE_ADDR) )
#define    GPIOC      ( (GPIO_TypeDef_t *)(GPIOC_BASE_ADDR) )
#define    GPIOD      ( (GPIO_TypeDef_t *)(GPIOD_BASE_ADDR) )


#define RCC           ( (RCC_TypeDef_t *)(RCC_BASE_ADDR)   )

#define AFIO          ( (AFIO_TypeDef_t *)(AFIO_BASE_ADDR) )

#define EXTI          ( (EXTI_TypeDef_t *)(EXTI_BASE_ADDR) )
#define SPI1          ( (SPI_TypeDef_t *)(SPI1_BASE_ADDR)  )

#define TIM1          ( (TIM_TypeDef_t *)(TIM1_BASE_ADDR)  )
#define TIM2          ( (TIM_TypeDef_t *)(TIM2_BASE_ADDR)  )
#define TIM3          ( (TIM_TypeDef_t *)(TIM3_BASE_ADDR)  )
#define TIM4          ( (TIM_TypeDef_t *)(TIM4_BASE_ADDR)  )

#define I2C1          ( (I2C_TypeDef_t *)(I2C1_BASE_ADDR)  )
#define I2C2          ( (I2C_TypeDef_t *)(I2C2_BASE_ADDR)  )

#define ADC1          ( (ADC_TypeDef_t *)(ADC1_BASE_ADDR)  )
#define DMA1_Channel1 ( (DMA_Channel_TypeDef_t *)(DMA1_BASE_ADDR + 0x08UL) )
#define USART1        ( (USART_TypeDef_t *)(USART1_BASE_ADDR) )

typedef struct {
	__IO uint32_t ACR;           /*!< Flash access control register         Address  Offset = 0x000> */
}FLASH_TypeDef_t;



#define FLASH                     ((FLASH_TypeDef_t *)(FLASH_MEM_INTRFC_BASE_ADDR))

#define FLASH_ACR_LATENCY_Pos     (0U)                                     /*!< FLASH ACR register LATENCY Bit Position                   */
#define FLASH_ACR_LATENCY_Msk     (0x7UL << FLASH_ACR_LATENCY_Pos)         /*!< FLASH ACR register LATENCY Bit Mask                       */
#define FLASH_ACR_LATENCY_2WS     (0x2UL << FLASH_ACR_LATENCY_Pos)         /*!< FLASH ACR register 2 Wait States (48 < SYSCLK <= 72 MHz)  */

#define FLASH_ACR_PRFTBE_Pos      (4U)                                     /*!< FLASH ACR register PRFTBE Bit Position                    */
#define FLASH_ACR_PRFTBE_Msk      (0x1UL << FLASH_ACR_PRFTBE_Pos)          /*!< FLASH ACR register PRFTBE Bit Mask                        */
#define FLASH_ACR_PRFTBE          FLASH_ACR_PRFTBE_Msk                     /*!< FLASH ACR register Prefetch Buffer Enable Macro           */

#define RCC_CR_HSEON_Pos          (16U)                                    /*!< RCC CR register HSEON Bit Position                        */
#define RCC_CR_HSEON_Msk          (0x1UL << RCC_CR_HSEON_Pos)              /*!< RCC CR register HSEON Bit Mask                            */
#define RCC_CR_HSEON              RCC_CR_HSEON_Msk                         /*!< RCC CR register HSEON Macro                               */

#define RCC_CR_HSERDY_Pos         (17U)                                    /*!< RCC CR register HSERDY Bit Position                       */
#define RCC_CR_HSERDY_Msk         (0x1UL << RCC_CR_HSERDY_Pos)             /*!< RCC CR register HSERDY Bit Mask                           */
#define RCC_CR_HSERDY             RCC_CR_HSERDY_Msk                        /*!< RCC CR register HSERDY Macro                              */

#define RCC_CR_PLLON_Pos          (24U)                                    /*!< RCC CR register PLLON Bit Position                        */
#define RCC_CR_PLLON_Msk          (0x1UL << RCC_CR_PLLON_Pos)              /*!< RCC CR register PLLON Bit Mask                            */
#define RCC_CR_PLLON              RCC_CR_PLLON_Msk                         /*!< RCC CR register PLLON Macro                               */

#define RCC_CR_PLLRDY_Pos         (25U)                                    /*!< RCC CR register PLLRDY Bit Position                       */
#define RCC_CR_PLLRDY_Msk         (0x1UL << RCC_CR_PLLRDY_Pos)             /*!< RCC CR register PLLRDY Bit Mask                           */
#define RCC_CR_PLLRDY             RCC_CR_PLLRDY_Msk                        /*!< RCC CR register PLLRDY Macro                              */

#define RCC_CFGR_SW_Pos           (0U)                                     /*!< RCC CFGR register SW Bit Position                         */
#define RCC_CFGR_SW_Msk           (0x3UL << RCC_CFGR_SW_Pos)               /*!< RCC CFGR register SW Bit Mask                             */
#define RCC_CFGR_SW_PLL           (0x2UL << RCC_CFGR_SW_Pos)               /*!< RCC CFGR register SW PLL Selection                        */

#define RCC_CFGR_SWS_Pos          (2U)                                     /*!< RCC CFGR register SWS Bit Position                        */
#define RCC_CFGR_SWS_Msk          (0x3UL << RCC_CFGR_SWS_Pos)              /*!< RCC CFGR register SWS Bit Mask                            */
#define RCC_CFGR_SWS_PLL          (0x2UL << RCC_CFGR_SWS_Pos)              /*!< RCC CFGR register SWS PLL Status                          */

#define RCC_CFGR_HPRE_Pos         (4U)                                     /*!< RCC CFGR register HPRE Bit Position                       */
#define RCC_CFGR_HPRE_Msk         (0xFUL << RCC_CFGR_HPRE_Pos)             /*!< RCC CFGR register HPRE Bit Mask                           */

#define RCC_CFGR_PPRE1_Pos        (8U)                                     /*!< RCC CFGR register PPRE1 Bit Position                      */
#define RCC_CFGR_PPRE1_Msk        (0x7UL << RCC_CFGR_PPRE1_Pos)            /*!< RCC CFGR register PPRE1 Bit Mask                          */
#define RCC_CFGR_PPRE1_DIV2       (0x4UL << RCC_CFGR_PPRE1_Pos)            /*!< RCC CFGR register APB1 Prescaler /2 (36 MHz)              */

#define RCC_CFGR_PPRE2_Pos        (11U)                                    /*!< RCC CFGR register PPRE2 Bit Position                      */
#define RCC_CFGR_PPRE2_Msk        (0x7UL << RCC_CFGR_PPRE2_Pos)            /*!< RCC CFGR register PPRE2 Bit Mask                          */

#define RCC_CFGR_ADCPRE_Pos       (14U)                                    /*!< RCC CFGR register ADCPRE Bit Position                     */
#define RCC_CFGR_ADCPRE_Msk       (0x3UL << RCC_CFGR_ADCPRE_Pos)           /*!< RCC CFGR register ADCPRE Bit Mask                         */
#define RCC_CFGR_ADCPRE_DIV6      (0x2UL << RCC_CFGR_ADCPRE_Pos)           /*!< RCC CFGR register ADC Prescaler /6 (12 MHz)               */

#define RCC_CFGR_PLLSRC_Pos       (16U)                                    /*!< RCC CFGR register PLLSRC Bit Position                     */
#define RCC_CFGR_PLLSRC_Msk       (0x1UL << RCC_CFGR_PLLSRC_Pos)           /*!< RCC CFGR register PLLSRC Bit Mask                         */
#define RCC_CFGR_PLLSRC_HSE       RCC_CFGR_PLLSRC_Msk                      /*!< RCC CFGR register PLLSRC HSE Macro                        */

#define RCC_CFGR_PLLXTPRE_Pos     (17U)                                    /*!< RCC CFGR register PLLXTPRE Bit Position                   */
#define RCC_CFGR_PLLXTPRE_Msk     (0x1UL << RCC_CFGR_PLLXTPRE_Pos)         /*!< RCC CFGR register PLLXTPRE Bit Mask                       */
#define RCC_CFGR_PLLXTPRE         RCC_CFGR_PLLXTPRE_Msk                    /*!< RCC CFGR register PLLXTPRE Macro                          */

#define RCC_CFGR_PLLMUL_Pos       (18U)                                    /*!< RCC CFGR register PLLMUL Bit Position                     */
#define RCC_CFGR_PLLMUL_Msk       (0xFUL << RCC_CFGR_PLLMUL_Pos)           /*!< RCC CFGR register PLLMUL Bit Mask                         */
#define RCC_CFGR_PLLMUL_9         (0x7UL << RCC_CFGR_PLLMUL_Pos)           /*!< RCC CFGR register PLL Multiplier x9 (72 MHz)              */


#define RCC_APB2ENR_AFIOEN_Pos    (0U)                                     /*!< RCC APB2ENR register AFIOEN Bit Position                  */
#define RCC_APB2ENR_AFIOEN_Msk    (0x1UL << RCC_APB2ENR_AFIOEN_Pos)        /*!< RCC APB2ENR register AFIOEN Bit Mask                      */
#define RCC_APB2ENR_AFIOEN        RCC_APB2ENR_AFIOEN_Msk                   /*!< RCC APB2ENR register AFIOEN Macro                         */

#define RCC_APB2ENR_IOPAEN_Pos    (2U)                                     /*!< RCC APB2ENR register IOPAEN Bit Position                  */
#define RCC_APB2ENR_IOPAEN_Msk    (0x1UL << RCC_APB2ENR_IOPAEN_Pos)        /*!< RCC APB2ENR register IOPAEN Bit Position                  */
#define RCC_APB2ENR_IOPAEN        RCC_APB2ENR_IOPAEN_Msk                   /*!< RCC APB2ENR register IOPAEN Bit Mask                      */

#define RCC_APB2ENR_IOPBEN_Pos    (3U)                                     /*!< RCC APB2ENR register IOPBEN Bit Position                  */
#define RCC_APB2ENR_IOPBEN_Msk    (0x1UL << RCC_APB2ENR_IOPBEN_Pos)        /*!< RCC APB2ENR register IOPBEN Bit Mask                      */
#define RCC_APB2ENR_IOPBEN        RCC_APB2ENR_IOPBEN_Msk                   /*!< RCC APB2ENR register IOPBEN Bit Macro                     */

#define RCC_APB2ENR_IOPCEN_Pos    (4U)                                     /*!< RCC APB2ENR register IOPCEN Bit Position                  */
#define RCC_APB2ENR_IOPCEN_Msk    (0x1UL << RCC_APB2ENR_IOPCEN_Pos)        /*!< RCC APB2ENR register IOPCEN Bit Position                  */
#define RCC_APB2ENR_IOPCEN        RCC_APB2ENR_IOPCEN_Msk                   /*!< RCC APB2ENR register IOPCEN Bit Macro                     */


#define RCC_APB2ENR_IOPDEN_Pos    (5U)                                     /*!< RCC APB2ENR register IOPDEN Bit Position                   */
#define RCC_APB2ENR_IOPDEN_Msk    (0x1UL << RCC_APB2ENR_IOPDEN_Pos)        /*!< RCC APB2ENR register IOPDEN Bit Mask                       */
#define RCC_APB2ENR_IOPDEN        RCC_APB2ENR_IOPDEN_Msk                   /*!< RCC APB2ENR register IOPDEN Macro                          */



#define RCC_APB2ENR_SP1EN_Pos     (12U)                                    /*!< RCC APB2ENR register SP1EN Bit Position                    */
#define RCC_APB2ENR_SP1EN_Msk     (0x1UL << RCC_APB2ENR_SP1EN_Pos)         /*!< RCC APB2ENR register SP1EN Bit Mask                        */
#define RCC_APB2ENR_SPI1EN         RCC_APB2ENR_SP1EN_Msk                   /*!< RCC APB2ENR register SP1EN Bit Macro                       */

#define   SPI_CR1_SPE             (6U)


#define RCC_APB2ENR_TIM1EN_Pos    (11U)                                    /*!< RCC APB2ENR register TIM1EN Bit Position                  */
#define RCC_APB2ENR_TIM1EN_Msk    (0x1UL << RCC_APB2ENR_TIM1EN_Pos)        /*!< RCC APB2ENR register TIM1EN Bit Mask                      */
#define RCC_APB2ENR_TIM1EN        RCC_APB2ENR_TIM1EN_Msk                   /*!< RCC APB2ENR register TIM1EN Macro                         */

#define RCC_APB1ENR_TIM2EN_Pos    (0U)                                     /*!< RCC APB1ENR register TIM2EN Bit Position                  */
#define RCC_APB1ENR_TIM2EN_Msk    (0x1UL << RCC_APB1ENR_TIM2EN_Pos)        /*!< RCC APB1ENR register TIM2EN Bit Mask                      */
#define RCC_APB1ENR_TIM2EN        RCC_APB1ENR_TIM2EN_Msk                   /*!< RCC APB1ENR register TIM2EN Macro                         */

#define RCC_APB1ENR_TIM3EN_Pos    (1U)                                     /*!< RCC APB1ENR register TIM3EN Bit Position                  */
#define RCC_APB1ENR_TIM3EN_Msk    (0x1UL << RCC_APB1ENR_TIM3EN_Pos)        /*!< RCC APB1ENR register TIM3EN Bit Mask                      */
#define RCC_APB1ENR_TIM3EN        RCC_APB1ENR_TIM3EN_Msk                   /*!< RCC APB1ENR register TIM3EN Macro                         */

#define RCC_APB1ENR_TIM4EN_Pos    (2U)                                     /*!< RCC APB1ENR register TIM4EN Bit Position                  */
#define RCC_APB1ENR_TIM4EN_Msk    (0x1UL << RCC_APB1ENR_TIM4EN_Pos)        /*!< RCC APB1ENR register TIM4EN Bit Mask                      */
#define RCC_APB1ENR_TIM4EN        RCC_APB1ENR_TIM4EN_Msk                   /*!< RCC APB1ENR register TIM4EN Macro                         */

#define RCC_APB1ENR_I2C1EN_Pos    (21U)                                    /*!< RCC APB1ENR register I2C1EN Bit Position                  */
#define RCC_APB1ENR_I2C1EN_Msk    (0x1UL << RCC_APB1ENR_I2C1EN_Pos)        /*!< RCC APB1ENR register I2C1EN Bit Mask                      */
#define RCC_APB1ENR_I2C1EN        RCC_APB1ENR_I2C1EN_Msk                   /*!< RCC APB1ENR register I2C1EN Macro                         */

#define RCC_APB1ENR_I2C2EN_Pos    (22U)                                    /*!< RCC APB1ENR register I2C2EN Bit Position                  */
#define RCC_APB1ENR_I2C2EN_Msk    (0x1UL << RCC_APB1ENR_I2C2EN_Pos)        /*!< RCC APB1ENR register I2C2EN Bit Mask                      */
#define RCC_APB1ENR_I2C2EN        RCC_APB1ENR_I2C2EN_Msk                   /*!< RCC APB1ENR register I2C2EN Macro                         */

#define RCC_APB2ENR_ADC1EN_Pos    (9U)                                     /*!< RCC APB2ENR register ADC1EN Bit Position                  */
#define RCC_APB2ENR_ADC1EN_Msk    (0x1UL << RCC_APB2ENR_ADC1EN_Pos)        /*!< RCC APB2ENR register ADC1EN Bit Mask                      */
#define RCC_APB2ENR_ADC1EN        RCC_APB2ENR_ADC1EN_Msk                   /*!< RCC APB2ENR register ADC1EN Macro                         */

#define RCC_AHBENR_DMA1EN_Pos     (0U)                                     /*!< RCC AHBENR register DMA1EN Bit Position                   */
#define RCC_AHBENR_DMA1EN_Msk     (0x1UL << RCC_AHBENR_DMA1EN_Pos)         /*!< RCC AHBENR register DMA1EN Bit Mask                       */
#define RCC_AHBENR_DMA1EN         RCC_AHBENR_DMA1EN_Msk                    /*!< RCC AHBENR register DMA1EN Macro                          */

#define RCC_APB2ENR_USART1EN_Pos  (14U)                                    /*!< RCC APB2ENR register USART1EN Bit Position                */
#define RCC_APB2ENR_USART1EN_Msk  (0x1UL << RCC_APB2ENR_USART1EN_Pos)      /*!< RCC APB2ENR register USART1EN Bit Mask                    */
#define RCC_APB2ENR_USART1EN      RCC_APB2ENR_USART1EN_Msk                 /*!< RCC APB2ENR register USART1EN Macro                       */


#include "rcc.h"
#include "gpio.h"
#include "exti.h"
#include "nvic.h"
#include "spi.h"
#include "tim.h"
#include "i2c.h"
#include "adc.h"
#include "uart.h"
#endif /* STM32F103XX_H_ */
