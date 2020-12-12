#include "stdint.h"

typedef struct
{
	uint8_t addr_type;
	int8_t rssi;
	uint8_t adv_type;
	uint8_t adv_addr[6];
}device_info_t;

typedef struct
{
    uint8_t scan_count;
	device_info_t info[32];
}ble_scan_list_t;

extern void mf_printf(char *str);

void platform_qc_hook(void)
{
    uint8_t *mac;
    char str[64];
    ble_scan_list_t *result;
    int i;

    mos_msleep(1000);
	ble_stack_init(0);

    mac = ble_get_mac_addr();
    mf_printf("Local Bluetooth Address: ");
    sprintf(str, "%02X-%02X-%02X-%02X-%02X-%02X\r\n", 
        mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
    mf_printf(str);
    appm_start_scanning();
    mos_msleep(2000);
    appm_stop_scanning();
    mf_printf( "BLE scan complete\r\n" );
    result = appm_get_scan_result();
    if ((result == 0) || (result->scan_count == 0)) {
        mf_printf( "No ble device found\r\n" );
        return;
    } 
    for(i=0; i<result->scan_count; i++) {
        sprintf( str, "  ADDR: %02X:%02X:%02X:%02X:%02X:%02X, RSSI: %d\r\n", 
            result->info[i].adv_addr[0], result->info[i].adv_addr[1], 
            result->info[i].adv_addr[2], result->info[i].adv_addr[3], 
            result->info[i].adv_addr[4], result->info[i].adv_addr[5], 
            result->info[i].rssi );
        mf_printf( str );
    }
}

