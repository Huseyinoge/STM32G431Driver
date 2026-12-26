/*
 * RCC.h
 *
 *  Created on: Nov 26, 2026
 *      Author: human
 *
 *  Ref. : RM0440 Rev 9, Section 7.4.15 "AHB2 peripheral clock enable register (RCC_AHB2ENR)"
 *         Address offset: 0x4C, GPIOAEN..GPIOGEN = bit 0..6
 */

#ifndef RCC_H_
#define RCC_H_

#include "stm32g431xx.h"


/*
 *	RCC AHB2ENR Bit Definitions (GPIO)
 *
 */

#define RCC_AHB2ENR_GPIOAEN_Pos				(0U)
#define RCC_AHB2ENR_GPIOAEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOAEN_Pos)		/* 0x00000001 */
#define RCC_AHB2ENR_GPIOAEN					RCC_AHB2ENR_GPIOAEN_Msk

#define RCC_AHB2ENR_GPIOBEN_Pos				(1U)
#define RCC_AHB2ENR_GPIOBEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOBEN_Pos)		/* 0x00000002 */
#define RCC_AHB2ENR_GPIOBEN					RCC_AHB2ENR_GPIOBEN_Msk

#define RCC_AHB2ENR_GPIOCEN_Pos				(2U)
#define RCC_AHB2ENR_GPIOCEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOCEN_Pos)		/* 0x00000004 */
#define RCC_AHB2ENR_GPIOCEN					RCC_AHB2ENR_GPIOCEN_Msk

#define RCC_AHB2ENR_GPIODEN_Pos				(3U)
#define RCC_AHB2ENR_GPIODEN_Msk				(0x1UL << RCC_AHB2ENR_GPIODEN_Pos)		/* 0x00000008 */
#define RCC_AHB2ENR_GPIODEN					RCC_AHB2ENR_GPIODEN_Msk

#define RCC_AHB2ENR_GPIOEEN_Pos				(4U)
#define RCC_AHB2ENR_GPIOEEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOEEN_Pos)		/* 0x00000010 */
#define RCC_AHB2ENR_GPIOEEN					RCC_AHB2ENR_GPIOEEN_Msk

#define RCC_AHB2ENR_GPIOFEN_Pos				(5U)
#define RCC_AHB2ENR_GPIOFEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOFEN_Pos)		/* 0x00000020 */
#define RCC_AHB2ENR_GPIOFEN					RCC_AHB2ENR_GPIOFEN_Msk

#define RCC_AHB2ENR_GPIOGEN_Pos				(6U)
#define RCC_AHB2ENR_GPIOGEN_Msk				(0x1UL << RCC_AHB2ENR_GPIOGEN_Pos)		/* 0x00000040 */
#define RCC_AHB2ENR_GPIOGEN					RCC_AHB2ENR_GPIOGEN_Msk


/*
 *	RCC AHB2 Peripherals Clock Control Macro Definitions
 *
 *	Note (RM0440, Section 7.2, p.285): "Just after enabling the clock for a peripheral,
 *	software must wait for a delay before accessing the peripheral registers."
 *	The register is read back after the bit is set to provide this delay.
 */

#define RCC_AHB2_CLK_ENABLE(__BIT__)		do{	uint32_t tempValue = 0;							\
												SET_BIT(RCC->AHB2ENR, (__BIT__));				\
												tempValue = READ_BIT(RCC->AHB2ENR, (__BIT__));	\
												UNUSED(tempValue);								\
											}while(0)

#define RCC_GPIOA_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOAEN)
#define RCC_GPIOB_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOBEN)
#define RCC_GPIOC_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOCEN)
#define RCC_GPIOD_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIODEN)
#define RCC_GPIOE_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOEEN)
#define RCC_GPIOF_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOFEN)
#define RCC_GPIOG_CLK_ENABLE()				RCC_AHB2_CLK_ENABLE(RCC_AHB2ENR_GPIOGEN)

#define RCC_GPIOA_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOAEN)
#define RCC_GPIOB_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOBEN)
#define RCC_GPIOC_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOCEN)
#define RCC_GPIOD_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIODEN)
#define RCC_GPIOE_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOEEN)
#define RCC_GPIOF_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOFEN)
#define RCC_GPIOG_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR, RCC_AHB2ENR_GPIOGEN)


/*
 *	RCC APB2ENR Bit Definitions and Clock Control Macros (SYSCFG)
 *	RM0440 7.4.19 RCC_APB2ENR (Address Offset = 0x60)
 *
 *	The SYSCFG clock must be enabled before writing SYSCFG->EXTICR.
 */

#define RCC_APB2ENR_SYSCFGEN_Pos			(0U)
#define RCC_APB2ENR_SYSCFGEN_Msk			(0x1UL << RCC_APB2ENR_SYSCFGEN_Pos)		/* 0x00000001 */
#define RCC_APB2ENR_SYSCFGEN				RCC_APB2ENR_SYSCFGEN_Msk

#define RCC_SYSCFG_CLK_ENABLE()				do{	uint32_t tempValue = 0;									\
												SET_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN);				\
												tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN);	\
												UNUSED(tempValue);										\
											}while(0)

#define RCC_SYSCFG_CLK_DISABLE()			CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN)


/*
 *	RCC SPI Clock Bit Definitions
 *	RM0440 7.4.17 RCC_APB1ENR1 (Address Offset = 0x58) : SPI2EN = bit 14, SPI3EN = bit 15
 *	RM0440 7.4.19 RCC_APB2ENR  (Address Offset = 0x60) : SPI1EN = bit 12
 */

#define RCC_APB2ENR_SPI1EN_Pos				(12U)
#define RCC_APB2ENR_SPI1EN_Msk				(0x1UL << RCC_APB2ENR_SPI1EN_Pos)		/* 0x00001000 */
#define RCC_APB2ENR_SPI1EN					RCC_APB2ENR_SPI1EN_Msk

#define RCC_APB1ENR1_SPI2EN_Pos				(14U)
#define RCC_APB1ENR1_SPI2EN_Msk				(0x1UL << RCC_APB1ENR1_SPI2EN_Pos)		/* 0x00004000 */
#define RCC_APB1ENR1_SPI2EN					RCC_APB1ENR1_SPI2EN_Msk

#define RCC_APB1ENR1_SPI3EN_Pos				(15U)
#define RCC_APB1ENR1_SPI3EN_Msk				(0x1UL << RCC_APB1ENR1_SPI3EN_Pos)		/* 0x00008000 */
#define RCC_APB1ENR1_SPI3EN					RCC_APB1ENR1_SPI3EN_Msk


/*
 *	RCC APB1 / APB2 Peripherals Clock Control Macro Definitions
 *	The register is read back after the bit is set (same delay as RCC_AHB2_CLK_ENABLE).
 */

#define RCC_APB1_CLK_ENABLE(__BIT__)		do{	uint32_t tempValue = 0;							\
												SET_BIT(RCC->APB1ENR1, (__BIT__));				\
												tempValue = READ_BIT(RCC->APB1ENR1, (__BIT__));	\
												UNUSED(tempValue);								\
											}while(0)

#define RCC_APB2_CLK_ENABLE(__BIT__)		do{	uint32_t tempValue = 0;							\
												SET_BIT(RCC->APB2ENR, (__BIT__));				\
												tempValue = READ_BIT(RCC->APB2ENR, (__BIT__));	\
												UNUSED(tempValue);								\
											}while(0)

#define RCC_SPI1_CLK_ENABLE()				RCC_APB2_CLK_ENABLE(RCC_APB2ENR_SPI1EN)
#define RCC_SPI2_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_SPI2EN)
#define RCC_SPI3_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_SPI3EN)

#define RCC_SPI1_CLK_DISABLE()				CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_SPI1EN)
#define RCC_SPI2_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_SPI2EN)
#define RCC_SPI3_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_SPI3EN)


/*
 *	RCC USART / UART Clock Bit Definitions
 *	RM0440 7.4.17 RCC_APB1ENR1 (Address Offset = 0x58) : USART2EN = bit 17, USART3EN = bit 18, UART4EN = bit 19
 *	RM0440 7.4.19 RCC_APB2ENR  (Address Offset = 0x60) : USART1EN = bit 14
 */

#define RCC_APB2ENR_USART1EN_Pos			(14U)
#define RCC_APB2ENR_USART1EN_Msk			(0x1UL << RCC_APB2ENR_USART1EN_Pos)		/* 0x00004000 */
#define RCC_APB2ENR_USART1EN				RCC_APB2ENR_USART1EN_Msk

#define RCC_APB1ENR1_USART2EN_Pos			(17U)
#define RCC_APB1ENR1_USART2EN_Msk			(0x1UL << RCC_APB1ENR1_USART2EN_Pos)		/* 0x00020000 */
#define RCC_APB1ENR1_USART2EN				RCC_APB1ENR1_USART2EN_Msk

#define RCC_APB1ENR1_USART3EN_Pos			(18U)
#define RCC_APB1ENR1_USART3EN_Msk			(0x1UL << RCC_APB1ENR1_USART3EN_Pos)		/* 0x00040000 */
#define RCC_APB1ENR1_USART3EN				RCC_APB1ENR1_USART3EN_Msk

#define RCC_APB1ENR1_UART4EN_Pos			(19U)
#define RCC_APB1ENR1_UART4EN_Msk			(0x1UL << RCC_APB1ENR1_UART4EN_Pos)		/* 0x00080000 */
#define RCC_APB1ENR1_UART4EN				RCC_APB1ENR1_UART4EN_Msk


/*
 *	RCC USART / UART Clock Control Macro Definitions
 *
 */

#define RCC_USART1_CLK_ENABLE()				RCC_APB2_CLK_ENABLE(RCC_APB2ENR_USART1EN)
#define RCC_USART2_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_USART2EN)
#define RCC_USART3_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_USART3EN)
#define RCC_UART4_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_UART4EN)

#define RCC_USART1_CLK_DISABLE()			CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN)
#define RCC_USART2_CLK_DISABLE()			CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART2EN)
#define RCC_USART3_CLK_DISABLE()			CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART3EN)
#define RCC_UART4_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART4EN)


/*
 *	RCC I2C Clock Bit Definitions
 *	RM0440 7.4.17 RCC_APB1ENR1 (Address Offset = 0x58) : I2C1EN = bit 21, I2C2EN = bit 22, I2C3EN = bit 30
 */

#define RCC_APB1ENR1_I2C1EN_Pos				(21U)
#define RCC_APB1ENR1_I2C1EN_Msk				(0x1UL << RCC_APB1ENR1_I2C1EN_Pos)			/* 0x00200000 */
#define RCC_APB1ENR1_I2C1EN					RCC_APB1ENR1_I2C1EN_Msk

#define RCC_APB1ENR1_I2C2EN_Pos				(22U)
#define RCC_APB1ENR1_I2C2EN_Msk				(0x1UL << RCC_APB1ENR1_I2C2EN_Pos)			/* 0x00400000 */
#define RCC_APB1ENR1_I2C2EN					RCC_APB1ENR1_I2C2EN_Msk

#define RCC_APB1ENR1_I2C3EN_Pos				(30U)
#define RCC_APB1ENR1_I2C3EN_Msk				(0x1UL << RCC_APB1ENR1_I2C3EN_Pos)			/* 0x40000000 */
#define RCC_APB1ENR1_I2C3EN					RCC_APB1ENR1_I2C3EN_Msk


/*
 *	RCC I2C Clock Control Macro Definitions
 *
 */

#define RCC_I2C1_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_I2C1EN)
#define RCC_I2C2_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_I2C2EN)
#define RCC_I2C3_CLK_ENABLE()				RCC_APB1_CLK_ENABLE(RCC_APB1ENR1_I2C3EN)

#define RCC_I2C1_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C1EN)
#define RCC_I2C2_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C2EN)
#define RCC_I2C3_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C3EN)


/*
 *	Clock Source Frequencies (Hz)
 *	HSI16 is inside the MCU, HSE is the 24 MHz crystal on the NUCLEO-G431RB board
 */

#define RCC_HSI16_FREQ						(16000000UL)
#define RCC_HSE_FREQ						(24000000UL)


/*
 *	RCC Clock Configuration Bit Definitions (used by the RCC_Get...Freq() functions)
 *	RM0440 7.4.3 RCC_CFGR    : SWS = bits 3:2, HPRE = bits 7:4, PPRE1 = bits 10:8, PPRE2 = bits 13:11
 *	RM0440 7.4.4 RCC_PLLCFGR : PLLSRC = bits 1:0, PLLM = bits 7:4, PLLN = bits 14:8, PLLR = bits 26:25
 */

#define RCC_CFGR_SWS_Pos					(2U)
#define RCC_CFGR_HPRE_Pos					(4U)
#define RCC_CFGR_PPRE1_Pos					(8U)
#define RCC_CFGR_PPRE2_Pos					(11U)

#define RCC_CFGR_SWS_HSE					(0x2U)					/*!< HSE is the system clock */
#define RCC_CFGR_SWS_PLL					(0x3U)					/*!< PLL is the system clock */

#define RCC_PLLCFGR_PLLSRC_Pos				(0U)
#define RCC_PLLCFGR_PLLM_Pos				(4U)
#define RCC_PLLCFGR_PLLN_Pos				(8U)
#define RCC_PLLCFGR_PLLR_Pos				(25U)

#define RCC_PLLCFGR_PLLSRC_HSE				(0x3U)					/*!< HSE is the PLL input */


/*
 *	RCC Function Prototypes
 *
 */

uint32_t RCC_GetSysClockFreq(void);
uint32_t RCC_GetHCLKFreq(void);
uint32_t RCC_GetPCLK1Freq(void);
uint32_t RCC_GetPCLK2Freq(void);


#endif /* RCC_H_ */
