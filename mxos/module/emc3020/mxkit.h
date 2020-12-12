/**
 ******************************************************************************
 * @file    module.h
 * @author  Snow Yang
 * @version V1.0.0
 * @date    02-Sept-2019
 * @brief   This file provides current module's pin and partiton define.
 ******************************************************************************
 */

#include "module.h"

/* MXKit Log UART */
#define MXKIT_LOG_UART UART0
#define MXKIT_LOG_UART_RXD MODULE_PIN_11
#define MXKIT_LOG_UART_TXD MODULE_PIN_12

/* MXKit APP UART */
#define MXKIT_APP_UART UART1
#define MXKIT_APP_UART_RXD MODULE_PIN_23
#define MXKIT_APP_UART_TXD MODULE_PIN_24
#define MXKIT_APP_UART_RTS MODULE_PIN_NC
#define MXKIT_APP_UART_CTS MODULE_PIN_NC

/* MXKit Mode Pins */
#define MXKIT_BOOT_PIN MODULE_PIN_7
#define MXKIT_STATUS_PIN MODULE_PIN_19
#define MXKIT_ELINK_PIN MODULE_PIN_NC
