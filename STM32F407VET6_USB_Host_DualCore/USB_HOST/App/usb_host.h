/**
  ******************************************************************************
  * @file    usb_host.h
  * @author  STM32F407VET6 Project
  * @brief   USB Host application header
  ******************************************************************************
  */

#ifndef __USB_HOST_H__
#define __USB_HOST_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include "usbh_core.h"
#include "usbh_msc_core.h"
#include "usbh_hid_core.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void USB_Host_Init(void);
void USB_Host_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* __USB_HOST_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
