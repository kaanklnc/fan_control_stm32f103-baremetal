
#ifndef INC_SPI_H_
#define INC_SPI_H_

#include "stm32f103xx.h"


/*
 *
 * @def_group  Bidirectional data mode enable
 *
 */
#define SPI_BIDI_MODE_2LINE  ( (uint32_t)(0x00000000) )
#define SPI_BIDI_MODE_1LINE  ( (uint32_t)(0x00008000) )




/*
 *
 * @def_group SPI_BaudRates
 *
 */
#define SPI_BAUDRATE_DIV2     ( (uint32_t)(0x00000000) )
#define SPI_BAUDRATE_DIV4     ( (uint32_t)(0x00000008) )
#define SPI_BAUDRATE_DIV8     ( (uint32_t)(0x00000010) )
#define SPI_BAUDRATE_DIV16    ( (uint32_t)(0x00000018) )
#define SPI_BAUDRATE_DIV32    ( (uint32_t)(0x00000020) )
#define SPI_BAUDRATE_DIV64    ( (uint32_t)(0x00000028) )
#define SPI_BAUDRATE_DIV128   ( (uint32_t)(0x00000030) )
#define SPI_BAUDRATE_DIV256   ( (uint32_t)(0x00000038) )

/*
 *
 * @def_group SPI_CPHA Values
 *
 */
#define SPI_CPHA_FIRST        ( (uint32_t)(0x00000000) )
#define SPI_CPHA_SECOND       ( (uint32_t)(0x00000001) )

/*
 *
 * @def_group SPI_CPOL Values
 *
 */
#define SPI_CPOL_LOW         ( (uint32_t)(0x00000000) )
#define SPI_CPOL_HIGH        ( (uint32_t)(0x00000002) )

/*
 *
 * @def_group Master selection  Values
 *
 */
#define SPI_MODE_SLAVE        ( (uint32_t)(0x00000000) )
#define SPI_MODE_MASTER       ( (uint32_t)(0x00000004) )

/*
 *
 * @def_group SPI_Enable Values
 *
 */
#define SPI_DISABLE           ( (uint32_t)(0x00000000) )
#define SPI_ENABLE            ( (uint32_t)(0x00000040) )

/*
 *
 * @def_group SPI_FrameFormat Values
 *
 */
#define SPI_FRAME_MSB         ( (uint32_t)(0x00000000) )
#define SPI_FRAME_LSB         ( (uint32_t)(0x00000080) )

/*
 *
 * @def_group SPI_SSM Values
 *
 */
#define SPI_SSM_DISABLE       ( (uint32_t)(0x00000000) )
#define SPI_SSM_ENABLE        ( (uint32_t)(0x00000300) )

/*
 *
 * @def_group SPI_BusConfig Values
 *
 */
#define SPI_BUS_FULLDUPLEX    ( (uint32_t)(0x00000000) )
#define SPI_BUS_RXONLY        ( (uint32_t)(0x00000400) )
#define SPI_BUS_HALFDUPLEX_T  ( (uint32_t)(0x0000C000) )
#define SPI_BUS_HALFDUPLEX_R  ( (uint32_t)(0x00008000) )
/*
 *
 * @def_group SPI_DFF Values
 *
 */
#define SPI_DFF_8BIT          ( (uint32_t)(0x00000000) )
#define SPI_DFF_16BIT         ( (uint32_t)(0x00000800) )

/*
 * @def_group SPI_Flags (SPI_SR Bit Masks)
 */
#define SPI_RXNE_FLAG         ( (uint16_t)(0x0001U) )       /*!< Receive buffer not empty flag      */
#define SPI_TXE_FLAG          ( (uint16_t)(0x0002U) )       /*!< Transmit buffer empty flag         */
#define SPI_BUSY_FLAG         ( (uint16_t)(0x0080U) )       /*!< SPI busy flag                      */

#define SPI_SR_RXNE           SPI_RXNE_FLAG
#define SPI_SR_TXE            SPI_TXE_FLAG
#define SPI_SR_BSY            SPI_BUSY_FLAG




typedef struct {
	uint32_t bidi_mode;
	uint32_t cpha;      /*!> BaudRate values for SPI @def_group SPI_CPHA Values */
	uint32_t cpol;      /*!> BaudRate values for SPI @def_group SPI_SPI_CPOL Values */
	uint32_t baudrate;  /*!> BaudRate values for SPI @def_group SPI_BaudRates */
	uint32_t enable;
	uint32_t ssm_cmd;
	uint32_t dff_format;
	uint32_t bus_config;
	uint32_t frame_format;
    uint32_t mstr;
}SPI_InitType_Def_t;



typedef enum
{
	SPI_FLAG_RESET = 0x0U,                  /*!< SPI status flag is cleared         */
	SPI_FLAG_SET   = !SPI_FLAG_RESET        /*!< SPI status flag is set             */
} SPI_FlagStatus_t;

typedef struct {

	SPI_TypeDef_T *Instance;
	SPI_InitType_Def_t Init;
}SPI_HandleTypeDef_t;




void             spi_init(SPI_HandleTypeDef_t *spi_handle);
void             spi_config(void);
void             spi_periph_cmd(SPI_HandleTypeDef_t *spi_handle, Functional_State_t state_of_spi);
SPI_FlagStatus_t spi_get_flag_status(SPI_HandleTypeDef_t *spi_handle, uint16_t spi_flag);
void             spi_transmit_data(SPI_HandleTypeDef_t *spi_handle, uint8_t *pData, uint16_t sizeOfData);
uint8_t          spi_transfer_byte(SPI_TypeDef_T *SPIx, uint8_t tx_byte);
void             spi_wait_not_busy(SPI_TypeDef_T *SPIx);

#endif /* INC_SPI_H_ */

