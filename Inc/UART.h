/*
 * UART.h
 *
 *  Created on: Dec 19, 2026
 *      Author: human
 *
 *  Ref. : RM0440 Rev 9, Section 40.8 "USART registers"
 */

#ifndef UART_H_
#define UART_H_

#include "stm32g431xx.h"


/*
 *	@def_group UART_Modes
 *	RM0440 40.8.2 USARTx_CR1 : RE (bit 2), TE (bit 3)
 */

#define UART_MODE_RX						(0x1U << 2U)			/*!< Receive only */
#define UART_MODE_TX						(0x1U << 3U)			/*!< Transmit only */
#define UART_MODE_TX_RX						(0x3U << 2U)			/*!< Transmit and receive */


/*
 *	@def_group UART_Word_Lengths
 *	RM0440 40.8.2 USARTx_CR1 : M1 (bit 28), M0 (bit 12)
 *
 *	The parity bit is counted in the word length:
 *	8 data bits + parity -> UART_WORDLENGTH_9BIT
 */

#define UART_WORDLENGTH_7BIT				(0x1U << 28U)			/*!< 7-bit */
#define UART_WORDLENGTH_8BIT				(0x0U)					/*!< 8-bit */
#define UART_WORDLENGTH_9BIT				(0x1U << 12U)			/*!< 9-bit */


/*
 *	@def_group UART_Parity
 *	RM0440 40.8.2 USARTx_CR1 : PCE (bit 10), PS (bit 9)
 */

#define UART_PARITY_NONE					(0x0U)					/*!< No parity */
#define UART_PARITY_EVEN					(0x1U << 10U)			/*!< Even parity (PCE = 1, PS = 0) */
#define UART_PARITY_ODD						(0x3U << 9U)			/*!< Odd parity  (PCE = 1, PS = 1) */


/*
 *	@def_group UART_Over_Sampling
 *	RM0440 40.8.2 USARTx_CR1 : OVER8 (bit 15)
 */

#define UART_OVERSAMPLING_16				(0x0U)					/*!< 16 samples per bit, more tolerant to clock error */
#define UART_OVERSAMPLING_8					(0x1U << 15U)			/*!< 8 samples per bit, allows higher baud rates */


/*
 *	@def_group UART_Stop_Bits
 *	RM0440 40.8.3 USARTx_CR2 : STOP[1:0] (bits 13:12)
 */

#define UART_STOPBITS_1						(0x0U)					/*!< 1 stop bit */
#define UART_STOPBITS_2						(0x2U << 12U)			/*!< 2 stop bits */


/*
 *	@def_group UART_HW_Flow_Control
 *	RM0440 40.8.4 USARTx_CR3 : RTSE (bit 8), CTSE (bit 9)
 */

#define UART_HWCONTROL_NONE					(0x0U)					/*!< RTS and CTS pins are not used */
#define UART_HWCONTROL_RTS					(0x1U << 8U)			/*!< RTS output */
#define UART_HWCONTROL_CTS					(0x1U << 9U)			/*!< CTS input */
#define UART_HWCONTROL_RTS_CTS				(0x3U << 8U)			/*!< RTS and CTS */


/*
 *	@def_group USART_Clock_Modes
 *	RM0440 40.8.3 USARTx_CR2 : CLKEN (bit 11)
 *
 *	Synchronous mode : USART1, USART2 and USART3 only, not available on UART4
 */

#define USART_CLOCK_DISABLE					(0x0U)					/*!< Asynchronous (UART), CK pin is not used */
#define USART_CLOCK_ENABLE					(0x1U << 11U)			/*!< Synchronous master (USART), clock on the CK pin */


/*
 *	@def_group USART_CPOL
 *	RM0440 40.8.3 USARTx_CR2 : CPOL (bit 10), used only in synchronous mode
 */

#define USART_CPOL_LOW						(0x0U)					/*!< CK is 0 when idle */
#define USART_CPOL_HIGH						(0x1U << 10U)			/*!< CK is 1 when idle */


/*
 *	@def_group USART_CPHA
 *	RM0440 40.8.3 USARTx_CR2 : CPHA (bit 9), used only in synchronous mode
 */

#define USART_CPHA_1EDGE					(0x0U)					/*!< Data is sampled on the first clock edge */
#define USART_CPHA_2EDGE					(0x1U << 9U)			/*!< Data is sampled on the second clock edge */


/*
 *	@def_group USART_Last_Bit_Clock
 *	RM0440 40.8.3 USARTx_CR2 : LBCL (bit 8), used only in synchronous mode
 */

#define USART_LASTBIT_DISABLE				(0x0U)					/*!< No clock pulse for the last data bit */
#define USART_LASTBIT_ENABLE				(0x1U << 8U)			/*!< Clock pulse for the last data bit */


/*
 *	USARTx Register Bit Definitions (used inside the driver)
 *	RM0440 40.8.2 USARTx_CR1
 */

#define USART_CR1_UE						(0x1U << 0U)			/*!< USART enable */
#define USART_CR1_TCIE						(0x1U << 6U)			/*!< TC interrupt enable */
#define USART_CR1_TXEIE						(0x1U << 7U)			/*!< TXE interrupt enable */


/*
 *	RM0440 40.8.10 USARTx_ISR (FIFO mode disabled)
 */

#define USART_ISR_PE						(0x1U << 0U)			/*!< Parity error : the byte in RDR has a wrong parity bit */
#define USART_ISR_RXNE						(0x1U << 5U)			/*!< Read data register not empty : RDR can be read */
#define USART_ISR_TC						(0x1U << 6U)			/*!< Transmission complete : the last frame has left the line */
#define USART_ISR_TXE						(0x1U << 7U)			/*!< Transmit data register empty : TDR can be written */


/*
 *	RM0440 40.8.11 USARTx_ICR : a flag is cleared by writing 1 to its bit
 */

#define USART_ICR_PECF						(0x1U << 0U)			/*!< Parity error clear flag : clears PE in ISR */


/*
 *	UART / USART User Configuration Structure
 *
 */

typedef struct
{
	uint32_t BaudRate;		/*!< Bits per second, e.g. 115200                                     BRR */
	uint32_t Mode;			/*!< Transmit and / or receive        @def_group UART_Modes           CR1 */
	uint32_t WordLength;	/*!< Bits per frame, parity included  @def_group UART_Word_Lengths    CR1 */
	uint32_t Parity;		/*!< Parity bit                       @def_group UART_Parity          CR1 */
	uint32_t OverSampling;	/*!< Samples per bit                  @def_group UART_Over_Sampling   CR1 */
	uint32_t StopBits;		/*!< Number of stop bits              @def_group UART_Stop_Bits       CR2 */
	uint32_t HwFlowControl;	/*!< RTS / CTS usage                  @def_group UART_HW_Flow_Control CR3 */

	/* Synchronous mode only (USART), can be left out for UART : 0 = asynchronous */
	uint32_t ClockMode;		/*!< Asynchronous or synchronous      @def_group USART_Clock_Modes    CR2 */
	uint32_t CPOL;			/*!< Clock polarity                   @def_group USART_CPOL           CR2 */
	uint32_t CPHA;			/*!< Clock phase                      @def_group USART_CPHA           CR2 */
	uint32_t LastBit;		/*!< Clock pulse of the last data bit @def_group USART_Last_Bit_Clock CR2 */

}UART_InitTypeDef_t;


/*
 *	UART / USART Handle Structure
 *
 */

typedef struct __USART_HandleTypedef_t
{
	USART_TypeDef_t *Instance;		/*!< USART1, USART2, USART3 or UART4                        */
	UART_InitTypeDef_t Init;		/*!< User configuration           @ref UART_InitTypeDef_t   */

	/* Interrupt transmission (filled by the driver, must not be changed by the user) */
	uint8_t *pTxData;				/*!< Address of the next data to send                       */
	__IO uint16_t TxRemaining;		/*!< Number of frames left                                  */
	__IO uint8_t TxBusy;			/*!< 1 : a transmission is in progress                      */
	void (*TxISR_Function)(struct __USART_HandleTypedef_t *UART_Handle);	/*!< Writes one frame to TDR */

}UART_HandleTypeDef_t;


/*
 *	UART Status (return value of the driver functions)
 *
 */

typedef enum
{
	UART_OK				= 0x00U,		/*!< No error */
	UART_ERROR_PARITY	= 0x01U,		/*!< At least one byte was received with a wrong parity bit */
	UART_BUSY			= 0x02U			/*!< The previous interrupt transmission is not finished */

}UART_Status_t;


/*
 *	UART Driver Function Prototypes
 *
 */

void UART_Init(UART_HandleTypeDef_t *UART_Handle);
void UART_PeriphCmd(UART_HandleTypeDef_t *UART_Handle, FunctionalState_t stateOfUART);
void UART_TransmitData(UART_HandleTypeDef_t *UART_Handle, uint8_t *pData, uint16_t sizeOfData);
UART_Status_t UART_ReceiveData(UART_HandleTypeDef_t *UART_Handle, uint8_t *pBuffer, uint16_t sizeOfData);
UART_Status_t UART_TransmitData_IT(UART_HandleTypeDef_t *UART_Handle, uint8_t *pData, uint16_t sizeOfData);
void UART_IRQHandler(UART_HandleTypeDef_t *UART_Handle);





#endif /* UART_H_ */
