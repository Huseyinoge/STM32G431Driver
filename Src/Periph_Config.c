/*
 * Periph_Config.c
 *
 *  Created on: Dec 16, 2026
 *      Author: human
 *
 *  Configuration structures of the peripherals (definitions)
 *  Every structure defined here must be declared with "extern" in Periph_Config.h
 */

#include "Periph_Config.h"


/*
 *	SPI2 Pins : PB13 = SCK, PB14 = MISO, PB15 = MOSI
 *	SPI2 is AF5 on these pins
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


/*
 *	USART2 Pins : PA2 = TX, PA3 = RX (connected to the ST-LINK virtual COM port on the board)
 *	USART2 is AF7 on these pins
 */

GPIO_InitTypeDef_t USART2_GPIO_Config =
{
	.pinNumber = GPIO_PIN_2 | GPIO_PIN_3,
	.Mode      = GPIO_MODE_AF,
	.Otype     = GPIO_OTYPE_PP,
	.PuPd      = GPIO_PUPD_PULLUP,				/* The line is 1 when idle */
	.Speed     = GPIO_SPEED_LOW,
	.Alternate = GPIO_AF7
};


/*
 *	USART2 TX copy : PB3 (AF7), only for the logic analyzer
 *	PA2 and PA3 go only to the ST-LINK by default, they are not on the board connectors (UM2505 7.6.5).
 *	PB3 = CN10 pin 31 / D3 : the same TX signal can be measured there.
 */

GPIO_InitTypeDef_t USART2_TxProbe_GPIO_Config =
{
	.pinNumber = GPIO_PIN_3,
	.Mode      = GPIO_MODE_AF,
	.Otype     = GPIO_OTYPE_PP,
	.PuPd      = GPIO_PUPD_NOPULL,
	.Speed     = GPIO_SPEED_LOW,
	.Alternate = GPIO_AF7
};


/*
 *	USART2 : asynchronous, 115200 baud, 8 data bits, no parity, 1 stop bit (8N1)
 */

UART_HandleTypeDef_t USART2_Handle =
{
	.Instance = USART2,
	.Init =
	{
		.BaudRate      = 115200U,
		.Mode          = UART_MODE_TX_RX,
		.WordLength    = UART_WORDLENGTH_8BIT,
		.Parity        = UART_PARITY_NONE,
		.OverSampling  = UART_OVERSAMPLING_16,
		.StopBits      = UART_STOPBITS_1,
		.HwFlowControl = UART_HWCONTROL_NONE,
		.ClockMode     = USART_CLOCK_DISABLE
	}
};


/*
 *	Blue Button : PC13, 1 when pressed (pull-down is on the board)
 */

GPIO_InitTypeDef_t Button_GPIO_Config =
{
	.pinNumber = GPIO_PIN_13,
	.Mode      = GPIO_MODE_INPUT,
	.PuPd      = GPIO_PUPD_NOPULL
};

EXTI_InitTypeDef_t Button_EXTI_Config =
{
	.pinNumber  = EXTI_LINE_13,
	.PortSource = EXTI_PORT_GPIOC,
	.Mode       = EXTI_MODE_INTERRUPT,
	.Trigger    = EXTI_TRIGGER_RISING
};
