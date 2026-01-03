/**
  ******************************************************************************
  * @file    main.c
  * @author  STM32F407VET6 USB Dual Host Project
  * @version V1.0
  * @date    2025-01-03
  * @brief   Main program - USB Dual Host (MSC on HS + HID on FS)
  *
  *          USB HS (with embedded PHY): MSC Host for USB Flash Drive (PB12-15)
  *          USB FS: HID Host for Mouse/Keyboard (PA9-12)
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f4xx.h"
#include "usb_conf.h"
#include "usbh_core.h"
#include "usbh_usr.h"
#include "usbh_msc_core.h"
#include "usbh_hid_core.h"
#include "uart_debug.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
USB_OTG_CORE_HANDLE      USB_OTG_Core_HS;     /* USB HS Core handle */
USB_OTG_CORE_HANDLE      USB_OTG_Core_FS;     /* USB FS Core handle */
USBH_HOST                USB_Host_HS;          /* USB HS Host */
USBH_HOST                USB_Host_FS;          /* USB FS Host */

extern USBH_Usr_cb_TypeDef USR_MSC_Callbacks;
extern USBH_Usr_cb_TypeDef USR_HID_Callbacks;

/* LED GPIO */
#define LED_PIN                     GPIO_Pin_6
#define LED_GPIO_PORT               GPIOA
#define LED_GPIO_CLK                RCC_AHB1Periph_GPIOA

/* Private function prototypes -----------------------------------------------*/
static void System_Init(void);
static void LED_Init(void);
static void LED_Toggle(void);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
{
  __IO uint32_t i = 0;

  /*!< At this stage the microcontroller clock setting is already configured,
       this is done through SystemInit() function which is called from startup
       file (startup_stm32f4xx.s) before to branch to application main.
       To reconfigure the default setting of SystemInit() function, refer to
       system_stm32f4xx.c file
   */

  /* Initialize system */
  System_Init();

  /* Initialize UART for debug */
  UART_Debug_Init();
  UART_Printf("\r\n");
  UART_Printf("=====================================\r\n");
  UART_Printf("STM32F407VET6 USB Dual Host Demo\r\n");
  UART_Printf("=====================================\r\n");
  UART_Printf("USB HS: MSC Host (PB12-15)\r\n");
  UART_Printf("USB FS: HID Host (PA9-12)\r\n");
  UART_Printf("UART: PA9/PA10 @ 115200 baud\r\n");
  UART_Printf("=====================================\r\n\r\n");

  /* Initialize LED */
  LED_Init();

  /* Initialize USB HS Core for MSC */
  UART_Printf("Initializing USB HS (MSC)...\r\n");
  USBH_Init(&USB_OTG_Core_HS,
            USB_OTG_HS_CORE_ID,
            &USB_Host_HS,
            &USBH_MSC_cb,
            &USR_MSC_Callbacks);

  /* Initialize USB FS Core for HID */
  UART_Printf("Initializing USB FS (HID)...\r\n");
  USBH_Init(&USB_OTG_Core_FS,
            USB_OTG_FS_CORE_ID,
            &USB_Host_FS,
            &USBH_HID_cb,
            &USR_HID_Callbacks);

  UART_Printf("\r\nUSB Host initialized successfully!\r\n");
  UART_Printf("Waiting for devices to be connected...\r\n\r\n");

  /* Infinite loop */
  while (1)
  {
    /* USB HS Host Task */
    USBH_Process(&USB_OTG_Core_HS, &USB_Host_HS);

    /* USB FS Host Task */
    USBH_Process(&USB_OTG_Core_FS, &USB_Host_FS);

    /* LED heartbeat */
    if (i++ == 0x100000)
    {
      LED_Toggle();
      i = 0;
    }
  }
}

/**
  * @brief  Initialize system (clocks, NVIC)
  * @param  None
  * @retval None
  */
static void System_Init(void)
{
  /* Configure the system clock to 168 MHz */
  /* This is already done in SystemInit() called from startup */

  /* NVIC configuration */
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
}

/**
  * @brief  Initialize LED GPIO
  * @param  None
  * @retval None
  */
static void LED_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;

  /* Enable GPIO clock */
  RCC_AHB1PeriphClockCmd(LED_GPIO_CLK, ENABLE);

  /* Configure LED pin */
  GPIO_InitStructure.GPIO_Pin = LED_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
  GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);

  /* Turn LED on initially */
  GPIO_ResetBits(LED_GPIO_PORT, LED_PIN);
}

/**
  * @brief  Toggle LED
  * @param  None
  * @retval None
  */
static void LED_Toggle(void)
{
  GPIO_ToggleBits(LED_GPIO_PORT, LED_PIN);
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif

/***************************** END OF FILE ************************************/
