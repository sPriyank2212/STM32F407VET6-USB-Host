/**
  ******************************************************************************
  * @file    usb_conf.h
  * @author  Modified for STM32F407VET6 Black Board
  * @version V2.1.0
  * @date    2025-01-03
  * @brief   USB OTG configuration for STM32F407VET6
  ******************************************************************************
  */

#ifndef __USB_CONF__H__
#define __USB_CONF__H__

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup USB_OTG_DRIVER
  * @{
  */

/** @defgroup USB_CONF
  * @brief USB OTG low level driver configuration file
  * @{
  */

/** @defgroup USB_CONF_Exported_Defines
  * @{
  */

/****************** USB OTG FS CONFIGURATION **********************************/
#define USE_USB_OTG_FS
#define USB_OTG_FS_CORE

/****************** USB OTG HS CONFIGURATION **********************************/
#define USE_USB_OTG_HS
#define USB_OTG_HS_CORE

/* CRITICAL: STM32F407VET6 does NOT have external ULPI PHY */
/* Use EMBEDDED PHY (Full Speed mode on HS core) */
#define USE_EMBEDDED_PHY

/* FIFO Size Configuration in Host mode */
#ifdef USB_OTG_HS_CORE
 #define RX_FIFO_HS_SIZE                          512
 #define TXH_NP_HS_FIFOSIZ                        256
 #define TXH_P_HS_FIFOSIZ                         256

 #define USB_OTG_EXTERNAL_VBUS_ENABLED
 #define USB_OTG_EMBEDDED_PHY_ENABLED
#endif

#ifdef USB_OTG_FS_CORE
 #define RX_FIFO_FS_SIZE                          128
 #define TXH_NP_FS_FIFOSIZ                         96
 #define TXH_P_FS_FIFOSIZ                          96
#endif

/****************** USB OTG MODE CONFIGURATION ********************************/
#define USE_HOST_MODE

/* Compile-time checks */
#ifndef USB_OTG_FS_CORE
 #ifndef USB_OTG_HS_CORE
    #error  "USB_OTG_HS_CORE or USB_OTG_FS_CORE should be defined"
 #endif
#endif

#ifndef USE_HOST_MODE
  #error  "USE_HOST_MODE should be defined"
#endif

#ifndef USE_USB_OTG_HS
 #ifndef USE_USB_OTG_FS
    #error  "USE_USB_OTG_HS or USE_USB_OTG_FS should be defined"
 #endif
#else
  #ifndef USE_EMBEDDED_PHY
     #error  "USE_EMBEDDED_PHY should be defined for STM32F407VET6"
  #endif
#endif

/****************** C Compilers dependant keywords ****************************/
#define __ALIGN_BEGIN
#define __ALIGN_END

/* __packed keyword */
#if defined (__CC_ARM)         /* ARM Compiler */
  #define __packed    __packed
#elif defined (__ICCARM__)     /* IAR Compiler */
  #define __packed    __packed
#elif defined   ( __GNUC__ )   /* GNU Compiler */
  #define __packed    __attribute__ ((__packed__))
#elif defined   (__TASKING__)  /* TASKING Compiler */
  #define __packed    __unaligned
#endif

/**
  * @}
  */

#endif /* __USB_CONF__H__ */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
