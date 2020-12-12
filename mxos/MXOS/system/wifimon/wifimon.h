/**
 * @author  snow yang
 * @email   snowyang.iot@gmail.com
 * @date    2020-03-23 09:56:21
 */

#ifndef __WIFIMON_H__
#define __WIFIMON_H__

#include <stdint.h>
#include <stdbool.h>

#define MANAGEMENT_TYPE 0x00
#define BEACON_SUBTYE 0x08
#define ACTION_SUBTYE 0x0D

#define VENDOR_SPEC_DATA_MIN_SIZE 0
#define VENDOR_SPEC_DATA_MAX_SIZE 252

#pragma pack(1)
typedef struct
{
	uint8_t version : 2;
	uint8_t type : 2;
	uint8_t subtype : 4;
	uint8_t to_ds : 1;
	uint8_t from_ds : 1;
	uint8_t more_frag : 1;
	uint8_t retry : 1;
	uint8_t pwr_mgt : 1;
	uint8_t more_data : 1;
	uint8_t protected_frame : 1;
	uint8_t order : 1;
	uint16_t duration;
	uint8_t dst_adr[6];
	uint8_t src_adr[6];
	uint8_t bssid[6];
	uint16_t seq_ctl;
} management_header_t;
#pragma pack()

#pragma pack(1)
typedef struct
{
	uint64_t timestamp;
	uint16_t beacon_interval;
	uint16_t capability;
} beacon_fixed_params_t;
#pragma pack()

#pragma pack(1)
typedef struct
{
	uint8_t category;
	uint8_t oui[3];
} action_frame_body_header_t;
#pragma pack()

#pragma pack(1)
typedef struct
{
	uint8_t id;
	uint8_t length;
} info_element_header_t;
#pragma pack()

/* MXHIP OUI */
extern uint8_t oui[3];

/*
Bref:	Wi-Fi monitor beacon input callback.
Param:	src_mac		- Source MAC address.
		ssid		- SSID string, 1 - 32 bytes.
		data		- Data buffer.
		size		- Data length, 0 - 252.
		rssi		- RSSI value.
*/
typedef void (*beacon_callback_t)(uint8_t *src_mac, char *ssid, uint8_t *data, uint8_t size);

/*
Bref:	Wi-Fi monitor action input callback.
Param:	src_mac		- Source MAC address.
		data		- Data buffer.
		size		- Data length, 0 - 252.
		rssi		- RSSI value.
*/
typedef void (*action_callback_t)(uint8_t *src_mac, uint8_t *data, uint8_t size);

/*
Bref:	Initialize Wi-Fi monitor low level driver.
Param:	channel - channel for communication, 1 - 13.
*/
void wifimon_init(uint8_t channel);

void wifimon_reg_beacon_cb(beacon_callback_t beacon_input);
void wifimon_reg_action_cb(action_callback_t action_input);

/*
Bref:	Deinitialize Wi-Fi monitor low level driver.
*/
void wifimon_deinit(void);

/*
Bref:	Send Wi-Fi monitor beacon frame.
Param:	ssid		- SSID string, 1 - 32 bytes.
		data		- Data buffer.
		size		- Data length, 0 - 252.
*/
void wifimon_send_beacon(char *ssid, uint8_t *data, uint8_t size);

/*
Bref:	Send Wi-Fi monitor action frame.
Param:	dst_addr	- Destnation address, NULL is broadcast.
		data		- Data buffer.
		size		- Data length, 0 - 252.
*/
void wifimon_send_action(uint8_t *dst_adr, uint8_t *data, uint8_t size);

/*
Bref:	Enable Wi-Fi monitor scan.
Param:	enable - true or false.
*/
void wifimon_set_scan(bool enable);

#endif