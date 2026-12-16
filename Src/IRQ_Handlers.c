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
 *	@brief  SPI2 interrupt handler, called by the CPU when TXE or RXNE generates an interrupt
 */
void SPI2_IRQHandler(void)
{
	SPI_IRQHandler(&SPI2_Handle);
}
