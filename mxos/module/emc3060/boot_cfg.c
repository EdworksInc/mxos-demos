#include "stdint.h"
#include "mxkit.h"

struct boot_cfg {
    uint32_t boot_pin;
    uint32_t qc_pin;
    uint32_t ate_pin;
    uint32_t uart0_baudrate;
    uint32_t uart1_baudrate;
    uint32_t flash_size;
    uint32_t ota_hdr_addr;
    uint32_t app_addr;
    uint32_t qc_addr;
    uint32_t ate_addr;
    uint32_t cpu_crc_en;
    uint32_t uart_enter_qc;
};

struct boot_cfg bootcfg = {
    .boot_pin = MXKIT_BOOT_PIN,
    .qc_pin = MXKIT_STATUS_PIN,
    .ate_pin = MXKIT_ELINK_PIN,
    .uart0_baudrate = 921600,
    .uart1_baudrate = 921600,
    .flash_size = 0x200000,
    .ota_hdr_addr = 0x10000,
    .app_addr = 0x10000,
    .qc_addr = 0x10000,
    .ate_addr = 0x10000,
    .cpu_crc_en = 1,
    .uart_enter_qc = UART_ENTER_QC,
};

