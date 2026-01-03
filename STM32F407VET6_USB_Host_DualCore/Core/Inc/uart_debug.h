/**
  ******************************************************************************
  * @file    uart_debug.h
  * @author  STM32F407VET6 Project
  * @brief   UART debug output header (replaces LCD)
  ******************************************************************************
  */

#ifndef __UART_DEBUG_H
#define __UART_DEBUG_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include <stdio.h>
#include <stdarg.h>

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define DEBUG_USART                 USART1
#define DEBUG_USART_CLK             RCC_APB2Periph_USART1
#define DEBUG_USART_BAUDRATE        115200

#define DEBUG_USART_GPIO_CLK        RCC_AHB1Periph_GPIOA
#define DEBUG_USART_GPIO_PORT       GPIOA
#define DEBUG_USART_TX_PIN          GPIO_Pin_9
#define DEBUG_USART_RX_PIN          GPIO_Pin_10
#define DEBUG_USART_TX_SOURCE       GPIO_PinSource9
#define DEBUG_USART_RX_SOURCE       GPIO_PinSource10
#define DEBUG_USART_AF              GPIO_AF_USART1

/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void UART_Debug_Init(void);
void UART_Printf(const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif /* __UART_DEBUG_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
