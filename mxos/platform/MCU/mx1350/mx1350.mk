#
#  UNPUBLISHED PROPRIETARY SOURCE CODE
#  Copyright (c) 2016 MXCHIP Inc.
#
#  The contents of this file may not be disclosed to third parties, copied or
#  duplicated in any form, in whole or in part, without the prior written
#  permission of MXCHIP Corporation.
#


NAME = platform_mx1350

# Host architecture is ARM Cortex M4
HOST_ARCH := ARM968E-S

# Host MCU alias for OpenOCD
HOST_OPENOCD := mx1350

GLOBAL_INCLUDES += \
. \
.. \
../include \
../.. \
../../include \
../../$(TOOLCHAIN_NAME) \
../../$(HOST_ARCH) \
../../$(HOST_ARCH)/CMSIS \
peripherals

# Global flags
GLOBAL_CFLAGS   += $$(CPU_CFLAGS)    $$(ENDIAN_CFLAGS_LITTLE)
GLOBAL_CXXFLAGS += $$(CPU_CXXFLAGS)  $$(ENDIAN_CXXFLAGS_LITTLE)
GLOBAL_ASMFLAGS += $$(CPU_ASMFLAGS)  $$(ENDIAN_ASMFLAGS_LITTLE)
GLOBAL_LDFLAGS  += $$(CPU_LDFLAGS)   $$(ENDIAN_LDFLAGS_LITTLE)
GLOBAL_LDFLAGS  += -L ./platform/MCU/mx1350

GLOBAL_DEFINES += WFLASHER_WIFI_FAST_CONNECT

# Source files
$(NAME)_SOURCES := \
appstart.c  \
../../GCC/stdio_newlib.c
# qc_ble_test.c\
#../../../MXOS/RTOS/mxos_rtos_common.c \
#../../../MXOS/net/LwIP/mxos/mxos_network.c \
#../../../platform/MCU/platform_nsclock.c \
#../../../platform/ARM968E-S/platform_core.c

$(NAME)_INCLUDES := \
../../../MXOS/RTOS/FreeRTOS/mxos

DEFAULT_LINK_SCRIPT := mx1350.ld

EXTRA_TARGET_MAKEFILES +=  \
mxos/platform/MCU/mx1350/image.mk

$(NAME)_PREBUILT_LIBRARY := \
libraries/lib_mxos.a \
libraries/librwnx.a \
libraries/libble.a 

GLOBAL_DEFINES += CONFIG_MX1350 FreeRTOS_VERSION=\"V9.0.0\" MXOS_QC_UART_BAUDRATE=921600
GLOBAL_LDFLAGS  += \
-Wl,-wrap,_malloc_r \
-Wl,-wrap,_free_r \
-Wl,-wrap,_realloc_r \
-Wl,-wrap,_calloc_r

