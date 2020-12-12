/**
 ******************************************************************************
 * @file    module.h
 * @author  Snow Yang
 * @version V1.0.0
 * @date    02-Sept-2019
 * @brief   This file provides current module's pin and partiton define.
 ******************************************************************************
 */

#ifndef __MOUDLE_H__
#define __MOUDLE_H__

#include "peripheral_names.h"

#define HARDWARE_REVISION "1.0"
#define DEFAULT_NAME "EMC3020"
#define MODEL "EMC3020"

#define MCU_CLOCK_HZ 160000000

enum
{
  MODULE_PIN_NC = -1,
  MODULE_PIN_3 = GLB_GPIO_PIN_8,
  MODULE_PIN_4 = GLB_GPIO_PIN_11,
  MODULE_PIN_5 = GLB_GPIO_PIN_12,
  MODULE_PIN_6 = GLB_GPIO_PIN_14,
  MODULE_PIN_7 = GLB_GPIO_PIN_16,
  MODULE_PIN_8 = GLB_GPIO_PIN_17,

  MODULE_PIN_10 = GLB_GPIO_PIN_1,
  MODULE_PIN_11 = GLB_GPIO_PIN_7,
  MODULE_PIN_12 = GLB_GPIO_PIN_16,

  MODULE_PIN_14 = GLB_GPIO_PIN_2,
  MODULE_PIN_15 = GLB_GPIO_PIN_3,
  MODULE_PIN_16 = GLB_GPIO_PIN_4,
  MODULE_PIN_17 = GLB_GPIO_PIN_5,
  
  MODULE_PIN_19 = GLB_GPIO_PIN_20,

  MODULE_PIN_23 = GLB_GPIO_PIN_21,
  MODULE_PIN_24 = GLB_GPIO_PIN_22,
  MODULE_PIN_25 = GLB_GPIO_PIN_0,
};


enum
{
  MODULE_PARTITION_BOOTLOADER,
  MODULE_PARTITION_APPLICATION,
  MODULE_PARTITION_OTA_TEMP,
  MODULE_PARTITION_KVRO,
  MODULE_PARTITION_KV,
  MODULE_PARTITION_USER,
  MODULE_PARTITION_MAX,
  MODULE_PARTITION_NONE,

  LOTA_FLASH_PART_KVRO = MODULE_PARTITION_KV,
  LOTA_FLASH_PART_OTA = MODULE_PARTITION_OTA_TEMP,
};


#endif
