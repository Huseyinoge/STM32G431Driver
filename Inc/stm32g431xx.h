/*
 * stm32g431xx.h
 *
 *  Created on: Nov 9, 2026
 *      Author: human
 *
 *  Target : STM32G431RBT6 (NUCLEO-G431RB)
 *  Ref.   : RM0440 Rev 9, Section 2.2 "Memory organization",
 *           Table 3 "Memory map and peripheral register boundary addresses"
 *
 *  Notes (STM32F407 -> STM32G431 port):
 *   - GPIO ports moved from AHB1 (0x4002 0000) to AHB2 (0x4800 0000).
 *   - SYSCFG/EXTI/TIM1/TIM8/USART1 have different offsets inside APB2.
 *   - I2C3 moved to 0x4000 7800.
 *   - UART5, USART6 and SPI4 do not exist on STM32G431xx.
 *   - SRAM is much smaller: SRAM1 16 KB + SRAM2 6 KB + CCM SRAM 10 KB.
 */

#ifndef STM32G431XX_H_
#define STM32G431XX_H_

#include <stdint.h>
#include <stddef.h>

#define __IO							volatile

/*
 *  Bit Manipulation Macros
 *
 */

#define SET_BIT(REG, BIT)				((REG) |=  (BIT))
#define CLEAR_BIT(REG, BIT)				((REG) &= ~(BIT))
#define READ_BIT(REG, BIT)				((REG) &   (BIT))
#define UNUSED(x)						((void)(x))


/*
 *  Enable / Disable State
 *
 */

typedef enum
{
	DISABLE = 0x0U,
	ENABLE  = !DISABLE

}FunctionalState_t;






/*
 *  Memory Base Address
 *
 */

#define FLASH_BASE_ADDR 				(0x08000000UL)							/* Flash Base Address (128 KB) */
#define SRAM1_BASE_ADDR					(0x20000000UL) 						    /* SRAM1 Base Address 16 KB */
#define SRAM2_BASE_ADDR					(0x20004000UL)  						/* SRAM2 Base Address 6 KB */
#define CCMSRAM_BASE_ADDR				(0x10000000UL)  						/* CCM SRAM Base Address 10 KB (aliased at 0x20005800) */

/*
 *  Peripheral Base Address
 *
 */

#define PERIPH_BASE_ADDR                 (0x40000000UL) 						/* Base Address for All peripherals */
#define APB1_BASE_ADDR					  PERIPH_BASE_ADDR   					/* APB1 Bus Domain Base Address */
#define APB2_BASE_ADDR	                 (PERIPH_BASE_ADDR + 0x00010000UL) 	    /* APB2 Bus Domain Base Address */
#define AHB1_BASE_ADDR	                 (PERIPH_BASE_ADDR + 0x00020000UL)      /* AHB1 Bus Domain Base Address */
#define AHB2_BASE_ADDR	                 (PERIPH_BASE_ADDR + 0x08000000UL)      /* AHB2 Bus Domain Base Address (0x4800 0000) */

/*
 *	APB1 Peripherals Base Address
 *
 */

#define TIM2_BASE_ADDR                   (APB1_BASE_ADDR + 0x0000UL)			/* Timer 2 Base Address */
#define TIM3_BASE_ADDR                   (APB1_BASE_ADDR + 0x0400UL)			/* Timer 3 Base Address */
#define TIM4_BASE_ADDR                   (APB1_BASE_ADDR + 0x0800UL)			/* Timer 4 Base Address */
#define TIM6_BASE_ADDR                   (APB1_BASE_ADDR + 0x1000UL)			/* Timer 6 Base Address */
#define TIM7_BASE_ADDR                   (APB1_BASE_ADDR + 0x1400UL)			/* Timer 7 Base Address */

#define SPI2_BASE_ADDR					 (APB1_BASE_ADDR + 0x3800UL)			/* SPI 2 Base Address */
#define SPI3_BASE_ADDR					 (APB1_BASE_ADDR + 0x3C00UL)			/* SPI 3 Base Address */

#define USART2_BASE_ADDR                 (APB1_BASE_ADDR + 0x4400UL)            /* USART 2 Base Address */
#define USART3_BASE_ADDR                 (APB1_BASE_ADDR + 0x4800UL)            /* USART 3 Base Address */

#define UART4_BASE_ADDR                  (APB1_BASE_ADDR + 0x4C00UL)            /* UART 4 Base Address */
/* UART5 is not available on STM32G431xx */

#define I2C1_BASE_ADDR                   (APB1_BASE_ADDR + 0x5400UL)            /* I2C 1  Base Address */
#define I2C2_BASE_ADDR                   (APB1_BASE_ADDR + 0x5800UL)            /* I2C 2  Base Address */
#define I2C3_BASE_ADDR                   (APB1_BASE_ADDR + 0x7800UL)            /* I2C 3  Base Address */

#define LPUART1_BASE_ADDR                (APB1_BASE_ADDR + 0x8000UL)            /* LPUART 1 Base Address */

/*
 *	APB2 Peripherals Base Address
 *
 */

#define SYSCFG_BASE_ADDR				   (APB2_BASE_ADDR + 0x0000UL)			  /* SYSCFG Base Address */
#define EXTI_BASE_ADDR				       (APB2_BASE_ADDR + 0x0400UL)			  /* EXTI Base Address */

#define TIM1_BASE_ADDR                     (APB2_BASE_ADDR + 0x2C00UL)			  /* Timer 1 Base Address */
#define SPI1_BASE_ADDR					   (APB2_BASE_ADDR + 0x3000UL)			  /* SPI 1 Base Address */
#define TIM8_BASE_ADDR                     (APB2_BASE_ADDR + 0x3400UL)			  /* Timer 8 Base Address */
#define USART1_BASE_ADDR                   (APB2_BASE_ADDR + 0x3800UL)            /* USART 1 Base Address */
/* SPI4 and USART6 are not available on STM32G431xx */

#define TIM15_BASE_ADDR                    (APB2_BASE_ADDR + 0x4000UL)			  /* Timer 15 Base Address */
#define TIM16_BASE_ADDR                    (APB2_BASE_ADDR + 0x4400UL)			  /* Timer 16 Base Address */
#define TIM17_BASE_ADDR                    (APB2_BASE_ADDR + 0x4800UL)			  /* Timer 17 Base Address */

/*
 *	Cortex-M4 Core Peripherals Base Address
 *
 */

#define NVIC_BASE_ADDR                     (0xE000E100UL)                         /* NVIC Base Address */

/*
 *	AHB1 Peripherals Base Address
 *
 */

#define RCC_BASE_ADDR                      (AHB1_BASE_ADDR + 0x1000UL)            /* RCC Base Address */
#define FLASH_INTF_BASE_ADDR               (AHB1_BASE_ADDR + 0x2000UL)            /* Flash Interface Registers Base Address */

/*
 *	AHB2 Peripherals Base Address
 *	(STM32G431RB LQFP64 has GPIOA, B, C, D(PD2), F(PF0/PF1) and G(PG10) pins)
 */

#define GPIOA_BASE_ADDR                    (AHB2_BASE_ADDR + 0x0000UL)            /* GPIO A Base Address */
#define GPIOB_BASE_ADDR                    (AHB2_BASE_ADDR + 0x0400UL)            /* GPIO B Base Address */
#define GPIOC_BASE_ADDR                    (AHB2_BASE_ADDR + 0x0800UL)            /* GPIO C Base Address */
#define GPIOD_BASE_ADDR                    (AHB2_BASE_ADDR + 0x0C00UL)            /* GPIO D Base Address */
#define GPIOE_BASE_ADDR                    (AHB2_BASE_ADDR + 0x1000UL)            /* GPIO E Base Address */
#define GPIOF_BASE_ADDR                    (AHB2_BASE_ADDR + 0x1400UL)            /* GPIO F Base Address */
#define GPIOG_BASE_ADDR                    (AHB2_BASE_ADDR + 0x1800UL)            /* GPIO G Base Address */



/*
 *	Peripheral Register Structures
 *
 */

/*
 *	GPIO Peripheral Register Structure

 */

typedef struct
{
	__IO uint32_t MODER;		/*!< GPIO port mode register                     Address Offset = 0x00 */
	__IO uint32_t OTYPER;		/*!< GPIO port output type register              Address Offset = 0x04 */
	__IO uint32_t OSPEEDR;		/*!< GPIO port output speed register             Address Offset = 0x08 */
	__IO uint32_t PUPDR;		/*!< GPIO port pull-up/pull-down register        Address Offset = 0x0C */
	__IO uint32_t IDR;			/*!< GPIO port input data register               Address Offset = 0x10 */
	__IO uint32_t ODR;			/*!< GPIO port output data register              Address Offset = 0x14 */
	__IO uint32_t BSRR;			/*!< GPIO port bit set/reset register            Address Offset = 0x18 */
	__IO uint32_t LCKR;			/*!< GPIO port configuration lock register       Address Offset = 0x1C */
	__IO uint32_t AFR[2];		/*!< GPIO alternate function low/high register   Address Offset = 0x20 - 0x24 (AFR[0] = AFRL, AFR[1] = AFRH) */
	__IO uint32_t BRR;			/*!< GPIO port bit reset register                Address Offset = 0x28 */

}GPIO_TypeDef_t;


/*
 *	RCC (Reset and Clock Control) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, Section 7.4 "RCC registers", Table 51 "RCC register map"
 */

typedef struct
{
	__IO uint32_t CR;			/*!< RCC clock control register                                        Address Offset = 0x00 */
	__IO uint32_t ICSCR;		/*!< RCC internal clock sources calibration register                   Address Offset = 0x04 */
	__IO uint32_t CFGR;			/*!< RCC clock configuration register                                  Address Offset = 0x08 */
	__IO uint32_t PLLCFGR;		/*!< RCC PLL configuration register                                    Address Offset = 0x0C */
	uint32_t      RESERVED0;	/*!< Reserved                                                          Address Offset = 0x10 */
	uint32_t      RESERVED1;	/*!< Reserved                                                          Address Offset = 0x14 */
	__IO uint32_t CIER;			/*!< RCC clock interrupt enable register                               Address Offset = 0x18 */
	__IO uint32_t CIFR;			/*!< RCC clock interrupt flag register                                 Address Offset = 0x1C */
	__IO uint32_t CICR;			/*!< RCC clock interrupt clear register                                Address Offset = 0x20 */
	uint32_t      RESERVED2;	/*!< Reserved                                                          Address Offset = 0x24 */
	__IO uint32_t AHB1RSTR;		/*!< RCC AHB1 peripheral reset register                                Address Offset = 0x28 */
	__IO uint32_t AHB2RSTR;		/*!< RCC AHB2 peripheral reset register                                Address Offset = 0x2C */
	__IO uint32_t AHB3RSTR;		/*!< RCC AHB3 peripheral reset register                                Address Offset = 0x30 */
	uint32_t      RESERVED3;	/*!< Reserved                                                          Address Offset = 0x34 */
	__IO uint32_t APB1RSTR1;	/*!< RCC APB1 peripheral reset register 1                              Address Offset = 0x38 */
	__IO uint32_t APB1RSTR2;	/*!< RCC APB1 peripheral reset register 2                              Address Offset = 0x3C */
	__IO uint32_t APB2RSTR;		/*!< RCC APB2 peripheral reset register                                Address Offset = 0x40 */
	uint32_t      RESERVED4;	/*!< Reserved                                                          Address Offset = 0x44 */
	__IO uint32_t AHB1ENR;		/*!< RCC AHB1 peripheral clock enable register                         Address Offset = 0x48 */
	__IO uint32_t AHB2ENR;		/*!< RCC AHB2 peripheral clock enable register (GPIOx clocks)          Address Offset = 0x4C */
	__IO uint32_t AHB3ENR;		/*!< RCC AHB3 peripheral clock enable register                         Address Offset = 0x50 */
	uint32_t      RESERVED5;	/*!< Reserved                                                          Address Offset = 0x54 */
	__IO uint32_t APB1ENR1;		/*!< RCC APB1 peripheral clock enable register 1                       Address Offset = 0x58 */
	__IO uint32_t APB1ENR2;		/*!< RCC APB1 peripheral clock enable register 2                       Address Offset = 0x5C */
	__IO uint32_t APB2ENR;		/*!< RCC APB2 peripheral clock enable register                         Address Offset = 0x60 */
	uint32_t      RESERVED6;	/*!< Reserved                                                          Address Offset = 0x64 */
	__IO uint32_t AHB1SMENR;	/*!< RCC AHB1 peripheral clocks enable in Sleep and Stop modes         Address Offset = 0x68 */
	__IO uint32_t AHB2SMENR;	/*!< RCC AHB2 peripheral clocks enable in Sleep and Stop modes         Address Offset = 0x6C */
	__IO uint32_t AHB3SMENR;	/*!< RCC AHB3 peripheral clocks enable in Sleep and Stop modes         Address Offset = 0x70 */
	uint32_t      RESERVED7;	/*!< Reserved                                                          Address Offset = 0x74 */
	__IO uint32_t APB1SMENR1;	/*!< RCC APB1 peripheral clocks enable in Sleep and Stop modes 1       Address Offset = 0x78 */
	__IO uint32_t APB1SMENR2;	/*!< RCC APB1 peripheral clocks enable in Sleep and Stop modes 2       Address Offset = 0x7C */
	__IO uint32_t APB2SMENR;	/*!< RCC APB2 peripheral clocks enable in Sleep and Stop modes         Address Offset = 0x80 */
	uint32_t      RESERVED8;	/*!< Reserved                                                          Address Offset = 0x84 */
	__IO uint32_t CCIPR;		/*!< RCC peripherals independent clock configuration register          Address Offset = 0x88 */
	uint32_t      RESERVED9;	/*!< Reserved                                                          Address Offset = 0x8C */
	__IO uint32_t BDCR;			/*!< RCC RTC domain control register                                   Address Offset = 0x90 */
	__IO uint32_t CSR;			/*!< RCC control/status register                                       Address Offset = 0x94 */
	__IO uint32_t CRRCR;		/*!< RCC clock recovery RC register                                    Address Offset = 0x98 */
	__IO uint32_t CCIPR2;		/*!< RCC peripherals independent clock configuration register 2        Address Offset = 0x9C */

}RCC_TypeDef_t;


/*
 *	SYSCFG (System Configuration Controller) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, Section 10.2 "SYSCFG registers", Table 61 "SYSCFG register map"
 */

typedef struct
{
	__IO uint32_t MEMRMP;		/*!< SYSCFG memory remap register                                       Address Offset = 0x00 */
	__IO uint32_t CFGR1;		/*!< SYSCFG configuration register 1                                    Address Offset = 0x04 */
	__IO uint32_t EXTICR[4];	/*!< SYSCFG external interrupt configuration register 1-4               Address Offset = 0x08 - 0x14 (EXTICR[0] = EXTICR1 ... EXTICR[3] = EXTICR4) */
	__IO uint32_t SCSR;			/*!< SYSCFG CCM SRAM control and status register                        Address Offset = 0x18 */
	__IO uint32_t CFGR2;		/*!< SYSCFG configuration register 2                                    Address Offset = 0x1C */
	__IO uint32_t SWPR;			/*!< SYSCFG CCM SRAM write protection register                          Address Offset = 0x20 */
	__IO uint32_t SKR;			/*!< SYSCFG CCM SRAM key register                                       Address Offset = 0x24 */

}SYSCFG_TypeDef_t;


/*
 *	EXTI (Extended Interrupts and Events Controller) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, Section 15.5 "EXTI registers", Table 102 "EXTI register map"
 *
 *	Register 1 group : line 0-31 (GPIO pins are line 0-15)
 *	Register 2 group : line 32-43
 */

typedef struct
{
	__IO uint32_t IMR1;			/*!< EXTI interrupt mask register 1                                     Address Offset = 0x00 */
	__IO uint32_t EMR1;			/*!< EXTI event mask register 1                                         Address Offset = 0x04 */
	__IO uint32_t RTSR1;		/*!< EXTI rising trigger selection register 1                           Address Offset = 0x08 */
	__IO uint32_t FTSR1;		/*!< EXTI falling trigger selection register 1                          Address Offset = 0x0C */
	__IO uint32_t SWIER1;		/*!< EXTI software interrupt event register 1                           Address Offset = 0x10 */
	__IO uint32_t PR1;			/*!< EXTI pending register 1 (cleared by writing 1)                     Address Offset = 0x14 */
	uint32_t      RESERVED0;	/*!< Reserved                                                           Address Offset = 0x18 */
	uint32_t      RESERVED1;	/*!< Reserved                                                           Address Offset = 0x1C */
	__IO uint32_t IMR2;			/*!< EXTI interrupt mask register 2                                     Address Offset = 0x20 */
	__IO uint32_t EMR2;			/*!< EXTI event mask register 2                                         Address Offset = 0x24 */
	__IO uint32_t RTSR2;		/*!< EXTI rising trigger selection register 2                           Address Offset = 0x28 */
	__IO uint32_t FTSR2;		/*!< EXTI falling trigger selection register 2                          Address Offset = 0x2C */
	__IO uint32_t SWIER2;		/*!< EXTI software interrupt event register 2                           Address Offset = 0x30 */
	__IO uint32_t PR2;			/*!< EXTI pending register 2 (cleared by writing 1)                     Address Offset = 0x34 */

}EXTI_TypeDef_t;


/*
 *	NVIC (Nested Vectored Interrupt Controller) Register Structure
 *	Ref. : PM0214 (Cortex-M4 programming manual), "NVIC register map"
 *
 *	IPR is byte accessed: IPR[IRQn]. STM32G4 implements only the upper 4 bits (priority 0-15),
 *	so the priority must be written as (priority << 4).
 */

typedef struct
{
	__IO uint32_t ISER[8];			/*!< Interrupt set-enable registers                                     Address Offset = 0x000 - 0x01C */
	uint32_t      RESERVED0[24];	/*!< Reserved                                                           Address Offset = 0x020 - 0x07C */
	__IO uint32_t ICER[8];			/*!< Interrupt clear-enable registers                                   Address Offset = 0x080 - 0x09C */
	uint32_t      RESERVED1[24];	/*!< Reserved                                                           Address Offset = 0x0A0 - 0x0FC */
	__IO uint32_t ISPR[8];			/*!< Interrupt set-pending registers                                    Address Offset = 0x100 - 0x11C */
	uint32_t      RESERVED2[24];	/*!< Reserved                                                           Address Offset = 0x120 - 0x17C */
	__IO uint32_t ICPR[8];			/*!< Interrupt clear-pending registers                                  Address Offset = 0x180 - 0x19C */
	uint32_t      RESERVED3[24];	/*!< Reserved                                                           Address Offset = 0x1A0 - 0x1FC */
	__IO uint32_t IABR[8];			/*!< Interrupt active bit registers                                     Address Offset = 0x200 - 0x21C */
	uint32_t      RESERVED4[56];	/*!< Reserved                                                           Address Offset = 0x220 - 0x2FC */
	__IO uint8_t  IPR[240];			/*!< Interrupt priority registers                                       Address Offset = 0x300 - 0x3EF */

}NVIC_TypeDef_t;


/*
 *	SPI (Serial Peripheral Interface) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, Section 42.9 "SPI and I2S registers", "SPI register map"
 *
 *	DR : the access size selects how many bytes are written to / read from the FIFO.
 *	     For 8-bit data use a byte access: *((__IO uint8_t *)&SPIx->DR)
 */

typedef struct
{
	__IO uint32_t CR1;			/*!< SPI control register 1                                             Address Offset = 0x00 */
	__IO uint32_t CR2;			/*!< SPI control register 2                                             Address Offset = 0x04 */
	__IO uint32_t SR;			/*!< SPI status register                                                Address Offset = 0x08 */
	__IO uint32_t DR;			/*!< SPI data register                                                  Address Offset = 0x0C */
	__IO uint32_t CRCPR;		/*!< SPI CRC polynomial register                                        Address Offset = 0x10 */
	__IO uint32_t RXCRCR;		/*!< SPI Rx CRC register                                                Address Offset = 0x14 */
	__IO uint32_t TXCRCR;		/*!< SPI Tx CRC register                                                Address Offset = 0x18 */
	__IO uint32_t I2SCFGR;		/*!< SPI/I2S configuration register                                     Address Offset = 0x1C */
	__IO uint32_t I2SPR;		/*!< SPI/I2S prescaler register                                         Address Offset = 0x20 */

}SPI_TypeDef_t;


/*
 *	USART (Universal Synchronous Asynchronous Receiver Transmitter) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, Section 40.8 "USART registers", Table 379 "USART register map"
 *
 *	Used by USART1, USART2, USART3 and UART4 (UART4 has no synchronous mode).
 *	Receive and transmit data have separate registers: RDR is read, TDR is written.
 */

typedef struct
{
	__IO uint32_t CR1;			/*!< USART control register 1                                            Address Offset = 0x00 */
	__IO uint32_t CR2;			/*!< USART control register 2                                            Address Offset = 0x04 */
	__IO uint32_t CR3;			/*!< USART control register 3                                            Address Offset = 0x08 */
	__IO uint32_t BRR;			/*!< USART baud rate register                                            Address Offset = 0x0C */
	__IO uint32_t GTPR;			/*!< USART guard time and prescaler register                             Address Offset = 0x10 */
	__IO uint32_t RTOR;			/*!< USART receiver timeout register                                     Address Offset = 0x14 */
	__IO uint32_t RQR;			/*!< USART request register                                              Address Offset = 0x18 */
	__IO uint32_t ISR;			/*!< USART interrupt and status register                                 Address Offset = 0x1C */
	__IO uint32_t ICR;			/*!< USART interrupt flag clear register (cleared by writing 1)          Address Offset = 0x20 */
	__IO uint32_t RDR;			/*!< USART receive data register                                         Address Offset = 0x24 */
	__IO uint32_t TDR;			/*!< USART transmit data register                                        Address Offset = 0x28 */
	__IO uint32_t PRESC;		/*!< USART prescaler register                                            Address Offset = 0x2C */

}USART_TypeDef_t;


/*
 *	I2C (Inter-Integrated Circuit) Peripheral Register Structure
 *	Ref. : RM0440 Rev 9, "I2C registers", "I2C register map"
 *
 *	Used by I2C1, I2C2 and I2C3.
 *	Receive and transmit data have separate registers: RXDR is read, TXDR is written.
 */

typedef struct
{
	__IO uint32_t CR1;			/*!< I2C control register 1                                                  Address Offset = 0x00 */
	__IO uint32_t CR2;			/*!< I2C control register 2 (slave address, byte count, START / STOP)        Address Offset = 0x04 */
	__IO uint32_t OAR1;			/*!< I2C own address 1 register                                              Address Offset = 0x08 */
	__IO uint32_t OAR2;			/*!< I2C own address 2 register                                              Address Offset = 0x0C */
	__IO uint32_t TIMINGR;		/*!< I2C timing register (SCL speed)                                         Address Offset = 0x10 */
	__IO uint32_t TIMEOUTR;		/*!< I2C timeout register                                                    Address Offset = 0x14 */
	__IO uint32_t ISR;			/*!< I2C interrupt and status register                                       Address Offset = 0x18 */
	__IO uint32_t ICR;			/*!< I2C interrupt flag clear register (cleared by writing 1)                Address Offset = 0x1C */
	__IO uint32_t PECR;			/*!< I2C packet error checking register                                      Address Offset = 0x20 */
	__IO uint32_t RXDR;			/*!< I2C receive data register                                               Address Offset = 0x24 */
	__IO uint32_t TXDR;			/*!< I2C transmit data register                                              Address Offset = 0x28 */

}I2C_TypeDef_t;


/*
 *	Interrupt Numbers (position in the vector table)
 *	Ref. : RM0440 Rev 9, Section 14 "NVIC", Table 100 "STM32G4 series vector table"
 *
 *	The names match the handlers in the startup file: TIM2_IRQn -> TIM2_IRQHandler
 */

typedef enum
{
	WWDG_IRQn             = 0,		/*!< Window Watchdog                 */
	PVD_PVM_IRQn          = 1,		/*!< PVD through EXTI line detection */
	RTC_TAMP_CSS_LSE_IRQn = 2,		/*!< RTC_TAMP_CSS_LSE                */
	RTC_WKUP_IRQn         = 3,		/*!< RTC Wakeup timer                */
	FLASH_IRQn            = 4,		/*!< FLASH                           */
	RCC_IRQn              = 5,		/*!< RCC                             */
	EXTI0_IRQn            = 6,		/*!< EXTI Line0                      */
	EXTI1_IRQn            = 7,		/*!< EXTI Line1                      */
	EXTI2_IRQn            = 8,		/*!< EXTI Line2                      */
	EXTI3_IRQn            = 9,		/*!< EXTI Line3                      */
	EXTI4_IRQn            = 10,		/*!< EXTI Line4                      */
	DMA1_CH1_IRQn         = 11,		/*!< DMA1 channel 1                  */
	DMA1_CH2_IRQn         = 12,		/*!< DMA1 channel 2                  */
	DMA1_CH3_IRQn         = 13,		/*!< DMA1 channel 3                  */
	DMA1_CH4_IRQn         = 14,		/*!< DMA1 channel 4                  */
	DMA1_CH5_IRQn         = 15,		/*!< DMA1 channel 5                  */
	DMA1_CH6_IRQn         = 16,		/*!< DMA1 channel 6                  */
	ADC1_2_IRQn           = 18,		/*!< ADC1 and ADC2                   */
	USB_HP_IRQn           = 19,		/*!< USB_HP                          */
	USB_LP_IRQn           = 20,		/*!< USB_LP                          */
	FDCAN1_IT0_IRQn       = 21,		/*!< FDCAN1 interrupt 0              */
	FDCAN1_IT1_IRQn       = 22,		/*!< FDCAN1 interrupt 1              */
	EXTI9_5_IRQn          = 23,		/*!< EXTI9_5                         */
	TIM1_BRK_TIM15_IRQn   = 24,		/*!< TIM1_BRK_TIM15                  */
	TIM1_UP_TIM16_IRQn    = 25,		/*!< TIM1_UP_TIM16                   */
	TIM1_TRG_COM_IRQn     = 26,		/*!< TIM1_TRG_COM                    */
	TIM1_CC_IRQn          = 27,		/*!< TIM1 capture compare            */
	TIM2_IRQn             = 28,		/*!< TIM2                            */
	TIM3_IRQn             = 29,		/*!< TIM3                            */
	TIM4_IRQn             = 30,		/*!< TIM4                            */
	I2C1_EV_IRQn          = 31,		/*!< I2C1_EV                         */
	I2C1_ER_IRQn          = 32,		/*!< I2C1_ER                         */
	I2C2_EV_IRQn          = 33,		/*!< I2C2_EV                         */
	I2C2_ER_IRQn          = 34,		/*!< I2C2_ER                         */
	SPI1_IRQn             = 35,		/*!< SPI1                            */
	SPI2_IRQn             = 36,		/*!< SPI2                            */
	USART1_IRQn           = 37,		/*!< USART1                          */
	USART2_IRQn           = 38,		/*!< USART2                          */
	USART3_IRQn           = 39,		/*!< USART3                          */
	EXTI15_10_IRQn        = 40,		/*!< EXTI15_10                       */
	RTC_ALARM_IRQn        = 41,		/*!< RTC_ALARM                       */
	USBWakeUP_IRQn        = 42,		/*!< USBWakeUP                       */
	TIM8_BRK_IRQn         = 43,		/*!< TIM8_BRK                        */
	TIM8_UP_IRQn          = 44,		/*!< TIM8_UP                         */
	TIM8_TRG_COM_IRQn     = 45,		/*!< TIM8_TRG_COM                    */
	TIM8_CC_IRQn          = 46,		/*!< TIM8_CC                         */
	LPTIM1_IRQn           = 49,		/*!< LPTIM1                          */
	SPI3_IRQn             = 51,		/*!< SPI3                            */
	UART4_IRQn            = 52,		/*!< UART4                           */
	TIM6_DACUNDER_IRQn    = 54,		/*!< TIM6_DACUNDER                   */
	TIM7_IRQn             = 55,		/*!< TIM7                            */
	DMA2_CH1_IRQn         = 56,		/*!< DMA2_CH1                        */
	DMA2_CH2_IRQn         = 57,		/*!< DMA2_CH2                        */
	DMA2_CH3_IRQn         = 58,		/*!< DMA2_CH3                        */
	DMA2_CH4_IRQn         = 59,		/*!< DMA2_CH4                        */
	DMA2_CH5_IRQn         = 60,		/*!< DMA2_CH5                        */
	UCPD1_IRQn            = 63,		/*!< UCPD1                           */
	COMP1_2_3_IRQn        = 64,		/*!< COMP1_2_3                       */
	COMP4_5_6_IRQn        = 65,		/*!< COMP4_5_6                       */
	CRS_IRQn              = 75,		/*!< CRS                             */
	SAI_IRQn              = 76,		/*!< SAI                             */
	FPU_IRQn              = 81,		/*!< Floating point                  */
	RNG_IRQn              = 90,		/*!< RNG                             */
	LPUART_IRQn           = 91,		/*!< LPUART                          */
	I2C3_EV_IRQn          = 92,		/*!< I2C3_EV                         */
	I2C3_ER_IRQn          = 93,		/*!< I2C3_ER                         */
	DMAMUX_OVR_IRQn       = 94,		/*!< DMAMUX_OVR                      */
	DMA2_CH6_IRQn         = 97,		/*!< DMA2_CH6                        */
	Cordic_IRQn           = 100,	/*!< Cordic                          */
	FMAC_IRQn             = 101		/*!< FMAC                            */

}IRQn_TypeDef_t;


/*
 *	GPIO Peripheral Definitions
 *
 */

#define GPIOA							((GPIO_TypeDef_t *)(GPIOA_BASE_ADDR))
#define GPIOB							((GPIO_TypeDef_t *)(GPIOB_BASE_ADDR))
#define GPIOC							((GPIO_TypeDef_t *)(GPIOC_BASE_ADDR))
#define GPIOD							((GPIO_TypeDef_t *)(GPIOD_BASE_ADDR))
#define GPIOE							((GPIO_TypeDef_t *)(GPIOE_BASE_ADDR))
#define GPIOF							((GPIO_TypeDef_t *)(GPIOF_BASE_ADDR))
#define GPIOG							((GPIO_TypeDef_t *)(GPIOG_BASE_ADDR))


/*
 *	RCC Peripheral Definition
 *
 */

#define RCC								((RCC_TypeDef_t *)(RCC_BASE_ADDR))


/*
 *	Interrupt Related Peripheral Definitions
 *
 */

#define SYSCFG							((SYSCFG_TypeDef_t *)(SYSCFG_BASE_ADDR))
#define EXTI							((EXTI_TypeDef_t *)(EXTI_BASE_ADDR))
#define NVIC							((NVIC_TypeDef_t *)(NVIC_BASE_ADDR))


/*
 *	SPI Peripheral Definitions
 *
 */

#define SPI1							((SPI_TypeDef_t *)(SPI1_BASE_ADDR))
#define SPI2							((SPI_TypeDef_t *)(SPI2_BASE_ADDR))
#define SPI3							((SPI_TypeDef_t *)(SPI3_BASE_ADDR))


/*
 *	USART / UART Peripheral Definitions
 *
 */

#define USART1							((USART_TypeDef_t *)(USART1_BASE_ADDR))
#define USART2							((USART_TypeDef_t *)(USART2_BASE_ADDR))
#define USART3							((USART_TypeDef_t *)(USART3_BASE_ADDR))
#define UART4							((USART_TypeDef_t *)(UART4_BASE_ADDR))


/*
 *	I2C Peripheral Definitions
 *
 */

#define I2C1							((I2C_TypeDef_t *)(I2C1_BASE_ADDR))
#define I2C2							((I2C_TypeDef_t *)(I2C2_BASE_ADDR))
#define I2C3							((I2C_TypeDef_t *)(I2C3_BASE_ADDR))



/*
 *	Driver Headers (must stay at the end: they use the types defined above)
 *
 */

#include "GPIO.h"
#include "RCC.h"
#include "EXTI.h"
#include "NVIC.h"
#include "SPI.h"
#include "UART.h"

#endif /* STM32G431XX_H_ */
