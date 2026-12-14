/*
 * EXTI.h
 *
 *  Created on: Dec 4, 2026
 *      Author: human
 *
 *  Ref. : RM0440 Rev 9, Section 15.5 "EXTI registers"
 *         Section 10.2.3 - 10.2.6 SYSCFG_EXTICR1 - SYSCFG_EXTICR4
 */

#ifndef EXTI_H_
#define EXTI_H_

#include "stm32g431xx.h"


/*
 *	@def_group EXTI_Lines
 *	Line number = pin number, 1 bit per line (can be ORed: EXTI_LINE_0 | EXTI_LINE_5)
 */

#define EXTI_LINE_0						(0x0001U)		/*!< EXTI Line 0  */
#define EXTI_LINE_1						(0x0002U)		/*!< EXTI Line 1  */
#define EXTI_LINE_2						(0x0004U)		/*!< EXTI Line 2  */
#define EXTI_LINE_3						(0x0008U)		/*!< EXTI Line 3  */
#define EXTI_LINE_4						(0x0010U)		/*!< EXTI Line 4  */
#define EXTI_LINE_5						(0x0020U)		/*!< EXTI Line 5  */
#define EXTI_LINE_6						(0x0040U)		/*!< EXTI Line 6  */
#define EXTI_LINE_7						(0x0080U)		/*!< EXTI Line 7  */
#define EXTI_LINE_8						(0x0100U)		/*!< EXTI Line 8  */
#define EXTI_LINE_9						(0x0200U)		/*!< EXTI Line 9  */
#define EXTI_LINE_10					(0x0400U)		/*!< EXTI Line 10 */
#define EXTI_LINE_11					(0x0800U)		/*!< EXTI Line 11 */
#define EXTI_LINE_12					(0x1000U)		/*!< EXTI Line 12 */
#define EXTI_LINE_13					(0x2000U)		/*!< EXTI Line 13 */
#define EXTI_LINE_14					(0x4000U)		/*!< EXTI Line 14 */
#define EXTI_LINE_15					(0x8000U)		/*!< EXTI Line 15 */


/*
 *	@def_group EXTI_Port_Sources
 *	RM0440 10.2.3 SYSCFG_EXTICRx : EXTIy[3:0]
 */

#define EXTI_PORT_GPIOA					(0x0U)		/*!< 0000 : PA[y] pin */
#define EXTI_PORT_GPIOB					(0x1U)		/*!< 0001 : PB[y] pin */
#define EXTI_PORT_GPIOC					(0x2U)		/*!< 0010 : PC[y] pin */
#define EXTI_PORT_GPIOD					(0x3U)		/*!< 0011 : PD[y] pin */
#define EXTI_PORT_GPIOE					(0x4U)		/*!< 0100 : PE[y] pin */
#define EXTI_PORT_GPIOF					(0x5U)		/*!< 0101 : PF[y] pin */
#define EXTI_PORT_GPIOG					(0x6U)		/*!< 0110 : PG[y] pin */


/*
 *	@def_group EXTI_Modes
 *
 */

#define EXTI_MODE_INTERRUPT				(0x0U)		/*!< Line is unmasked in IMR1 : interrupt request */
#define EXTI_MODE_EVENT					(0x1U)		/*!< Line is unmasked in EMR1 : event request     */


/*
 *	@def_group EXTI_Triggers
 *	Bit 0 : RTSR1 (rising), Bit 1 : FTSR1 (falling)
 */

#define EXTI_TRIGGER_RISING				(0x1U)		/*!< Rising edge             */
#define EXTI_TRIGGER_FALLING			(0x2U)		/*!< Falling edge            */
#define EXTI_TRIGGER_RISING_FALLING		(0x3U)		/*!< Rising and falling edge */


/*
 *	EXTI Line User Configuration Structure
 *
 */

typedef struct
{
	uint32_t pinNumber;		/*!< EXTI line(s), line number = pin number   @def_group EXTI_Lines        */
	uint32_t PortSource;	/*!< GPIO port connected to the line(s)       @def_group EXTI_Port_Sources */
	uint32_t Mode;			/*!< Interrupt or event                       @def_group EXTI_Modes        */
	uint32_t Trigger;		/*!< Active edge                              @def_group EXTI_Triggers     */

}EXTI_InitTypeDef_t;


/*
 *	EXTI Driver Function Prototypes
 *
 */

void EXTI_Init(EXTI_InitTypeDef_t *EXTI_ConfigStruct);



#endif /* EXTI_H_ */
