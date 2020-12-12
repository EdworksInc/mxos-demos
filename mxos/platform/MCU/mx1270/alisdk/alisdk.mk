NAME := alisdk

ifneq ($(DISABLE_DEFAULT_MX1270_ALISDK), 1)
# Libraries
$(NAME)_PREBUILT_LIBRARY += \
prebuild/lib/board_mx1270.a \
prebuild/lib/asr5501.a \
prebuild/lib/vcall.a \
prebuild/lib/kernel_init.a \
prebuild/lib/auto_component.a \
prebuild/lib/libiot_sdk.a \
prebuild/lib/iotx-hal.a \
prebuild/lib/netmgr.a \
prebuild/lib/ota.a \
prebuild/lib/cli.a \
prebuild/lib/ota_hal.a \
prebuild/lib/arch_armv7m.a \
prebuild/lib/newlib_stub.a \
prebuild/lib/rhino.a \
prebuild/lib/digest_algorithm.a \
prebuild/lib/net.a \
prebuild/lib/log.a \
prebuild/lib/activation.a \
prebuild/lib/chip_code.a \
prebuild/lib/kv.a \
prebuild/lib/yloop.a \
prebuild/lib/hal.a \
prebuild/lib/ota_transport.a \
prebuild/lib/ota_download.a \
prebuild/lib/ota_verify.a \
prebuild/lib/vfs.a \
prebuild/lib/vfs_device.a \
prebuild/lib/awss_security.a \
prebuild/lib/libaiotss.a \
prebuild/lib/libasr_wifi.a \
prebuild/lib/mxos.a

ifeq ($(ALIOS_MBEDTLS_AND_CRYPTO_ENABLE), 1)
$(NAME)_PREBUILT_LIBRARY += \
prebuild/lib/imbedtls.a \
prebuild/lib/alicrypto.a
endif

GLOBAL_INCLUDES += \
Service/version \
Service/timer_service \
prebuild/include \
prebuild/include/exports \
prebuild/include/imports \
prebuild/include/kernel/vfs/include \
prebuild/include/kernel/rhino/core/include \
prebuild/include/framework/netmgr/include \
prebuild/include/platform/arch/arm/armv7m/gcc/m4 \
prebuild/include/board/mx1270
endif
