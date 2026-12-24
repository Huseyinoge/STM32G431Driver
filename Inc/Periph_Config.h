/*
 * Periph_Config.h
 *
 *  Created on: Dec 15, 2026
 *      Author: human
 *
 *  Configuration structures of the peripherals (declarations)
 *  The structures are defined in Periph_Config.c, so this file can be included anywhere.
 */

#ifndef PERIPH_CONFIG_H_
#define PERIPH_CONFIG_H_

#include "stm32g431xx.h"


extern GPIO_InitTypeDef_t  SPI2_GPIO_Config;		/*!< PB13 = SCK, PB14 = MISO, PB15 = MOSI */
extern SPI_HandleTypeDef_t SPI2_Handle;				/*!< SPI2 master                          */

extern GPIO_InitTypeDef_t   USART2_GPIO_Config;		/*!< PA2 = TX, PA3 = RX                   */
extern GPIO_InitTypeDef_t   USART2_TxProbe_GPIO_Config;	/*!< PB3 = copy of TX for the logic analyzer */
extern UART_HandleTypeDef_t USART2_Handle;			/*!< USART2, 115200 8N1                   */

extern GPIO_InitTypeDef_t  Button_GPIO_Config;		/*!< PC13 = blue button                   */
extern EXTI_InitTypeDef_t  Button_EXTI_Config;		/*!< EXTI13, rising edge                  */


#endif /* PERIPH_CONFIG_H_ */
