/*
 * GPIO.c
 *
 *  Created on: Nov 27, 2026
 *      Author: human
 */

#include "GPIO.h"


/**
  * @brief  GPIO_Init, configures the port and pin(s)
  *
  * @param  GPIOx             = GPIO Port Base Address (GPIOA ... GPIOG)
  * @param  GPIO_ConfigStruct = User configuration structure     @ref GPIO_InitTypeDef_t
  *
  * @note   The GPIO port clock must be enabled before calling this function
  *         (e.g. RCC_GPIOA_CLK_ENABLE()). Otherwise the register writes have no effect.
  *
  *         Register layout (RM0440 9.4):
  *           MODER, OSPEEDR, PUPDR : 2 bits per pin -> field position = pin * 2
  *           OTYPER                : 1 bit  per pin -> field position = pin
  *           AFR[0] (AFRL, pin 0-7) / AFR[1] (AFRH, pin 8-15) : 4 bits per pin
  *                                   -> AFR[pin >> 3], field position = (pin & 0x7) * 4
  *
  *         Order: AF, speed, output type and pull are written before MODER, so the pin
  *         switches to its new mode with an already valid configuration (no glitch).
  *
  * @retval None
  */
void GPIO_Init(GPIO_TypeDef_t *GPIOx, GPIO_InitTypeDef_t *GPIO_ConfigStruct)
{
	uint32_t position;
	uint32_t fakePosition = 0;
	uint32_t lastPosition = 0;
	uint32_t tempValue;

	for(position = 0; position < 16U; position++)
	{
		fakePosition = (0x1U << position);
		lastPosition = (uint32_t)(GPIO_ConfigStruct->pinNumber) & fakePosition;

		if(fakePosition == lastPosition)		/* Is this pin selected? */
		{
			/* 1- Alternate Function config (AFRL / AFRH) : only in AF mode */
			if(GPIO_ConfigStruct->Mode == GPIO_MODE_AF)
			{
				tempValue = GPIOx->AFR[position >> 3U];
				tempValue &= ~(0xFU << ((position & 0x7U) * 4U));
				tempValue |=  ((GPIO_ConfigStruct->Alternate & 0xFU) << ((position & 0x7U) * 4U));
				GPIOx->AFR[position >> 3U] = tempValue;
			}

			/* 2- Output Speed and Output Type config : only in Output and AF modes */
			if((GPIO_ConfigStruct->Mode == GPIO_MODE_OUTPUT) || (GPIO_ConfigStruct->Mode == GPIO_MODE_AF))
			{
				tempValue = GPIOx->OSPEEDR;
				tempValue &= ~(0x3U << (position * 2U));
				tempValue |=  ((GPIO_ConfigStruct->Speed & 0x3U) << (position * 2U));
				GPIOx->OSPEEDR = tempValue;

				tempValue = GPIOx->OTYPER;
				tempValue &= ~(0x1U << position);
				tempValue |=  ((GPIO_ConfigStruct->Otype & 0x1U) << position);
				GPIOx->OTYPER = tempValue;
			}

			/* 3- Pull-up / Pull-down config */
			tempValue = GPIOx->PUPDR;
			tempValue &= ~(0x3U << (position * 2U));
			tempValue |=  ((GPIO_ConfigStruct->PuPd & 0x3U) << (position * 2U));
			GPIOx->PUPDR = tempValue;

			/* 4- Mode config (last) */
			tempValue = GPIOx->MODER;
			tempValue &= ~(0x3U << (position * 2U));
			tempValue |=  ((GPIO_ConfigStruct->Mode & 0x3U) << (position * 2U));
			GPIOx->MODER = tempValue;
		}
	}
}


/**
  * @brief  GPIO_WritePin, makes pin High or Low
  *
  * @param  GPIOx      = GPIO Port Base Address (GPIOA ... GPIOG)
  * @param  pinNumber  = GPIO Pin Number(s)      @def_group GPIO_Pins (can be ORed: GPIO_PIN_5 | GPIO_PIN_6)
  * @param  pinState   = GPIO_PIN_SET or GPIO_PIN_RESET
  *
  * @note   RM0440 9.4.7 GPIOx_BSRR (Address Offset = 0x18):
  *           Bits 15:0  BSy -> 1 : sets   ODRy
  *           Bits 31:16 BRy -> 1 : resets ODRy
  *         The bits are write-only (read as 0), so the register is written with "=" (not "|=").
  *         A single write is atomic: no read-modify-write on ODR, interrupt safe.
  *
  * @retval None
  */
void GPIO_WritePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber, GPIO_PinState_t pinState)
{
	if(pinState == GPIO_PIN_SET)
	{
		GPIOx->BSRR = pinNumber;						/* BSy = 1 -> Pin High */
	}
	else
	{
		GPIOx->BSRR = ((uint32_t)pinNumber << 16U);		/* BRy = 1 -> Pin Low  */
	}
}


/**
  * @brief  GPIO_ReadPin, reads the input level of the pin
  *
  * @param  GPIOx      = GPIO Port Base Address (GPIOA ... GPIOG)
  * @param  pinNumber  = GPIO Pin Number         @def_group GPIO_Pins
  *
  * @note   RM0440 9.4.5 GPIOx_IDR (Address Offset = 0x10):
  *           Bits 15:0 IDy -> read-only, input value of the I/O pin
  *         IDR is sampled in Input, Output and Alternate function modes;
  *         in Analog mode (reset state of most pins) it always reads 0.
  *         If more than one pin is given, GPIO_PIN_SET is returned when any of them is high.
  *
  * @retval GPIO_PIN_SET or GPIO_PIN_RESET
  */
GPIO_PinState_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	GPIO_PinState_t bitStatus = GPIO_PIN_RESET;

	if((GPIOx->IDR & pinNumber) != (uint32_t)GPIO_PIN_RESET)
	{
		bitStatus = GPIO_PIN_SET;						/* IDy = 1 -> Pin High */
	}

	return bitStatus;
}


/**
  * @brief  GPIO_TogglePin, toggles the output level of the pin(s)
  *
  * @param  GPIOx      = GPIO Port Base Address (GPIOA ... GPIOG)
  * @param  pinNumber  = GPIO Pin Number(s)      @def_group GPIO_Pins (can be ORed)
  *
  * @note   RM0440 9.4.6 GPIOx_ODR / 9.4.7 GPIOx_BSRR
  *         Instead of "ODR ^= pin" (read-modify-write on ODR, not interrupt safe), the
  *         current ODR value is read and the result is applied with a single BSRR write:
  *           pins that are 1 in ODR -> BRy = 1 (bits 31:16) -> go Low
  *           pins that are 0 in ODR -> BSy = 1 (bits 15:0)  -> go High
  *         Other pins of the port are not affected by the write.
  *
  * @retval None
  */
void GPIO_TogglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	uint32_t tempODR = GPIOx->ODR;

	GPIOx->BSRR = ((tempODR & pinNumber) << 16U) | (~tempODR & pinNumber);
}


/**
  * @brief  GPIO_LockPin, locks the configuration of the pin(s)
  *
  * @param  GPIOx      = GPIO Port Base Address (GPIOA ... GPIOG)
  * @param  pinNumber  = GPIO Pin Number(s)      @def_group GPIO_Pins (can be ORed)
  *
  * @note   RM0440 9.4.8 GPIOx_LCKR (Address Offset = 0x1C)
  *         Locked registers : MODER, OTYPER, OSPEEDR, PUPDR, AFRL, AFRH
  *         Not locked       : ODR, BSRR, BRR (pin can still be written / toggled)
  *
  *         LOCK key write sequence (word access only, LCK[15:0] must not change):
  *           WR LCKR[16] = '1' + LCKR[15:0]
  *           WR LCKR[16] = '0' + LCKR[15:0]
  *           WR LCKR[16] = '1' + LCKR[15:0]
  *           RD LCKR
  *           RD LCKR[16] = '1' (optional, confirms that the lock is active)
  *
  *         The lock stays active until the next MCU reset or GPIO peripheral reset
  *         (RCC->AHB2RSTR). Any error in the sequence aborts the lock.
  *
  * @retval GPIO_LOCK_OK or GPIO_LOCK_ERROR
  */
GPIO_LockStatus_t GPIO_LockPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	uint32_t tempValue = (GPIO_LCKR_LCKK | (uint32_t)pinNumber);	/* LCKK = 1 + LCK[15:0] */

	GPIOx->LCKR = tempValue;			/* WR LCKK = 1 + LCK[15:0] */
	GPIOx->LCKR = pinNumber;			/* WR LCKK = 0 + LCK[15:0] */
	GPIOx->LCKR = tempValue;			/* WR LCKK = 1 + LCK[15:0] */
	tempValue = GPIOx->LCKR;			/* RD LCKR (mandatory read) */
	UNUSED(tempValue);

	if(READ_BIT(GPIOx->LCKR, GPIO_LCKR_LCKK) != 0U)	/* RD LCKK = 1 -> lock confirmed */
	{
		return GPIO_LOCK_OK;
	}

	return GPIO_LOCK_ERROR;
}

