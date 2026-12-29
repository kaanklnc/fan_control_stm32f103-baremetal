#include "i2c.h"

#define I2C_PCLK1_MHZ           (36U)                   /*!< APB1 peripheral clock in MHz       */
#define I2C_PCLK1_HZ            (36000000U)             /*!< APB1 peripheral clock in Hz        */
#define I2C_TIMEOUT_US          (5000U)                 /*!< Polling timeout per event (5 ms)   */

/*
 * @brief  i2c_wait_sr1_flag , polls an I2C_SR1 flag with NACK (AF) and TIM4 timeout protection
 * @param  i2c_handle = Pointer to I2C handle structure
 * @param  flag       = Target flag bit mask in I2C_SR1
 * @retval I2C_Status_t = I2C_OK, I2C_ERR_NACK, or I2C_ERR_TIMEOUT
 */
static I2C_Status_t i2c_wait_sr1_flag(I2C_HandleTypeDef_t *i2c_handle, uint16_t flag)
{
	uint16_t start = tim4_get_us();

	while (i2c_get_flag_status(i2c_handle, flag) == I2C_FLAG_RESET)
	{
		if (i2c_get_flag_status(i2c_handle, I2C_SR1_AF) == I2C_FLAG_SET)
		{
			i2c_handle->Instance->SR1 &= ~I2C_SR1_AF;       /*!< Clear NACK flag            */
			i2c_handle->Instance->CR1 |=  I2C_CR1_STOP;     /*!< Release bus                */
			return I2C_ERR_NACK;
		}
		if ((uint16_t)(tim4_get_us() - start) >= I2C_TIMEOUT_US)
		{
			i2c_handle->Instance->CR1 |= I2C_CR1_STOP;
			return I2C_ERR_TIMEOUT;
		}
	}

	return I2C_OK;
}

/*
 * @brief  i2c_wait_bus_free , waits until I2C_SR2 BUSY flag clears with timeout
 * @param  i2c_handle = Pointer to I2C handle structure
 * @retval I2C_Status_t = I2C_OK or I2C_ERR_BUSY
 */
static I2C_Status_t i2c_wait_bus_free(I2C_HandleTypeDef_t *i2c_handle)
{
	uint16_t start = tim4_get_us();

	while ((i2c_handle->Instance->SR2 & I2C_SR2_BUSY) != 0U)
	{
		if ((uint16_t)(tim4_get_us() - start) >= I2C_TIMEOUT_US)
		{
			return I2C_ERR_BUSY;
		}
	}

	return I2C_OK;
}

/*
 * @brief  i2c_get_flag_status , returns current state of the requested I2C_SR1 flag
 * @param  i2c_handle = Pointer to I2C handle structure
 * @param  i2c_flag   = Flag bit mask in I2C_SR1 (I2C_SR1_SB, ADDR, TXE, RXNE, BTF, AF)
 * @retval I2C_FlagStatus_t = I2C_FLAG_SET or I2C_FLAG_RESET
 */
I2C_FlagStatus_t i2c_get_flag_status(I2C_HandleTypeDef_t *i2c_handle, uint16_t i2c_flag)
{
	return (i2c_handle->Instance->SR1 & i2c_flag) ? I2C_FLAG_SET : I2C_FLAG_RESET;
}

/*
 * @brief  i2c_init , resets and initializes I2C peripheral timing (CR2, CCR, TRISE) and enables PE/ACK
 * @param  i2c_handle = Pointer to I2C handle structure
 * @retval Void
 */
void i2c_init(I2C_HandleTypeDef_t *i2c_handle)
{
	uint32_t ccr_val = 0U;

	if (i2c_handle->Instance == I2C1)
	{
		RCC_I2C1_CLK_ENABLE();
	}

	i2c_handle->Instance->CR1 &= ~I2C_CR1_PE;                   /*!< Disable peripheral before config */
	i2c_handle->Instance->CR1 |=  I2C_CR1_SWRST;                /*!< Assert software reset            */
	i2c_handle->Instance->CR1 &= ~I2C_CR1_SWRST;                /*!< Release software reset           */

	i2c_handle->Instance->CR2  = (I2C_PCLK1_MHZ & I2C_CR2_FREQ_Msk); /*!< APB1 = 36 MHz               */

	if (i2c_handle->Init.clock_speed <= I2C_SCL_SPEED_SM)
	{
		ccr_val = I2C_PCLK1_HZ / (2U * i2c_handle->Init.clock_speed); /*!< Standard Mode CCR = 180    */
		i2c_handle->Instance->CCR   = (ccr_val & I2C_CCR_CCR_Msk);
		i2c_handle->Instance->TRISE = I2C_PCLK1_MHZ + 1U;             /*!< Max rise time 1000ns -> 37 */
	}
	else
	{
		if (i2c_handle->Init.fm_duty_cycle == I2C_FM_DUTY_2)
		{
			ccr_val = I2C_PCLK1_HZ / (3U * i2c_handle->Init.clock_speed);
			i2c_handle->Instance->CCR = I2C_CCR_FS | (ccr_val & I2C_CCR_CCR_Msk);
		}
		else
		{
			ccr_val = I2C_PCLK1_HZ / (25U * i2c_handle->Init.clock_speed);
			i2c_handle->Instance->CCR = I2C_CCR_FS | I2C_CCR_DUTY | (ccr_val & I2C_CCR_CCR_Msk);
		}
		i2c_handle->Instance->TRISE = ((I2C_PCLK1_MHZ * 300U) / 1000U) + 1U;
	}

	i2c_handle->Instance->CR1 |= I2C_CR1_PE;                    /*!< Enable I2C peripheral            */

	if (i2c_handle->Init.ack_control == I2C_ACK_ENABLE)
	{
		i2c_handle->Instance->CR1 |= I2C_CR1_ACK;               /*!< Enable ACK after PE = 1          */
	}
}

/*
 * @brief  i2c_write , transmits a buffer to a 7-bit I2C slave (RM0008 EV5 -> EV6 -> EV8 -> EV8_2)
 * @param  i2c_handle = Pointer to I2C handle structure
 * @param  dev_addr   = 7-bit slave address (unshifted, e.g. 0x27)
 * @param  data       = Pointer to transmit buffer
 * @param  len        = Number of bytes to transmit
 * @retval I2C_Status_t = I2C_OK, I2C_ERR_BUSY, I2C_ERR_NACK, or I2C_ERR_TIMEOUT
 */
I2C_Status_t i2c_write(I2C_HandleTypeDef_t *i2c_handle, uint8_t dev_addr, const uint8_t *data, uint16_t len)
{
	I2C_Status_t status;

	status = i2c_wait_bus_free(i2c_handle);
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->CR1 |= I2C_CR1_START;                 /*!< Generate START condition         */
	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_SB);         /*!< EV5: wait SB                     */
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->DR = (uint8_t)((dev_addr << 1U) | 0U);/*!< Send 7-bit address + Write (0)   */
	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_ADDR);       /*!< EV6: wait ADDR                   */
	if (status != I2C_OK) { return status; }

	(void)i2c_handle->Instance->SR1;                            /*!< Clear ADDR (step 1: read SR1)    */
	(void)i2c_handle->Instance->SR2;                            /*!< Clear ADDR (step 2: read SR2)    */

	for (uint16_t i = 0U; i < len; i++)
	{
		status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_TXE);    /*!< EV8: wait TXE                    */
		if (status != I2C_OK) { return status; }
		i2c_handle->Instance->DR = data[i];
	}

	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_BTF);        /*!< EV8_2: wait BTF                  */
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->CR1 |= I2C_CR1_STOP;                  /*!< Generate STOP condition          */
	return I2C_OK;
}

/*
 * @brief  i2c_read_byte , reads a single byte from a 7-bit I2C slave (RM0008 EV5 -> EV6 -> EV7)
 * @param  i2c_handle = Pointer to I2C handle structure
 * @param  dev_addr   = 7-bit slave address (unshifted, e.g. 0x27)
 * @param  out_byte   = Pointer to destination byte
 * @retval I2C_Status_t = I2C_OK, I2C_ERR_BUSY, I2C_ERR_NACK, or I2C_ERR_TIMEOUT
 */
I2C_Status_t i2c_read_byte(I2C_HandleTypeDef_t *i2c_handle, uint8_t dev_addr, uint8_t *out_byte)
{
	I2C_Status_t status;

	status = i2c_wait_bus_free(i2c_handle);
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->CR1 |= I2C_CR1_START;                 /*!< Generate START condition         */
	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_SB);         /*!< EV5: wait SB                     */
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->DR = (uint8_t)((dev_addr << 1U) | 1U);/*!< Send 7-bit address + Read (1)    */
	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_ADDR);       /*!< EV6: wait ADDR                   */
	if (status != I2C_OK) { return status; }

	i2c_handle->Instance->CR1 &= ~I2C_CR1_ACK;                  /*!< Disable ACK for single-byte RX   */
	(void)i2c_handle->Instance->SR1;                            /*!< Clear ADDR (step 1: read SR1)    */
	(void)i2c_handle->Instance->SR2;                            /*!< Clear ADDR (step 2: read SR2)    */
	i2c_handle->Instance->CR1 |=  I2C_CR1_STOP;                 /*!< Schedule STOP after 1 byte       */

	status = i2c_wait_sr1_flag(i2c_handle, I2C_SR1_RXNE);       /*!< EV7: wait RXNE                   */
	if (status != I2C_OK) { return status; }

	*out_byte = (uint8_t)(i2c_handle->Instance->DR);

	if (i2c_handle->Init.ack_control == I2C_ACK_ENABLE)
	{
		i2c_handle->Instance->CR1 |= I2C_CR1_ACK;               /*!< Restore ACK setting              */
	}

	return I2C_OK;
}

/*
 * @brief  i2c_bus_recovery , resets I2C peripheral via SWRST and re-initializes it
 * @param  i2c_handle = Pointer to I2C handle structure
 * @retval Void
 */
void i2c_bus_recovery(I2C_HandleTypeDef_t *i2c_handle)
{
	i2c_init(i2c_handle);
}
