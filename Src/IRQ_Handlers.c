/*
 * IRQ_Handlers.c
 *
 *  Created on: Dec 16, 2026
 *      Author: human
 *
 *  Interrupt handlers of the application
 *  The names must be exactly the same as in Startup/startup_stm32g431rbtx.s
 */

#include "Periph_Config.h"


/*
 *	SPI2 test data (random), sent when the blue button is pressed
 *	With PB15 connected to PB14, SPI2_RxData must be the same as SPI2_TxData
 */
static uint8_t SPI2_TxData[] = {0xCF, 0x76, 0x8C, 0x5A, 0xC7, 0x5E, 0x6C, 0xAE};
static uint8_t SPI2_RxData[sizeof(SPI2_TxData)];


/*
 *	@brief  EXTI line 10-15 interrupt handler, runs when the blue button is pressed
 *			Only starts the transfer, the data is sent in SPI2_IRQHandler.
 *			If a transfer is still in progress, the press is ignored (SPI_BUSY).
 */
void EXTI15_10_IRQHandler(void)
{
	if(READ_BIT(EXTI->PR1, EXTI_LINE_13) != 0U)
	{
		EXTI->PR1 = EXTI_LINE_13;			/* Clear the pending flag (write 1) */
		SPI_TransmitReceive_IT(&SPI2_Handle, SPI2_TxData, SPI2_RxData, sizeof(SPI2_TxData));
	}
}

/*
 *	@brief  SPI2 interrupt handler, called by the CPU when TXE or RXNE generates an interrupt
 */
void SPI2_IRQHandler(void)
{
	SPI_IRQHandler(&SPI2_Handle);
}

/*
 *	@brief  USART2 interrupt handler, called by the CPU when TXE or TC generates an interrupt
 */
void USART2_IRQHandler(void)
{
	UART_IRQHandler(&USART2_Handle);
}
