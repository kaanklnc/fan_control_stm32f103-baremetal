#include "spi.h"
/*
 * @brief spi_init , initialize  spi registers
 * @param spi_handle = Handling  init registers
 * @retval Void
 */
void spi_init(SPI_HandleTypeDef_t *spi_handle)
{
	uint32_t tempValue = 0U;

	tempValue |= (spi_handle->Init.bidi_mode)
	        		  |  (spi_handle->Init.dff_format)
					  |  (spi_handle->Init.bus_config)
					  |  (spi_handle->Init.ssm_cmd)
					  |  (spi_handle->Init.frame_format)
					  |  (spi_handle->Init.baudrate)
					  |  (spi_handle->Init.mstr)
					  |  (spi_handle->Init.cpol)
					  |  (spi_handle->Init.cpha)
					  |  (spi_handle->Init.enable);

	spi_handle->Instance->CR1 = tempValue;
}
/*
 * @brief spi_config , configures spi registers
 * @retval Void
 */
void spi_config(void)
{
	RCC_SPI1_CLK_ENABLE();
	SPI_HandleTypeDef_t spi_handle_structure = { 0 };

	spi_handle_structure.Instance          = SPI1;
	spi_handle_structure.Init.mstr         = SPI_MODE_MASTER;
	spi_handle_structure.Init.baudrate     = SPI_BAUDRATE_DIV64;       /*!< 72 MHz / 64 = 1.125 MHz      */
	spi_handle_structure.Init.cpol         = SPI_CPOL_LOW;
	spi_handle_structure.Init.cpha         = SPI_CPHA_FIRST;
	spi_handle_structure.Init.dff_format   = SPI_DFF_8BIT;
	spi_handle_structure.Init.ssm_cmd      = SPI_SSM_ENABLE;
	spi_handle_structure.Init.bidi_mode    = SPI_BIDI_MODE_2LINE;
	spi_handle_structure.Init.bus_config   = SPI_BUS_FULLDUPLEX;
	spi_handle_structure.Init.frame_format = SPI_FRAME_MSB;
	spi_handle_structure.Init.enable       = SPI_ENABLE;

	spi_init(&spi_handle_structure);
}

/*
 * @brief spi_periph_cmd , configures  state of  spi  control registers ENABLE , DISABLE
 * @param spi_handle = holds spi register addresses with initialization
 * @param state_of_spi = describes the state of spi contol registers
 * @retval Void
 */
void spi_periph_cmd(SPI_HandleTypeDef_t *spi_handle , Functional_State_t state_of_spi)
{
	if(state_of_spi == ENABLE)
	{
		spi_handle->Instance->CR1 |= (0X1U << SPI_CR1_SPE);
	}
	else {
		spi_handle->Instance->CR1 &= ~(0X1U << SPI_CR1_SPE);
	}
}

/*
 * @brief  spi_get_flag_status , returns current state of the requested SPI_SR flag
 * @param  spi_handle = Pointer to SPI handle structure
 * @param  spi_flag   = Flag mask in SPI_SR (SPI_RXNE_FLAG, SPI_TXE_FLAG, SPI_BUSY_FLAG)
 * @retval SPI_FlagStatus_t = SPI_FLAG_SET or SPI_FLAG_RESET
 */
SPI_FlagStatus_t spi_get_flag_status(SPI_HandleTypeDef_t *spi_handle, uint16_t spi_flag)
{
	return (spi_handle->Instance->SR & spi_flag) ? SPI_FLAG_SET : SPI_FLAG_RESET;
}

/*
 * @brief  spi_transmit_data , transmits a buffer of 8-bit or 16-bit frames over SPI
 * @param  spi_handle = Pointer to SPI handle structure
 * @param  pData      = Pointer to transmit buffer
 * @param  sizeOfData = Number of bytes to transmit
 * @retval Void
 */
void spi_transmit_data(SPI_HandleTypeDef_t *spi_handle, uint8_t *pData, uint16_t sizeOfData)
{
	uint32_t timeout = 50000U;

	if (spi_handle->Init.dff_format == SPI_DFF_16BIT)
	{
		while (sizeOfData >= 2U)
		{
			timeout = 50000U;
			while (!spi_get_flag_status(spi_handle, SPI_TXE_FLAG) && (timeout-- > 0U));
			spi_handle->Instance->DR = *((uint16_t *)pData);   /*!< Write 16-bit frame         */
			pData += sizeof(uint16_t);
			sizeOfData -= 2U;
		}
	}
	else
	{
		while (sizeOfData > 0U)
		{
			timeout = 50000U;
			while (!spi_get_flag_status(spi_handle, SPI_TXE_FLAG) && (timeout-- > 0U));
			spi_handle->Instance->DR = *pData;                 /*!< Write 8-bit frame          */
			pData++;
			sizeOfData--;
		}
	}

	timeout = 50000U;
	while (spi_get_flag_status(spi_handle, SPI_BUSY_FLAG) && (timeout-- > 0U)); /*!< Wait for Busy Flag */
	(void)spi_handle->Instance->DR;                            /*!< Clear OVR flag (step 1)    */
	(void)spi_handle->Instance->SR;                            /*!< Clear OVR flag (step 2)    */
}

/*
 * @brief  spi_transfer_byte , transmits one byte and returns simultaneously received byte
 * @param  SPIx    = SPI peripheral base address (SPI1)
 * @param  tx_byte = Byte to transmit
 * @retval uint8_t = Received byte from SPIx->DR
 */
uint8_t spi_transfer_byte(SPI_TypeDef_t *SPIx, uint8_t tx_byte)
{
	SPI_HandleTypeDef_t h = { .Instance = SPIx };
	uint32_t timeout = 50000U;

	while (!spi_get_flag_status(&h, SPI_TXE_FLAG)  && (timeout-- > 0U));    /*!< Wait TX buffer empty     */
	while ( spi_get_flag_status(&h, SPI_BUSY_FLAG) && (timeout-- > 0U));    /*!< Wait shift register idle */
	while ( spi_get_flag_status(&h, SPI_RXNE_FLAG))
	{
		(void)SPIx->DR;                                                     /*!< Flush stale RX byte      */
	}

	SPIx->DR = tx_byte;

	timeout = 50000U;
	while (!spi_get_flag_status(&h, SPI_RXNE_FLAG) && (timeout-- > 0U));    /*!< Wait RX buffer full      */
	return (uint8_t)(SPIx->DR);
}

/*
 * @brief  spi_wait_not_busy , waits until SPI peripheral completes active shift transfer
 * @param  SPIx = SPI peripheral base address (SPI1)
 * @retval Void
 */
void spi_wait_not_busy(SPI_TypeDef_t *SPIx)
{
	SPI_HandleTypeDef_t h = { .Instance = SPIx };
	uint32_t timeout = 50000U;

	while (spi_get_flag_status(&h, SPI_BUSY_FLAG) && (timeout-- > 0U));     /*!< Wait for Busy Flag       */
}


