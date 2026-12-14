/*
 * NVIC.h
 *
 *  Created on: Dec 4, 2026
 *      Author: human
 *
 *  Ref. : PM0214 (Cortex-M4 programming manual), "Nested vectored interrupt controller"
 */

#ifndef NVIC_H_
#define NVIC_H_

#include "stm32g431xx.h"


/*
 *	NVIC Driver Function Prototypes
 *
 */

void NVIC_EnableIRQ(IRQn_TypeDef_t IRQn);
void NVIC_DisableIRQ(IRQn_TypeDef_t IRQn);
void NVIC_SetPriority(IRQn_TypeDef_t IRQn, uint32_t priority);



#endif /* NVIC_H_ */
