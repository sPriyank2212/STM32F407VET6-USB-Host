/**
  ******************************************************************************
  * @file    uart_debug.c
  * @author  STM32F407VET6 Project
  * @brief   UART debug output implementation (replaces LCD)
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "uart_debug.h"
#include <string.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define UART_TX_BUFFER_SIZE  256

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static char uart_tx_buffer[UART_TX_BUFFER_SIZE];

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize UART for debug output
  * @param  None
  * @retval None
  */
void UART_Debug_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  USART_InitTypeDef USART_InitStructure;

  /* Enable GPIO clock */
  RCC_AHB1PeriphClockCmd(DEBUG_USART_GPIO_CLK, ENABLE);

  /* Enable UART clock */
  RCC_APB2PeriphClockCmd(DEBUG_USART_CLK, ENABLE);

  /* Configure USART Tx and Rx as alternate function push-pull */
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

  GPIO_InitStructure.GPIO_Pin = DEBUG_USART_TX_PIN;
  GPIO_Init(DEBUG_USART_GPIO_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = DEBUG_USART_RX_PIN;
  GPIO_Init(DEBUG_USART_GPIO_PORT, &GPIO_InitStructure);

  /* Connect USART pins to AF */
  GPIO_PinAFConfig(DEBUG_USART_GPIO_PORT, DEBUG_USART_TX_SOURCE, DEBUG_USART_AF);
  GPIO_PinAFConfig(DEBUG_USART_GPIO_PORT, DEBUG_USART_RX_SOURCE, DEBUG_USART_AF);

  /* USART configuration */
  USART_InitStructure.USART_BaudRate = DEBUG_USART_BAUDRATE;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

  USART_Init(DEBUG_USART, &USART_InitStructure);

  /* Enable USART */
  USART_Cmd(DEBUG_USART, ENABLE);
}

/**
  * @brief  Send a character via UART
  * @param  ch: Character to send
  * @retval Character sent
  */
static int UART_Putchar(int ch)
{
  while (USART_GetFlagStatus(DEBUG_USART, USART_FLAG_TC) == RESET);
  USART_SendData(DEBUG_USART, (uint8_t)ch);
  return ch;
}

/**
  * @brief  Printf-style UART output
  * @param  format: Printf format string
  * @retval None
  */
void UART_Printf(const char *format, ...)
{
  va_list args;
  int len;

  va_start(args, format);
  len = vsnprintf(uart_tx_buffer, UART_TX_BUFFER_SIZE, format, args);
  va_end(args);

  if (len > 0)
  {
    for (int i = 0; i < len && i < UART_TX_BUFFER_SIZE; i++)
    {
      UART_Putchar(uart_tx_buffer[i]);
    }
  }
}

/**
  * @brief  Retarget printf to UART (for printf support)
  * @param  ch: Character to send
  * @retval Character sent
  */
#ifdef __GNUC__
int __io_putchar(int ch)
#else
int fputc(int ch, FILE *f)
#endif
{
  return UART_Putchar(ch);
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
