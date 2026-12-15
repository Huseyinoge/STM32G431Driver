/*
 * Periph_Config.h
 *
 *  Created on: Dec 15, 2026
 *      Author: human
 *
 *  Configuration structures of the peripherals used in main.c
 *
 *  Note : variables are defined in this file, so include it only in main.c.
 *         Including it in a second .c file gives a "multiple definition" error.
 */

#ifndef PERIPH_CONFIG_H_
#define PERIPH_CONFIG_H_

#include "stm32g431xx.h"


/*
 *	SPI2 Pins : PB13 = SCK, PB14 = MISO, PB15 = MOSI
 *	AF5 : check the "Alternate function" table in the STM32G431 datasheet
 */

GPIO_InitTypeDef_t SPI2_GPIO_Config =
{
	.pinNumber = GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
	.Mode      = GPIO_MODE_AF,
	.Otype     = GPIO_OTYPE_PP,
	.PuPd      = GPIO_PUPD_NOPULL,
	.Speed     = GPIO_SPEED_HIGH,
	.Alternate = GPIO_AF5
};


/*
 *	SPI2 : master, 1 MHz, mode 0 (CPOL = 0, CPHA = 0), 8-bit, MSB first
 */

SPI_HandleTypeDef_t SPI2_Handle =
{
	.Instance = SPI2,
	.Init =
	{
		.Mode      = SPI_MODE_MASTER,
		.BusConfig = SPI_BUS_FULL_DUPLEX,
		.BaudRate  = SPI_BAUDRATE_DIV16,		/* 16 MHz / 16 = 1 MHz */
		.CPOL      = SPI_CPOL_LOW,
		.CPHA      = SPI_CPHA_1EDGE,
		.FirstBit  = SPI_FIRSTBIT_MSB,
		.SSM       = SPI_SSM_ENABLE,			/* Chip select is driven by software */
		.DataSize  = SPI_DATASIZE_8BIT
	}
};


#endif /* PERIPH_CONFIG_H_ */
