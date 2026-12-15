/*
 * SPI.c
 *
 *  Created on: Dec 13, 2026
 *      Author: human
 */

#include "SPI.h"


/**
  * @brief  SPI_Init, configures the SPI peripheral with the values in the handle
  *
  * @param  SPI_Handle = Handle with the SPI instance (SPI1 ... SPI3) and the configuration
  *                      @ref SPI_HandleTypeDef_t
  *
  * @note   The SPI clock must be enabled before calling this function
  *         (e.g. RCC_SPI1_CLK_ENABLE()). The SCK, MISO and MOSI pins must be configured
  *         as alternate function with GPIO_Init().
  *
  *         Settings that are not in the configuration structure:
  *           SSI   : 1 in master mode with SSM = 1. Otherwise the SPI sees itself as
  *                   deselected by another master (MODF) and leaves master mode.
  *           SSOE  : 1 in master mode with SSM = 0, the NSS pin is driven by the SPI.
  *           FRXTH : 1 for data size <= 8 bits, so RXNE is set after every byte.
  *
  *         The SPI is disabled while it is configured and stays disabled at the end:
  *         enable it with SPI_PeriphCmd(SPI_Handle, ENABLE).
  *
  * @retval None
  */
void SPI_Init(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_TypeDef_t     *SPIx   = SPI_Handle->Instance;
	SPI_InitTypeDef_t *config = &SPI_Handle->Init;
	uint32_t tempCR1;
	uint32_t tempCR2;

	/* 1- Disable the SPI, the configuration bits must not change while it is enabled */
	SPI_PeriphCmd(SPI_Handle, DISABLE);

	/* 2- CR1 : mode, bus, speed, clock polarity/phase, bit order, slave select */
	tempCR1 = config->Mode | config->BusConfig | config->BaudRate | config->CPOL
	        | config->CPHA | config->FirstBit  | config->SSM;

	if((config->Mode == SPI_MODE_MASTER) && (config->SSM == SPI_SSM_ENABLE))
	{
		tempCR1 |= SPI_CR1_SSI;
	}

	/* 3- CR2 : data size and FIFO threshold */
	tempCR2 = config->DataSize;

	if(config->DataSize <= SPI_DATASIZE_8BIT)
	{
		tempCR2 |= SPI_CR2_FRXTH;
	}

	if((config->Mode == SPI_MODE_MASTER) && (config->SSM == SPI_SSM_DISABLE))
	{
		tempCR2 |= SPI_CR2_SSOE;
	}

	SPIx->CR1 = tempCR1;
	SPIx->CR2 = tempCR2;
}


/**
  * @brief  SPI_PeriphCmd, enables or disables the SPI peripheral
  *
  * @param  SPI_Handle = Handle with the SPI instance (SPI1 ... SPI3)     @ref SPI_HandleTypeDef_t
  * @param  stateOfSPI = ENABLE or DISABLE
  *
  * @note   RM0440 42.9.1 SPIx_CR1 : SPE (bit 6)
  *         Configuration bits (CR1, CR2) must only be changed while the SPI is disabled.
  *
  *         Before disabling the SPI after a transfer, wait until the transfer is finished
  *         (Tx FIFO empty and BSY = 0, RM0440 "Procedure for disabling the SPI"),
  *         otherwise the last data can be cut.
  *
  * @retval None
  */
void SPI_PeriphCmd(SPI_HandleTypeDef_t *SPI_Handle, FunctionalState_t stateOfSPI)
{
	if(stateOfSPI == ENABLE)
	{
		SET_BIT(SPI_Handle->Instance->CR1, SPI_CR1_SPE);
	}
	else
	{
		CLEAR_BIT(SPI_Handle->Instance->CR1, SPI_CR1_SPE);
	}
}


/**
  * @brief  SPI_TransmitData, sends data over SPI and waits until the transfer is finished
  *
  * @param  SPI_Handle = Handle with the SPI instance and configuration    @ref SPI_HandleTypeDef_t
  * @param  pData      = Address of the data to send
  * @param  sizeOfData = Number of bytes to send
  *
  * @note   The SPI must be configured with SPI_Init() and enabled with
  *         SPI_PeriphCmd(SPI_Handle, ENABLE) before calling this function.
  *         The function blocks (polling) until all data is sent.
  *
  *         Data size <= 8 bits : 1 byte per frame, DR is written with an 8-bit access.
  *                               A 32-bit write would put 2 frames into the Tx FIFO (data packing).
  *         Data size  > 8 bits : 2 bytes per frame (low byte first), DR is written with a
  *                               16-bit access. sizeOfData must be even.
  *
  *         End of transfer (RM0440 "Procedure for disabling the SPI"): Tx FIFO empty
  *         (FTLVL = 0) and BSY = 0.
  *
  *         In full-duplex mode the SPI also receives while it sends. The received data is not
  *         needed here, so the Rx FIFO is emptied and the overrun flag (OVR) is cleared at the
  *         end. Otherwise the next receive would read old data.
  *
  * @retval None
  */
void SPI_TransmitData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	SPI_TypeDef_t *SPIx = SPI_Handle->Instance;
	uint32_t tempValue;

	if(SPI_Handle->Init.DataSize <= SPI_DATASIZE_8BIT)
	{
		/* 1 byte per frame */
		while(sizeOfData > 0U)
		{
			while(READ_BIT(SPIx->SR, SPI_SR_TXE) == 0U);		/* Wait for room in the Tx FIFO */

			SPI_DR_8BIT(SPIx) = *pData;
			pData++;
			sizeOfData--;
		}
	}
	else
	{
		/* 2 bytes per frame */
		while(sizeOfData > 1U)
		{
			while(READ_BIT(SPIx->SR, SPI_SR_TXE) == 0U);		/* Wait for room in the Tx FIFO */

			SPI_DR_16BIT(SPIx) = (uint16_t)(pData[0] | ((uint16_t)pData[1] << 8U));
			pData += sizeof(uint16_t);
			sizeOfData -= 2U;
		}
	}

	/* Wait for the end of the transfer */
	while(READ_BIT(SPIx->SR, SPI_SR_FTLVL) != 0U);				/* Tx FIFO empty     */
	while(READ_BIT(SPIx->SR, SPI_SR_BSY) != 0U);				/* Last frame is out */

	/* Discard the data received during the transfer and clear the overrun flag */
	while(READ_BIT(SPIx->SR, SPI_SR_FRLVL) != 0U)
	{
		tempValue = SPI_DR_8BIT(SPIx);
	}

	tempValue = SPI_DR_8BIT(SPIx);								/* OVR is cleared by reading DR, then SR */
	tempValue = SPIx->SR;
	UNUSED(tempValue);
}
