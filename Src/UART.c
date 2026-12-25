/*
 * UART.c
 *
 *  Created on: Dec 19, 2026
 *      Author: human
 */

#include "UART.h"


/**
  * @brief  UART_CalculateBRR, calculates the BRR register value for the baud rate
  *
  * @note   Used only inside this file. RM0440 40.5.7 "USART baud rate generation"
  *
  *         Oversampling by 16 : USARTDIV = clock / baud rate,       BRR = USARTDIV
  *         Oversampling by 8  : USARTDIV = 2 * clock / baud rate,   BRR[15:4] = USARTDIV[15:4]
  *                                                                  BRR[3]    = 0
  *                                                                  BRR[2:0]  = USARTDIV[3:0] >> 1
  *
  *         Half of the baud rate is added before the division, so the result is rounded to
  *         the nearest integer (an integer division always rounds down).
  *
  * @retval BRR register value
  */
static uint32_t UART_CalculateBRR(uint32_t clock, uint32_t baudRate, uint32_t overSampling)
{
	uint32_t usartDiv;

	if(overSampling == UART_OVERSAMPLING_8)
	{
		usartDiv = ((2U * clock) + (baudRate / 2U)) / baudRate;

		return (usartDiv & 0xFFF0U) | ((usartDiv & 0x000FU) >> 1U);
	}

	usartDiv = (clock + (baudRate / 2U)) / baudRate;

	return usartDiv;
}


/**
  * @brief  Helper functions of the interrupt transmission, called through TxISR_Function
  *
  * @note   Used only inside this file. Each call writes one frame to TDR (writing clears TXE).
  *         UART_SendWith_IT       : byte buffer
  *         UART_SendWith_IT_9Bits : 16-bit buffer, 9-bit data without parity
  *
  * @retval None
  */
static void UART_SendWith_IT(UART_HandleTypeDef_t *UART_Handle)
{
	UART_Handle->Instance->TDR = *UART_Handle->pTxData;
	UART_Handle->pTxData++;
	UART_Handle->TxRemaining--;
}


static void UART_SendWith_IT_9Bits(UART_HandleTypeDef_t *UART_Handle)
{
	UART_Handle->Instance->TDR = (uint16_t)(*(uint16_t *)UART_Handle->pTxData & 0x01FFU);
	UART_Handle->pTxData += sizeof(uint16_t);
	UART_Handle->TxRemaining--;
}


/**
  * @brief  UART_GetClock, returns the clock frequency of the USART / UART
  *
  * @note   Used only inside this file.
  *         USART1 is on APB2 (PCLK2), USART2, USART3 and UART4 are on APB1 (PCLK1).
  *         RCC_CCIPR is not read : it must keep its reset value (PCLK selected for all USARTs).
  *
  * @retval Clock frequency in Hz
  */
static uint32_t UART_GetClock(USART_TypeDef_t *UARTx)
{
	if(UARTx == USART1)
	{
		return RCC_GetPCLK2Freq();
	}

	return RCC_GetPCLK1Freq();
}


/**
  * @brief  UART_Init, configures the USART / UART peripheral with the values in the handle
  *
  * @param  UART_Handle = Handle with the USART instance (USART1 ... USART3, UART4) and the
  *                       configuration     @ref UART_HandleTypeDef_t
  *
  * @note   The USART clock must be enabled before calling this function
  *         (e.g. RCC_USART2_CLK_ENABLE()). The TX and RX pins (and CK in synchronous mode)
  *         must be configured as alternate function with GPIO_Init().
  *
  *         BaudRate : USARTDIV must be between 16 and 65535 (RM0440 40.5.7).
  *                    With a 16 MHz clock the maximum is 1 Mbit/s (oversampling by 16) or
  *                    2 Mbit/s (oversampling by 8). BaudRate must not be 0.
  *
  *         The baud rate is calculated with the clock at the time of the call : if the system
  *         clock or the APB prescaler is changed later, UART_Init() must be called again.
  *
  *         The USART stays disabled at the end: enable it with
  *         UART_PeriphCmd(UART_Handle, ENABLE).
  *
  * @retval None
  */
void UART_Init(UART_HandleTypeDef_t *UART_Handle)
{
	USART_TypeDef_t    *UARTx  = UART_Handle->Instance;
	UART_InitTypeDef_t *config = &UART_Handle->Init;
	uint32_t tempCR1;
	uint32_t tempCR2;
	uint32_t tempCR3;

	tempCR1 = config->Mode | config->WordLength | config->Parity | config->OverSampling;
	tempCR2 = config->StopBits | config->ClockMode | config->CPOL | config->CPHA | config->LastBit;
	tempCR3 = config->HwFlowControl;

	/* 1- Disable the USART, most configuration bits can only be written while UE = 0 */
	UART_PeriphCmd(UART_Handle, DISABLE);

	/* 2- CR2 : stop bits, synchronous mode settings */
	UARTx->CR2 = tempCR2;

	/* 3- CR3 : hardware flow control */
	UARTx->CR3 = tempCR3;

	/* 4- BRR : baud rate */
	UARTx->BRR = UART_CalculateBRR(UART_GetClock(UARTx), config->BaudRate, config->OverSampling);

	/* 5- CR1 : mode, word length, parity, oversampling (last, TE and RE are in this register) */
	UARTx->CR1 = tempCR1;
}


/**
  * @brief  UART_PeriphCmd, enables or disables the USART / UART peripheral
  *
  * @param  UART_Handle = Handle with the USART instance (USART1 ... USART3, UART4)     @ref UART_HandleTypeDef_t
  * @param  stateOfUART = ENABLE or DISABLE
  *
  * @note   RM0440 40.8.2 USARTx_CR1 : UE (bit 0)
  *         Most configuration bits can only be written while the USART is disabled.
  *
  *         When UE = 0 the current transfer is stopped immediately. Before disabling the
  *         USART after a transmission, wait until TC = 1, otherwise the last data can be cut.
  *
  * @retval None
  */
void UART_PeriphCmd(UART_HandleTypeDef_t *UART_Handle, FunctionalState_t stateOfUART)
{
	if(stateOfUART == ENABLE)
	{
		SET_BIT(UART_Handle->Instance->CR1, USART_CR1_UE);
	}
	else
	{
		CLEAR_BIT(UART_Handle->Instance->CR1, USART_CR1_UE);
	}
}


/**
  * @brief  UART_TransmitData, sends data with the USART / UART (polling, blocking)
  *
  * @param  UART_Handle = Handle with the USART instance (USART1 ... USART3, UART4)     @ref UART_HandleTypeDef_t
  * @param  pData       = Address of the data to send
  * @param  sizeOfData  = Number of frames to send (bytes, or 16-bit values in 9-bit mode)
  *
  * @note   RM0440 40.5.5 "Character transmission procedure", steps 7 and 8
  *         (steps 1 to 6 are done by UART_Init() and UART_PeriphCmd()).
  *
  *         The USART must be enabled with UART_PeriphCmd(UART_Handle, ENABLE) and
  *         the mode must include TX (UART_MODE_TX or UART_MODE_TX_RX).
  *
  *         Data size :
  *         - 7-bit or 8-bit data (with or without parity), or 8-bit data + parity :
  *           one byte per frame, pData is a uint8_t array of sizeOfData bytes.
  *         - 9-bit data without parity (UART_WORDLENGTH_9BIT + UART_PARITY_NONE) :
  *           one 16-bit value per frame (bits 8:0 are sent), pData must point to a
  *           uint16_t array of sizeOfData elements (cast it to (uint8_t *) when calling
  *           the function).
  *
  *         Parity : the parity bit is computed and added by the hardware, it replaces the
  *                  MSB of the data written to TDR (RM0440 "Parity generation in transmission").
  *
  *         Sequence :
  *         For each byte : wait until TXE = 1 (TDR is empty), then write the byte to TDR.
  *                         Writing TDR clears TXE.
  *         At the end    : wait until TC = 1, the last frame has fully left the line.
  *                         The USART can then be disabled without cutting the last byte.
  *
  * @retval None
  */
void UART_TransmitData(UART_HandleTypeDef_t *UART_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	/* 1- Get the USART instance from the handle */
	USART_TypeDef_t *UARTx = UART_Handle->Instance;
	uint16_t *pdata16;

	/* 2- While there are bytes to send :
	 *    a) wait until TXE = 1 (TDR is empty)
	 *    b) write the data to TDR
	 *       (16-bit buffer in 9-bit mode without parity, byte buffer otherwise)
	 *    c) move to the next place in the buffer
	 *    d) decrease the number of frames left
	 */
	if((UART_Handle->Init.WordLength == UART_WORDLENGTH_9BIT) && (UART_Handle->Init.Parity == UART_PARITY_NONE))
	{
		pdata16 = (uint16_t *)pData;
	}
	else
	{
		pdata16 = NULL;
	}

	while(sizeOfData > 0U)
	{
		while(READ_BIT(UARTx->ISR, USART_ISR_TXE) == 0U);

		if(pdata16 == NULL)
		{
			UARTx->TDR = *pData;
			pData++;
		}
		else
		{
			UARTx->TDR = (uint16_t)(*pdata16 & 0x01FFU);
			pdata16++;
		}

		sizeOfData--;
	}

	/* 3- Wait until TC = 1 (the last byte has left the line) */
	while(READ_BIT(UARTx->ISR, USART_ISR_TC) == 0U);
}


/**
  * @brief  UART_ReceiveData, receives data with the USART / UART (polling, blocking)
  *
  * @param  UART_Handle = Handle with the USART instance (USART1 ... USART3, UART4)     @ref UART_HandleTypeDef_t
  * @param  pBuffer     = Address of the buffer the received data is written to
  * @param  sizeOfData  = Number of frames to receive (bytes, or 16-bit values in 9-bit mode)
  *
  * @note   RM0440 40.5.6 "Character reception procedure"
  *         (the configuration steps are done by UART_Init() and UART_PeriphCmd()).
  *
  *         The USART must be enabled with UART_PeriphCmd(UART_Handle, ENABLE) and
  *         the mode must include RX (UART_MODE_RX or UART_MODE_TX_RX).
  *
  *         Data size :
  *         - 7-bit or 8-bit data (with or without parity), or 8-bit data + parity :
  *           one byte per frame, pBuffer is a uint8_t array of sizeOfData bytes.
  *         - 9-bit data without parity (UART_WORDLENGTH_9BIT + UART_PARITY_NONE) :
  *           one 16-bit value per frame, pBuffer must point to a uint16_t array of
  *           sizeOfData elements (cast it to (uint8_t *) when calling the function).
  *
  *         Parity : the hardware checks the parity bit of each frame. If it is wrong, PE is
  *                  set in ISR, it is cleared here by writing 1 to PECF in ICR. The byte is
  *                  still stored and the reception goes on, UART_ERROR_PARITY is returned
  *                  at the end. The parity bit is the MSB of RDR, it is removed with a mask.
  *
  *         Sequence :
  *         For each byte : wait until RXNE = 1 (a byte is in RDR), then read RDR.
  *                         Reading RDR clears RXNE.
  *
  *         RDR must be read before the next byte has fully arrived, otherwise the new byte
  *         is lost and the overrun flag (ORE) is set.
  *
  *         The function does not return until sizeOfData bytes have been received:
  *         if no data arrives, it waits forever.
  *
  * @retval UART_OK           = all bytes received without parity error
  *         UART_ERROR_PARITY = at least one byte had a parity error     @ref UART_Status_t
  */
UART_Status_t UART_ReceiveData(UART_HandleTypeDef_t *UART_Handle, uint8_t *pBuffer, uint16_t sizeOfData)
{
	/* 1- Get the USART instance from the handle */
	USART_TypeDef_t *UARTx = UART_Handle->Instance;
	UART_Status_t status = UART_OK;
	uint16_t *pBuffer16 = NULL;
	uint16_t dataMask;

	/* 2- Data mask : only the data bits are kept, the parity bit (MSB of RDR) is removed
	 *    7-bit frame (UART_WORDLENGTH_7BIT) : 7 data bits, or 6 data bits + parity
	 *    8-bit frame (UART_WORDLENGTH_8BIT) : 8 data bits, or 7 data bits + parity
	 *    9-bit frame (UART_WORDLENGTH_9BIT) : 9 data bits, or 8 data bits + parity
	 *
	 *    9 data bits do not fit in a byte : the buffer is used as a uint16_t array
	 */
	if(UART_Handle->Init.WordLength == UART_WORDLENGTH_7BIT)
	{
		dataMask = (UART_Handle->Init.Parity == UART_PARITY_NONE) ? 0x07FU : 0x03FU;
	}
	else if(UART_Handle->Init.WordLength == UART_WORDLENGTH_8BIT)
	{
		dataMask = (UART_Handle->Init.Parity == UART_PARITY_NONE) ? 0x0FFU : 0x07FU;
	}
	else
	{
		dataMask = (UART_Handle->Init.Parity == UART_PARITY_NONE) ? 0x1FFU : 0x0FFU;

		if(UART_Handle->Init.Parity == UART_PARITY_NONE)
		{
			pBuffer16 = (uint16_t *)pBuffer;
		}
	}

	/* 3- While there are bytes to receive :
	 *    a) wait until RXNE = 1 (a byte is in RDR)
	 *    b) if PE = 1, clear it and remember the error
	 *    c) read RDR, keep only the data bits and write them to the buffer
	 *       (16-bit buffer in 9-bit mode without parity, byte buffer otherwise)
	 *    d) move to the next place in the buffer
	 *    e) decrease the number of bytes left
	 */
	while(sizeOfData > 0U)
	{
		while(READ_BIT(UARTx->ISR, USART_ISR_RXNE) == 0U);

		if(READ_BIT(UARTx->ISR, USART_ISR_PE) != 0U)
		{
			UARTx->ICR = USART_ICR_PECF;
			status = UART_ERROR_PARITY;
		}

		if(pBuffer16 == NULL)
		{
			*pBuffer = (uint8_t)(UARTx->RDR & dataMask);
			pBuffer++;
		}
		else
		{
			*pBuffer16 = (uint16_t)(UARTx->RDR & dataMask);
			pBuffer16++;
		}

		sizeOfData--;
	}

	return status;
}


/**
  * @brief  UART_TransmitData_IT, starts an interrupt transmission and returns immediately
  *
  * @param  UART_Handle = Handle with the USART instance (USART1 ... USART3, UART4)     @ref UART_HandleTypeDef_t
  * @param  pData       = Address of the data to send
  * @param  sizeOfData  = Number of frames to send (bytes, or 16-bit values in 9-bit mode)
  *
  * @note   No data is written to TDR here, the data is sent in the interrupt.
  *
  *         The transmission is finished when UART_Handle->TxBusy = 0. Until then the data must
  *         stay valid and UART_TransmitData() must not be called with the same USART.
  *
  * @retval UART_OK   = transmission started (or sizeOfData = 0, nothing to send)
  *         UART_BUSY = the previous interrupt transmission is not finished     @ref UART_Status_t
  */
UART_Status_t UART_TransmitData_IT(UART_HandleTypeDef_t *UART_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	if(UART_Handle->TxBusy != 0U)
	{
		return UART_BUSY;
	}

	if(sizeOfData == 0U)
	{
		return UART_OK;
	}

	UART_Handle->pTxData     = pData;
	UART_Handle->TxRemaining = sizeOfData;
	UART_Handle->TxBusy      = 1U;

	/* Byte or 9-bit data : decided once here, not in every interrupt */
	if((UART_Handle->Init.WordLength == UART_WORDLENGTH_9BIT) && (UART_Handle->Init.Parity == UART_PARITY_NONE))
	{
		UART_Handle->TxISR_Function = UART_SendWith_IT_9Bits;
	}
	else
	{
		UART_Handle->TxISR_Function = UART_SendWith_IT;
	}

	/* Last : TXE is already 1 (TDR is empty), so the first interrupt comes immediately */
	SET_BIT(UART_Handle->Instance->CR1, USART_CR1_TXEIE);

	return UART_OK;
}


/**
  * @brief  UART_IRQHandler, handles the TXE and TC interrupts of the transmission started with
  *         UART_TransmitData_IT()
  *
  * @param  UART_Handle = Handle of the USART that generated the interrupt     @ref UART_HandleTypeDef_t
  *
  * @note   Must be called from USART1_IRQHandler(), USART2_IRQHandler(), USART3_IRQHandler() or
  *         UART4_IRQHandler().
  *
  *         TXE : writes one frame. After the last one TXEIE is turned off (TXE stays 1 while TDR
  *               is empty, the interrupt would come forever) and TCIE is turned on.
  *         TC  : the last frame has left the line, the transmission is finished (TxBusy = 0).
  *
  * @retval None
  */
void UART_IRQHandler(UART_HandleTypeDef_t *UART_Handle)
{
	USART_TypeDef_t *UARTx = UART_Handle->Instance;

	/* 1- TXE : TDR is empty, write the next frame */
	if((READ_BIT(UARTx->CR1, USART_CR1_TXEIE) != 0U) && (READ_BIT(UARTx->ISR, USART_ISR_TXE) != 0U))
	{
		UART_Handle->TxISR_Function(UART_Handle);

		if(UART_Handle->TxRemaining == 0U)
		{
			CLEAR_BIT(UARTx->CR1, USART_CR1_TXEIE);			/* No more data to write */
			SET_BIT(UARTx->CR1, USART_CR1_TCIE);			/* Wait for the last frame */
		}
	}
	/* 2- TC : the last frame has left the line */
	else if((READ_BIT(UARTx->CR1, USART_CR1_TCIE) != 0U) && (READ_BIT(UARTx->ISR, USART_ISR_TC) != 0U))
	{
		CLEAR_BIT(UARTx->CR1, USART_CR1_TCIE);
		UART_Handle->TxBusy = 0U;							/* Ready for the next transmission (last) */
	}
}
