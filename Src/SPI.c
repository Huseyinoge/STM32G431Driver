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
  *         The SPI is disabled while it is configured and enabled (SPE = 1) at the end.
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
	CLEAR_BIT(SPIx->CR1, SPI_CR1_SPE);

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

	/* 4- Enable the SPI (last) */
	SET_BIT(SPIx->CR1, SPI_CR1_SPE);
}
