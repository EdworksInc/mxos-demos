/**
 * @author  snow yang
 * @email   snowyang.iot@gmail.com
 * @date    2020-03-23 10:15:31
 */

#include "mxos.h"
#include "wifimon.h"

#define app_log(M, ...) MXOS_LOG(CONFIG_APP_DEBUG, "APP", M, ##__VA_ARGS__)

static void beacon_input(uint8_t *src_mac, char *ssid, uint8_t *data, uint8_t size, int8_t rssi)
{
	app_log("%02x%02x%02x%02x%02x%02x %-2d %s", src_mac[0], src_mac[1], src_mac[2], src_mac[3], src_mac[4], src_mac[5], rssi, ssid);
}

int main(void)
{
	mxos_network_init();

	wifimon_init(1);
	wifimon_reg_beacon_cb(beacon_input);

	while (true)
	{
		wifimon_send_beacon("Airlove", NULL, 0);
		mos_msleep(100);
	}
	return 0;
}
