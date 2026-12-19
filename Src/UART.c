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
	UARTx->BRR = UART_CalculateBRR(UART_CLOCK_FREQ, config->BaudRate, config->OverSampling);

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
