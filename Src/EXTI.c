/*
 * EXTI.c
 *
 *  Created on: Dec 4, 2026
 *      Author: human
 */

#include "EXTI.h"


/**
  * @brief  EXTI_Init, connects the pin(s) to the EXTI line(s) and configures them
  *
  * @param  EXTI_ConfigStruct = User configuration structure     @ref EXTI_InitTypeDef_t
  *
  * @note   The SYSCFG clock must be enabled before calling this function
  *         (RCC_SYSCFG_CLK_ENABLE()). Otherwise the port selection has no effect.
  *
  *         The pin itself must be configured as input with GPIO_Init(), and the
  *         interrupt must also be enabled in the NVIC.
  *
  *         SYSCFG->EXTICR : 4 bits per line -> EXTICR[line >> 2], field position = (line & 0x3) * 4
  *
  * @retval None
  */
void EXTI_Init(EXTI_InitTypeDef_t *EXTI_ConfigStruct)
{
	uint32_t position;
	uint32_t line;
	uint32_t tempValue;

	for(position = 0; position < 16U; position++)
	{
		line = (0x1U << position);

		if((EXTI_ConfigStruct->pinNumber & line) != 0U)		/* Is this line selected? */
		{
			/* 1- Mask the line while it is being configured */
			CLEAR_BIT(EXTI->IMR1, line);
			CLEAR_BIT(EXTI->EMR1, line);

			/* 2- Port selection */
			tempValue = SYSCFG->EXTICR[position >> 2U];
			tempValue &= ~(0xFU << ((position & 0x3U) * 4U));
			tempValue |=  ((EXTI_ConfigStruct->PortSource & 0xFU) << ((position & 0x3U) * 4U));
			SYSCFG->EXTICR[position >> 2U] = tempValue;

			/* 3- Edge selection */
			CLEAR_BIT(EXTI->RTSR1, line);
			CLEAR_BIT(EXTI->FTSR1, line);

			if((EXTI_ConfigStruct->Trigger & EXTI_TRIGGER_RISING) != 0U)
			{
				SET_BIT(EXTI->RTSR1, line);
			}

			if((EXTI_ConfigStruct->Trigger & EXTI_TRIGGER_FALLING) != 0U)
			{
				SET_BIT(EXTI->FTSR1, line);
			}

			/* 4- Clear an old pending flag (cleared by writing 1, so "=" is used) */
			EXTI->PR1 = line;

			/* 5- Unmask the line (last) */
			if(EXTI_ConfigStruct->Mode == EXTI_MODE_EVENT)
			{
				SET_BIT(EXTI->EMR1, line);
			}
			else
			{
				SET_BIT(EXTI->IMR1, line);
			}
		}
	}
}
