/*
 * RCC.c
 *
 *  Created on: Nov 26, 2026
 *      Author: human
 */

#include "RCC.h"

/*
 *	GPIO clock enable/disable operations are implemented as macros in RCC.h.
 *	RCC functions that configure the system clock / PLL will be added here.
 */


/**
  * @brief  RCC_GetSysClockFreq, returns the system clock (SYSCLK) frequency
  *
  * @note   RM0440 7.4.3 RCC_CFGR : SWS shows the clock source that is really in use
  *         (SW is only the requested one).
  *
  *         PLL : SYSCLK = ((PLL input / PLLM) * PLLN) / PLLR     (RM0440 7.4.4 RCC_PLLCFGR)
  *
  * @retval SYSCLK frequency in Hz
  */
uint32_t RCC_GetSysClockFreq(void)
{
	uint32_t source = (RCC->CFGR >> RCC_CFGR_SWS_Pos) & 0x3U;
	uint32_t pllCfgr;
	uint32_t pllInput;
	uint32_t pllM;
	uint32_t pllN;
	uint32_t pllR;

	if(source == RCC_CFGR_SWS_HSE)
	{
		return RCC_HSE_FREQ;
	}

	if(source == RCC_CFGR_SWS_PLL)
	{
		pllCfgr = RCC->PLLCFGR;

		pllInput = (((pllCfgr >> RCC_PLLCFGR_PLLSRC_Pos) & 0x3U) == RCC_PLLCFGR_PLLSRC_HSE) ? RCC_HSE_FREQ : RCC_HSI16_FREQ;
		pllM = ((pllCfgr >> RCC_PLLCFGR_PLLM_Pos) & 0xFU) + 1U;				/* 0 -> /1 ... 15 -> /16 */
		pllN = (pllCfgr >> RCC_PLLCFGR_PLLN_Pos) & 0x7FU;					/* multiplier, 8 ... 127 */
		pllR = (((pllCfgr >> RCC_PLLCFGR_PLLR_Pos) & 0x3U) + 1U) * 2U;		/* 0 -> /2, 1 -> /4, 2 -> /6, 3 -> /8 */

		/* Multiply first, so nothing is lost when the input is not divisible by PLLM */
		return (uint32_t)((((uint64_t)pllInput * pllN) / pllM) / pllR);
	}

	return RCC_HSI16_FREQ;
}


/**
  * @brief  RCC_GetHCLKFreq, returns the AHB clock (HCLK) frequency
  *
  * @note   RM0440 7.4.3 RCC_CFGR : HPRE, 0xxx = /1, 1000 = /2 ... 1111 = /512 (there is no /32)
  *
  * @retval HCLK frequency in Hz
  */
uint32_t RCC_GetHCLKFreq(void)
{
	static const uint16_t ahbDivider[8] = {2U, 4U, 8U, 16U, 64U, 128U, 256U, 512U};
	uint32_t hpre = (RCC->CFGR >> RCC_CFGR_HPRE_Pos) & 0xFU;

	if(hpre < 8U)
	{
		return RCC_GetSysClockFreq();
	}

	return RCC_GetSysClockFreq() / ahbDivider[hpre - 8U];
}


/**
  * @brief  RCC_GetAPBDivider, converts a PPRE1 / PPRE2 field to the division factor
  *
  * @note   Used only inside this file.
  *         RM0440 7.4.3 RCC_CFGR : 0xx = /1, 100 = /2, 101 = /4, 110 = /8, 111 = /16
  *
  * @retval Division factor (1, 2, 4, 8 or 16)
  */
static uint32_t RCC_GetAPBDivider(uint32_t ppre)
{
	if(ppre < 4U)
	{
		return 1U;
	}

	return 2U << (ppre - 4U);
}


/**
  * @brief  RCC_GetPCLK1Freq, returns the APB1 clock (PCLK1) frequency
  *
  * @note   Default clock of USART2, USART3 and UART4
  *
  * @retval PCLK1 frequency in Hz
  */
uint32_t RCC_GetPCLK1Freq(void)
{
	return RCC_GetHCLKFreq() / RCC_GetAPBDivider((RCC->CFGR >> RCC_CFGR_PPRE1_Pos) & 0x7U);
}


/**
  * @brief  RCC_GetPCLK2Freq, returns the APB2 clock (PCLK2) frequency
  *
  * @note   Default clock of USART1
  *
  * @retval PCLK2 frequency in Hz
  */
uint32_t RCC_GetPCLK2Freq(void)
{
	return RCC_GetHCLKFreq() / RCC_GetAPBDivider((RCC->CFGR >> RCC_CFGR_PPRE2_Pos) & 0x7U);
}
