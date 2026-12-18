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


/**
  * @brief  SPI_TransferFrame, sends one frame and returns the frame received at the same time
  *
  * @note   Used only inside this file. One frame is read for every frame written, so the
  *         Rx FIFO (4 bytes) can not overflow.
  *
  * @retval Received frame
  */
static uint16_t SPI_TransferFrame(SPI_HandleTypeDef_t *SPI_Handle, uint16_t txFrame)
{
	SPI_TypeDef_t *SPIx = SPI_Handle->Instance;

	while(READ_BIT(SPIx->SR, SPI_SR_TXE) == 0U);				/* Wait for room in the Tx FIFO */

	if(SPI_Handle->Init.DataSize <= SPI_DATASIZE_8BIT)
	{
		SPI_DR_8BIT(SPIx) = (uint8_t)txFrame;
		while(READ_BIT(SPIx->SR, SPI_SR_RXNE) == 0U);			/* Wait for the received frame */
		return SPI_DR_8BIT(SPIx);
	}

	SPI_DR_16BIT(SPIx) = txFrame;
	while(READ_BIT(SPIx->SR, SPI_SR_RXNE) == 0U);				/* Wait for the received frame */
	return SPI_DR_16BIT(SPIx);
}


/**
  * @brief  SPI_TransmitReceive, sends and receives data at the same time (full-duplex)
  *
  * @param  SPI_Handle = Handle with the SPI instance and configuration    @ref SPI_HandleTypeDef_t
  * @param  pTxData    = Address of the data to send
  * @param  pRxData    = Address where the received data is stored
  * @param  sizeOfData = Number of bytes to send and receive
  *
  * @note   The SPI must be configured as SPI_BUS_FULL_DUPLEX and enabled.
  *         The function blocks (polling) until all data is transferred.
  *
  *         Data size <= 8 bits : 1 byte per frame.
  *         Data size  > 8 bits : 2 bytes per frame (low byte first), sizeOfData must be even.
  *
  * @retval None
  */
void SPI_TransmitReceive(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pTxData, uint8_t *pRxData, uint16_t sizeOfData)
{
	uint16_t frame;

	if(SPI_Handle->Init.DataSize <= SPI_DATASIZE_8BIT)
	{
		while(sizeOfData > 0U)
		{
			*pRxData = (uint8_t)SPI_TransferFrame(SPI_Handle, *pTxData);
			pTxData++;
			pRxData++;
			sizeOfData--;
		}
	}
	else
	{
		while(sizeOfData > 1U)
		{
			frame = (uint16_t)(pTxData[0] | ((uint16_t)pTxData[1] << 8U));
			frame = SPI_TransferFrame(SPI_Handle, frame);
			pRxData[0] = (uint8_t)frame;						/* Low byte  */
			pRxData[1] = (uint8_t)(frame >> 8U);				/* High byte */
			pTxData += sizeof(uint16_t);
			pRxData += sizeof(uint16_t);
			sizeOfData -= sizeof(uint16_t);
		}
	}

	while(READ_BIT(SPI_Handle->Instance->SR, SPI_SR_BSY) != 0U);	/* Chip select can be released after this */
}


/**
  * @brief  SPI_ReceiveData, receives data over SPI
  *
  * @param  SPI_Handle = Handle with the SPI instance and configuration    @ref SPI_HandleTypeDef_t
  * @param  pData      = Address where the received data is stored
  * @param  sizeOfData = Number of bytes to receive
  *
  * @note   The master generates the clock only while it sends, so one dummy frame
  *         (SPI_DUMMY_DATA) is sent for every frame to be received.
  *         The other rules are the same as SPI_TransmitReceive().
  *
  * @retval None
  */
void SPI_ReceiveData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	uint16_t frame;

	if(SPI_Handle->Init.DataSize <= SPI_DATASIZE_8BIT)
	{
		while(sizeOfData > 0U)
		{
			*pData = (uint8_t)SPI_TransferFrame(SPI_Handle, SPI_DUMMY_DATA);
			pData++;
			sizeOfData--;
		}
	}
	else
	{
		while(sizeOfData > 1U)
		{
			frame = SPI_TransferFrame(SPI_Handle, SPI_DUMMY_DATA);
			pData[0] = (uint8_t)frame;							/* Low byte  */
			pData[1] = (uint8_t)(frame >> 8U);					/* High byte */
			pData += sizeof(uint16_t);
			sizeOfData -= sizeof(uint16_t);
		}
	}

	while(READ_BIT(SPI_Handle->Instance->SR, SPI_SR_BSY) != 0U);	/* Chip select can be released after this */
}


/**
  * @brief  Helper functions of the interrupt transfer, called through TxISRFunction / RxISRFunction
  *
  * @note   SPI_TransmitHelper : writes one frame (dummy data if pTxData = 0), then turns TXEIE off.
  *         SPI_ReceiveHelper  : reads one frame (discarded if pRxData = 0).
  *
  * @retval None
  */
static void SPI_TransmitHelper_8Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint8_t frame = (uint8_t)SPI_DUMMY_DATA;

	if(SPI_Handle->pTxData != 0)
	{
		frame = *SPI_Handle->pTxData;
		SPI_Handle->pTxData++;
	}

	CLEAR_BIT(SPI_Handle->Instance->CR2, SPI_CR2_TXEIE);		/* Wait for the answer first */
	SPI_DR_8BIT(SPI_Handle->Instance) = frame;
}


static void SPI_TransmitHelper_16Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint16_t frame = SPI_DUMMY_DATA;

	if(SPI_Handle->pTxData != 0)
	{
		frame = (uint16_t)(SPI_Handle->pTxData[0] | ((uint16_t)SPI_Handle->pTxData[1] << 8U));
		SPI_Handle->pTxData += sizeof(uint16_t);
	}

	CLEAR_BIT(SPI_Handle->Instance->CR2, SPI_CR2_TXEIE);		/* Wait for the answer first */
	SPI_DR_16BIT(SPI_Handle->Instance) = frame;
}


static void SPI_ReceiveHelper_8Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint8_t frame = SPI_DR_8BIT(SPI_Handle->Instance);			/* Reading DR clears RXNE */

	if(SPI_Handle->pRxData != 0)
	{
		*SPI_Handle->pRxData = frame;
		SPI_Handle->pRxData++;
	}

	SPI_Handle->Remaining -= sizeof(uint8_t);
}


static void SPI_ReceiveHelper_16Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint16_t frame = SPI_DR_16BIT(SPI_Handle->Instance);		/* Reading DR clears RXNE */

	if(SPI_Handle->pRxData != 0)
	{
		SPI_Handle->pRxData[0] = (uint8_t)frame;				/* Low byte  */
		SPI_Handle->pRxData[1] = (uint8_t)(frame >> 8U);		/* High byte */
		SPI_Handle->pRxData += sizeof(uint16_t);
	}

	SPI_Handle->Remaining -= sizeof(uint16_t);
}


/**
  * @brief  SPI_CloseISR, ends the interrupt transfer
  *
  * @note   Called in SPI_IRQHandler() after the last frame is received.
  *         Busy is cleared last : when it is 0, a new transfer can be started safely.
  *
  * @retval None
  */
static void SPI_CloseISR(SPI_HandleTypeDef_t *SPI_Handle)
{
	/* 1- Turn off the interrupts, otherwise TXE would generate interrupts forever */
	CLEAR_BIT(SPI_Handle->Instance->CR2, SPI_CR2_TXEIE | SPI_CR2_RXNEIE);

	/* 2- Clear the transfer information */
	SPI_Handle->pTxData       = 0;
	SPI_Handle->pRxData       = 0;
	SPI_Handle->Remaining     = 0;
	SPI_Handle->TxISRFunction = 0;
	SPI_Handle->RxISRFunction = 0;

	/* 3- Ready for the next transfer (last) */
	SPI_Handle->Busy = 0;
}


/**
  * @brief  SPI_TransmitReceive_IT, starts an interrupt transfer and returns immediately
  *
  * @param  SPI_Handle = Handle with the SPI instance and configuration    @ref SPI_HandleTypeDef_t
  * @param  pTxData    = Address of the data to send,               0 : only receive (dummy data is sent)
  * @param  pRxData    = Address where the received data is stored, 0 : only send (received data is discarded)
  * @param  sizeOfData = Number of bytes to transfer (even if the data size is > 8 bits)
  *
  * @note   Before calling : the SPI must be full-duplex and enabled, the interrupt must be enabled
  *         with NVIC_EnableIRQ(SPIx_IRQn) and SPIx_IRQHandler() must call SPI_IRQHandler().
  *
  *         The transfer is finished when SPI_Handle->Busy = 0. Until then the arrays must stay
  *         valid and the blocking SPI functions must not be called with the same SPI.
  *
  * @retval SPI_OK, SPI_BUSY or SPI_ERROR
  */
SPI_Status_t SPI_TransmitReceive_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pTxData, uint8_t *pRxData, uint16_t sizeOfData)
{
	if(SPI_Handle->Busy != 0U)
	{
		return SPI_BUSY;
	}

	if((sizeOfData == 0U) || ((SPI_Handle->Init.DataSize > SPI_DATASIZE_8BIT) && ((sizeOfData & 0x1U) != 0U)))
	{
		return SPI_ERROR;
	}

	SPI_Handle->pTxData   = pTxData;
	SPI_Handle->pRxData   = pRxData;
	SPI_Handle->Remaining = sizeOfData;
	SPI_Handle->Busy      = 1;

	/* 8-bit or 16-bit : decided once here, not in every interrupt */
	if(SPI_Handle->Init.DataSize > SPI_DATASIZE_8BIT)
	{
		SPI_Handle->TxISRFunction = SPI_TransmitHelper_16Bits;
		SPI_Handle->RxISRFunction = SPI_ReceiveHelper_16Bits;
	}
	else
	{
		SPI_Handle->TxISRFunction = SPI_TransmitHelper_8Bits;
		SPI_Handle->RxISRFunction = SPI_ReceiveHelper_8Bits;
	}

	/* TXE is already 1 (Tx FIFO is empty), so the first interrupt comes immediately */
	SET_BIT(SPI_Handle->Instance->CR2, SPI_CR2_TXEIE | SPI_CR2_RXNEIE);

	return SPI_OK;
}


/**
  * @brief  SPI_IRQHandler, handles the TXE and RXNE interrupts of the transfer started with
  *         SPI_TransmitReceive_IT()
  *
  * @param  SPI_Handle = Handle of the SPI that generated the interrupt
  *
  * @note   Must be called from SPI1_IRQHandler(), SPI2_IRQHandler() or SPI3_IRQHandler().
  *
  *         TXE  : writes one frame, then turns itself off (TXEIE = 0).
  *         RXNE : reads the answer, then turns TXEIE on again if there is more data.
  *         Only one frame is on the way at any time, so the Rx FIFO can not overflow.
  *
  * @retval None
  */
void SPI_IRQHandler(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_TypeDef_t *SPIx = SPI_Handle->Instance;

	/* 1- RXNE : a frame was received */
	if((READ_BIT(SPIx->CR2, SPI_CR2_RXNEIE) != 0U) && (READ_BIT(SPIx->SR, SPI_SR_RXNE) != 0U))
	{
		SPI_Handle->RxISRFunction(SPI_Handle);

		if(SPI_Handle->Remaining > 0U)
		{
			SET_BIT(SPIx->CR2, SPI_CR2_TXEIE);							/* Send the next frame */
		}
		else
		{
			SPI_CloseISR(SPI_Handle);									/* Finished */
		}
	}

	/* 2- TXE : the next frame can be written */
	if((READ_BIT(SPIx->CR2, SPI_CR2_TXEIE) != 0U) && (READ_BIT(SPIx->SR, SPI_SR_TXE) != 0U))
	{
		SPI_Handle->TxISRFunction(SPI_Handle);
	}
}
