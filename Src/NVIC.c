/*
 * NVIC.c
 *
 *  Created on: Dec 4, 2026
 *      Author: human
 */

#include "NVIC.h"


/**
  * @brief  NVIC_EnableIRQ, enables the interrupt in the NVIC
  *
  * @param  IRQn = Interrupt number     @ref IRQn_TypeDef_t
  *
  * @note   Each ISER register holds 32 interrupts -> ISER[IRQn / 32], bit (IRQn % 32)
  *         Writing 0 has no effect, so the register is written with "=" (not "|=").
  *
  * @retval None
  */
void NVIC_EnableIRQ(IRQn_TypeDef_t IRQn)
{
	NVIC->ISER[(uint32_t)IRQn >> 5U] = (0x1U << ((uint32_t)IRQn & 0x1FU));
}


/**
  * @brief  NVIC_DisableIRQ, disables the interrupt in the NVIC
  *
  * @param  IRQn = Interrupt number     @ref IRQn_TypeDef_t
  *
  * @note   Same layout as ISER. Only the bits written as 1 are disabled, so the register
  *         must be written with "=": "|=" would disable all enabled interrupts.
  *         DSB and ISB make sure that the interrupt is off when the function returns.
  *
  * @retval None
  */
void NVIC_DisableIRQ(IRQn_TypeDef_t IRQn)
{
	NVIC->ICER[(uint32_t)IRQn >> 5U] = (0x1U << ((uint32_t)IRQn & 0x1FU));

	__asm volatile("dsb");
	__asm volatile("isb");
}


/**
  * @brief  NVIC_SetPriority, sets the priority of the interrupt
  *
  * @param  IRQn     = Interrupt number     @ref IRQn_TypeDef_t
  * @param  priority = 0 (highest) ... 15 (lowest)
  *
  * @note   IPR has 8 bits per interrupt, STM32G4 uses only the upper 4 bits.
  *
  * @retval None
  */
void NVIC_SetPriority(IRQn_TypeDef_t IRQn, uint32_t priority)
{
	NVIC->IPR[IRQn] = (uint8_t)((priority & 0xFU) << 4U);
}
