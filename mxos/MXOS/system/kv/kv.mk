NAME := kv

ifneq ($(HOST_MCU_FAMILY),bl602)
$(NAME)_SOURCES := \
kv.c \
kv_cli.c \
mkv.c \
mkv_adapt.c
endif

GLOBAL_INCLUDES += \
. \
include

ifneq ($(HOST_MCU_FAMILY),bl602)
$(NAME)_COMPONENTS := \
system/kvro
endif