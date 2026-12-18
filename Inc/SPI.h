/*
 * SPI.h
 *
 *  Created on: Dec 13, 2026
 *      Author: human
 */

#ifndef SPI_H_
#define SPI_H_

#include "stm32g431xx.h"


/*
 *	@def_group SPI_Modes
 *	RM0440 42.9.1 SPIx_CR1 : MSTR (bit 2)
 */

#define SPI_MODE_SLAVE						(0x0U)					/*!< Slave */
#define SPI_MODE_MASTER						(0x1U << 2U)			/*!< Master */


/*
 *	@def_group SPI_Bus_Configurations
 *	RM0440 42.9.1 SPIx_CR1 : BIDIMODE (bit 15), RXONLY (bit 10)
 */

#define SPI_BUS_FULL_DUPLEX					(0x0U)					/*!< 2 data lines, send and receive (MOSI + MISO) */
#define SPI_BUS_HALF_DUPLEX					(0x1U << 15U)			/*!< 1 bidirectional data line */
#define SPI_BUS_SIMPLEX_RX					(0x1U << 10U)			/*!< Receive only */


/*
 *	@def_group SPI_BaudRate_Prescalers
 *	RM0440 42.9.1 SPIx_CR1 : BR[2:0] (bits 5:3), SCK = fPCLK / prescaler
 */

#define SPI_BAUDRATE_DIV2					(0x0U << 3U)			/*!< fPCLK / 2 */
#define SPI_BAUDRATE_DIV4					(0x1U << 3U)			/*!< fPCLK / 4 */
#define SPI_BAUDRATE_DIV8					(0x2U << 3U)			/*!< fPCLK / 8 */
#define SPI_BAUDRATE_DIV16					(0x3U << 3U)			/*!< fPCLK / 16 */
#define SPI_BAUDRATE_DIV32					(0x4U << 3U)			/*!< fPCLK / 32 */
#define SPI_BAUDRATE_DIV64					(0x5U << 3U)			/*!< fPCLK / 64 */
#define SPI_BAUDRATE_DIV128					(0x6U << 3U)			/*!< fPCLK / 128 */
#define SPI_BAUDRATE_DIV256					(0x7U << 3U)			/*!< fPCLK / 256 */


/*
 *	@def_group SPI_CPOL
 *	RM0440 42.9.1 SPIx_CR1 : CPOL (bit 1)
 */

#define SPI_CPOL_LOW						(0x0U)					/*!< SCK is 0 when idle */
#define SPI_CPOL_HIGH						(0x1U << 1U)			/*!< SCK is 1 when idle */


/*
 *	@def_group SPI_CPHA
 *	RM0440 42.9.1 SPIx_CR1 : CPHA (bit 0)
 */

#define SPI_CPHA_1EDGE						(0x0U)					/*!< Data is sampled on the first clock edge */
#define SPI_CPHA_2EDGE						(0x1U)					/*!< Data is sampled on the second clock edge */


/*
 *	@def_group SPI_First_Bit
 *	RM0440 42.9.1 SPIx_CR1 : LSBFIRST (bit 7)
 */

#define SPI_FIRSTBIT_MSB					(0x0U)					/*!< Most significant bit first */
#define SPI_FIRSTBIT_LSB					(0x1U << 7U)			/*!< Least significant bit first */


/*
 *	@def_group SPI_SSM
 *	RM0440 42.9.1 SPIx_CR1 : SSM (bit 9)
 */

#define SPI_SSM_DISABLE						(0x0U)					/*!< NSS is controlled by the NSS pin (hardware) */
#define SPI_SSM_ENABLE						(0x1U << 9U)			/*!< NSS is controlled by software */


/*
 *	@def_group SPI_Data_Sizes
 *	RM0440 42.9.2 SPIx_CR2 : DS[3:0] (bits 11:8)
 */

#define SPI_DATASIZE_4BIT					(0x3U << 8U)			/*!< 4-bit */
#define SPI_DATASIZE_5BIT					(0x4U << 8U)			/*!< 5-bit */
#define SPI_DATASIZE_6BIT					(0x5U << 8U)			/*!< 6-bit */
#define SPI_DATASIZE_7BIT					(0x6U << 8U)			/*!< 7-bit */
#define SPI_DATASIZE_8BIT					(0x7U << 8U)			/*!< 8-bit */
#define SPI_DATASIZE_9BIT					(0x8U << 8U)			/*!< 9-bit */
#define SPI_DATASIZE_10BIT					(0x9U << 8U)			/*!< 10-bit */
#define SPI_DATASIZE_11BIT					(0xAU << 8U)			/*!< 11-bit */
#define SPI_DATASIZE_12BIT					(0xBU << 8U)			/*!< 12-bit */
#define SPI_DATASIZE_13BIT					(0xCU << 8U)			/*!< 13-bit */
#define SPI_DATASIZE_14BIT					(0xDU << 8U)			/*!< 14-bit */
#define SPI_DATASIZE_15BIT					(0xEU << 8U)			/*!< 15-bit */
#define SPI_DATASIZE_16BIT					(0xFU << 8U)			/*!< 16-bit */


/*
 *	SPIx Register Bit Definitions (used inside the driver)
 *	RM0440 42.9.1 SPIx_CR1, 42.9.2 SPIx_CR2
 */

#define SPI_CR1_SPE						(0x1U << 6U)		/*!< SPI enable                                   */
#define SPI_CR1_SSI						(0x1U << 8U)		/*!< Internal slave select (used when SSM = 1)    */
#define SPI_CR2_SSOE					(0x1U << 2U)		/*!< NSS output enable (master, hardware NSS)     */
#define SPI_CR2_RXNEIE					(0x1U << 6U)		/*!< Interrupt when RXNE = 1                      */
#define SPI_CR2_TXEIE					(0x1U << 7U)		/*!< Interrupt when TXE = 1                       */
#define SPI_CR2_FRXTH					(0x1U << 12U)		/*!< RXNE is set when 8 bits are in the Rx FIFO   */

/*
 *	SPIx_SR Bit Definitions
 *	RM0440 42.9.3 SPIx_SR (Address Offset = 0x08)
 */

#define SPI_SR_RXNE						(0x1U << 0U)		/*!< Rx FIFO is not empty                         */
#define SPI_SR_TXE						(0x1U << 1U)		/*!< Tx FIFO has room for new data                */
#define SPI_SR_OVR						(0x1U << 6U)		/*!< Overrun: received data was lost              */
#define SPI_SR_BSY						(0x1U << 7U)		/*!< SPI is busy with a transfer                  */
#define SPI_SR_FRLVL					(0x3U << 9U)		/*!< Rx FIFO level, 0 = empty                     */
#define SPI_SR_FTLVL					(0x3U << 11U)		/*!< Tx FIFO level, 0 = empty                     */


/*
 *	SPIx_DR Access Macros
 *	The access size selects how many bytes go into / come out of the FIFO:
 *	8-bit access = 1 byte, 16-bit access = 2 bytes.
 */

#define SPI_DR_OFFSET					(0x0CU)

#define SPI_DR_8BIT(__SPIx__)			(*(__IO uint8_t  *)((uint32_t)(__SPIx__) + SPI_DR_OFFSET))
#define SPI_DR_16BIT(__SPIx__)			(*(__IO uint16_t *)((uint32_t)(__SPIx__) + SPI_DR_OFFSET))


/*
 *	Dummy frame, sent by SPI_ReceiveData() to generate the clock
 */

#define SPI_DUMMY_DATA					(0xFFFFU)


/*
 *	SPI User Configuration Structure
 *
 */

typedef struct
{
	uint32_t Mode;			/*!< Master or slave                  @def_group SPI_Modes               CR1 */
	uint32_t BusConfig;		/*!< Data line usage                  @def_group SPI_Bus_Configurations  CR1 */
	uint32_t BaudRate;		/*!< SCK speed                        @def_group SPI_BaudRate_Prescalers CR1 */
	uint32_t CPOL;			/*!< Clock polarity                   @def_group SPI_CPOL                CR1 */
	uint32_t CPHA;			/*!< Clock phase                      @def_group SPI_CPHA                CR1 */
	uint32_t FirstBit;		/*!< Bit order                        @def_group SPI_First_Bit           CR1 */
	uint32_t SSM;			/*!< Slave select management          @def_group SPI_SSM                 CR1 */
	uint32_t DataSize;		/*!< Bits per frame                   @def_group SPI_Data_Sizes          CR2 */

}SPI_InitTypeDef_t;





/*
 *	SPI Function Status
 *
 */

typedef enum
{
	SPI_OK    = 0x0U,		/*!< Transfer started                                  */
	SPI_BUSY  = 0x1U,		/*!< The previous interrupt transfer is not finished   */
	SPI_ERROR = 0x2U		/*!< Size is 0, or odd while the data size is > 8 bits */

}SPI_Status_t;


typedef struct SPI_Handle_s
{
	SPI_TypeDef_t *Instance;
	SPI_InitTypeDef_t Init;

								/* Used by the interrupt transfer, do not write them in the application */
	uint8_t *pTxData;			/*!< Next data to send, 0 : dummy data is sent            */
	uint8_t *pRxData;			/*!< Next address to store, 0 : received data is discarded */
	__IO uint16_t Remaining;	/*!< Number of bytes that are not received yet            */
	__IO uint8_t Busy;			/*!< 1 : interrupt transfer is in progress                */

	/* Selected in SPI_TransmitReceive_IT() according to the data size, called in SPI_IRQHandler() */
	void (*TxISRFunction)(struct SPI_Handle_s *SPI_Handle);		/*!< TXE  : sends one frame */
	void (*RxISRFunction)(struct SPI_Handle_s *SPI_Handle);		/*!< RXNE : reads one frame */

}SPI_HandleTypeDef_t;


/*
 *	SPI Driver Function Prototypes
 *
 */

void SPI_Init(SPI_HandleTypeDef_t *SPI_Handle);
void SPI_PeriphCmd(SPI_HandleTypeDef_t *SPI_Handle, FunctionalState_t stateOfSPI);
void SPI_TransmitData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData);
void SPI_ReceiveData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData);
void SPI_TransmitReceive(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pTxData, uint8_t *pRxData, uint16_t sizeOfData);

SPI_Status_t SPI_TransmitReceive_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pTxData, uint8_t *pRxData, uint16_t sizeOfData);
void SPI_IRQHandler(SPI_HandleTypeDef_t *SPI_Handle);


#endif /* SPI_H_ */
