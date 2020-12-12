/**
 * @author  snow yang
 * @email   snowyang.iot@gmail.com
 * @date    2020-03-23 09:56:21
 */

#include <stdbool.h>
#include <string.h>

#include "mdebug.h"
#include "mwifi.h"
#include "wifimon.h"

/*
The frame format for a management frame is:
| <------------------------- MAC Header ----------------------------------------------------> |
+---------------+----------+--------------+--------------+-----------------+------------------+---------------+---------+
| Frame control | Duration | Address1(DA) | Address2(SA) | Address3(BSSID) | Sequence control | Frame body    | FCS     |
+---------------+----------+--------------+--------------+-----------------+------------------+---------------+---------+
| 2 bytes       | 2 bytes  | 6 bytes      | 6 bytes      | 6 bytes         | 2 bytes          | 0 -2312 bytes | 4 bytes |     
+---------------+----------+--------------+--------------+-----------------+------------------+---------------+---------+
The FCS field is a 32-bit field containing a 32-bit CRC. 
The FCS is calculated over all the fields of the MAC header and the Frame Body field.
We use Vendor Specific information element as user data storage:
+------------+---------+---------+-------------------------+
| Element ID | Length  | OUI     | Vendor Specific Content |
+------------+---------+---------+-------------------------+
| 1 byte     | 1 bytes | 3 bytes | 0 - 252 bytes           |
+------------+---------+---------+-------------------------+
*/

#define OUI_SIZE 3

#define SSID_MIN_SIZE 1
#define SSID_MAX_SIZE 32

#define WIFI_NFC_BEACON_MIN_SIZE (sizeof(management_header_t) + sizeof(beacon_fixed_params_t) + sizeof(info_element_header_t) + SSID_MIN_SIZE + sizeof(info_element_header_t) + OUI_SIZE + VENDOR_SPEC_DATA_MIN_SIZE)
#define WIFI_NFC_BEACON_MAX_SIZE (sizeof(management_header_t) + sizeof(beacon_fixed_params_t) + sizeof(info_element_header_t) + SSID_MAX_SIZE + sizeof(info_element_header_t) + OUI_SIZE + VENDOR_SPEC_DATA_MAX_SIZE)

#define WIFI_NFC_ACTION_MIN_SIZE (sizeof(management_header_t) + sizeof(action_frame_body_header_t) + sizeof(info_element_header_t) + OUI_SIZE + VENDOR_SPEC_DATA_MIN_SIZE)
#define WIFI_NFC_ACTION_MAX_SIZE (sizeof(management_header_t) + sizeof(action_frame_body_header_t) + sizeof(info_element_header_t) + OUI_SIZE + VENDOR_SPEC_DATA_MAX_SIZE)

uint8_t oui[OUI_SIZE] = {0xC8, 0x93, 0x46};
uint8_t bc_adr[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

static uint8_t *beacon_buf;
static uint8_t *action_buf;

static beacon_callback_t beacon_callback;
static action_callback_t action_callback;

static bool is_action_for_us(uint8_t *dst_mac)
{
	uint8_t host_mac[6];
	mwifi_get_mac(host_mac);
	if (memcmp(host_mac, dst_mac, 6) == 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

static void wifimon_callback(uint8_t *data, int len)
{
	management_header_t *header;
	action_frame_body_header_t *action_frame_header;
	info_element_header_t *element_headr;
	uint8_t *element_data;
	uint8_t *frame_ptr;
	uint8_t *src_mac;
	uint8_t ssid_len;
	char *ssid;
	char ssid_tmp[33];
	uint8_t *oui_data;
	uint8_t oui_data_size;

	frame_ptr = data;
	header = (management_header_t *)frame_ptr;

#if 0 // For debug
	printf("[%04x]%02x%02x%02x%02x%02x%02x:%02x:%02x:%d\r\n",
	len, 
	header->src_adr[0], header->src_adr[1], header->src_adr[3], 
	header->src_adr[3], header->src_adr[4], header->src_adr[5],
	header->type, header->subtype,
    rssi);
#endif

	// Management frame
	if (header->type != MANAGEMENT_TYPE)
		return;

	// Beacon frame
	if (header->subtype == BEACON_SUBTYE)
	{
		if (beacon_callback == NULL)
			return;

		// Valid Wi-Fi NFC beacon length
		if (len < WIFI_NFC_BEACON_MIN_SIZE || len > WIFI_NFC_BEACON_MAX_SIZE)
		{
			return;
		}
		// Get source MAC address
		src_mac = header->src_adr;
		frame_ptr += sizeof(management_header_t) + sizeof(beacon_fixed_params_t);
		// Get SSID and it's length.
		element_headr = (info_element_header_t *)frame_ptr;
		frame_ptr += sizeof(info_element_header_t);
		element_data = frame_ptr;
		ssid_len = element_headr->length;
		ssid = (char *)element_data;
		frame_ptr += ssid_len;
		// Get OUI type and data
		element_headr = (info_element_header_t *)frame_ptr;
		frame_ptr += sizeof(info_element_header_t);
		element_data = frame_ptr;
		frame_ptr += OUI_SIZE;
		oui_data = frame_ptr;
		oui_data_size = element_headr->length - OUI_SIZE;
		// Valid Vender specific element ID and OUI
		if (element_headr->id != 221 || memcmp(element_data, oui, OUI_SIZE) != 0)
		{
			return;
		}
		// Copy SSID string to tempory buffer
		ssid_len = ssid_len > 32 ? 32 : ssid_len;
		strncpy(ssid_tmp, ssid, ssid_len);
		ssid_tmp[ssid_len] = '\0';
		// Call Wi-Fi NFC beacon input callback
		beacon_callback_t beacon_cb = beacon_callback;
		if (beacon_cb != NULL)
			beacon_cb(src_mac, ssid_tmp, oui_data, oui_data_size);
	}
	// Action frame, drop the retransmit packet
	else if (header->subtype == ACTION_SUBTYE)
	{
		if (action_callback == NULL)
			return;

		// Valid Wi-Fi NFC action length
		if (len < WIFI_NFC_ACTION_MIN_SIZE || len > WIFI_NFC_ACTION_MAX_SIZE)
		{
			return;
		}
		// Packet for us?
		if (is_action_for_us(header->dst_adr) != true)
		{
			return;
		}
		// Get source MAC address
		src_mac = header->src_adr;
		frame_ptr += sizeof(management_header_t);
		// Get Category code
		action_frame_header = (action_frame_body_header_t *)frame_ptr;
		// Valid category code and OUI
		if (action_frame_header->category != 127 || memcmp(action_frame_header->oui, oui, 3) != 0)
		{
			return;
		}
		frame_ptr += sizeof(action_frame_body_header_t);
		// Get OUI type and data
		element_headr = (info_element_header_t *)frame_ptr;
		frame_ptr += sizeof(info_element_header_t);
		element_data = frame_ptr;
		frame_ptr += OUI_SIZE;
		oui_data = frame_ptr;
		oui_data_size = element_headr->length - OUI_SIZE;
		// Valid Vender specific element ID and OUI
		if (element_headr->id != 221 || memcmp(element_data, oui, OUI_SIZE) != 0)
		{
			return;
		}
		// Call Wi-Fi NFC action input callback
		action_callback_t action_cb = action_callback;
		if (action_cb != NULL)
			action_callback(src_mac, oui_data, oui_data_size);
	}
}

void wifimon_init(uint8_t channel)
{
	beacon_buf = (uint8_t *)malloc(WIFI_NFC_BEACON_MAX_SIZE);
	action_buf = (uint8_t *)malloc(WIFI_NFC_ACTION_MAX_SIZE);
	/* Start WLAN monitor mode: No Easylink */
	mwifi_monitor_reg_cb(wifimon_callback);
	mwifi_monitor_start();
	mwifi_monitor_set_channel(channel);
}

void wifimon_reg_beacon_cb(beacon_callback_t beacon_input)
{
	beacon_callback = beacon_input;
}

void wifimon_reg_action_cb(action_callback_t action_input)
{
	action_callback = action_input;
}

void wifimon_deinit(void)
{
	mwifi_monitor_stop();
	mwifi_monitor_reg_cb(NULL);
	free(beacon_buf);
	free(action_buf);
}

void wifimon_send_beacon(char *ssid, uint8_t *data, uint8_t size)
{
	management_header_t *headr;
	beacon_fixed_params_t *fixed_params;
	info_element_header_t *element_header;
	uint8_t *element_data;
	uint8_t *frame_ptr;
	uint8_t ssid_len;
	uint8_t *buf = beacon_buf;

	ssid_len = strlen(ssid);
	if (ssid_len > 32 || ssid_len < 1 || size > VENDOR_SPEC_DATA_MAX_SIZE)
		return;

	frame_ptr = buf;
	// ======== Management frame's header
	headr = (management_header_t *)frame_ptr;
	memset(buf, 0, sizeof(management_header_t));
	// Beacon's subtype is 0x08
	headr->type = 0x00;
	headr->subtype = 0x08;
	// Beacon is broadcast frame
	memcpy(headr->dst_adr, bc_adr, 6);
	// Beacon's source MAC and BSSID is host's MAC address
	mwifi_get_mac(headr->src_adr);
	mwifi_get_mac(headr->bssid);
	frame_ptr += sizeof(management_header_t);

	// ======== Mangement frame's payload
	fixed_params = (beacon_fixed_params_t *)frame_ptr;
	// -------- Beacon interval (2 bytes)
	fixed_params->beacon_interval = 100;
	// -------- Capability (2 bytes)
	fixed_params->capability = 0x0401;
	frame_ptr += sizeof(beacon_fixed_params_t);
	// --------  SSID element
	element_header = (info_element_header_t *)frame_ptr;
	// ID
	element_header->id = 0; // SSID parameter set (0)
	// length
	element_header->length = ssid_len; // 0 - 32
	frame_ptr += sizeof(info_element_header_t);
	// SSID
	element_data = frame_ptr;
	memcpy(element_data, ssid, ssid_len); // SSID string
	frame_ptr += ssid_len;
	// -------- Vendor Specific information element
	element_header = (info_element_header_t *)frame_ptr;
	// ID
	element_header->id = 221; // "221" is vendor-specific element ID
	// length
	element_header->length = OUI_SIZE + size;
	frame_ptr += sizeof(info_element_header_t);
	// OUI
	element_data = frame_ptr;
	memcpy(element_data, oui, OUI_SIZE);
	frame_ptr += OUI_SIZE;
	// Vendor Specific Data
	memcpy(frame_ptr, data, size);

	// Send beacon frame
	mwifi_monitor_send_frame(buf, sizeof(management_header_t) + sizeof(beacon_fixed_params_t) + sizeof(info_element_header_t) + ssid_len + sizeof(info_element_header_t) + OUI_SIZE + size);
}

/* 
The Action field provides a mechanism for specifying extended management actions. 
The format of the Action field is:
+----------+----------------+
| Category | Action Details |
+----------+----------------+
| 1 byte   | variable       |
+----------+----------------+
We use Vendor-specific (127) here.
The Vendor Specific Action frame is defined for vendor-specific signaling. 
The format of the Vendor Specific Action frame's Action Details is:
+---------+-------------------------+
| OUI     | Vendor Specific Content |
+---------+-------------------------+
| 3 bytes | variable                |
+---------+-------------------------+
The OUI field is a public OUI assigned by the IEEE. It is 3 octets in length. 
It contains the OUI of the entity that has defined the content of the particular vendor-specific action.
The Vendor Specific Content contains vendor-specific field(s). 
We use Vendor Specific information element as it's content:
+------------+---------+---------+----------------------+
| Element ID | Length  | OUI     | Vendor Specific Data	|
+------------+---------+---------+----------------------+
| 1 byte     | 1 bytes | 3 bytes | 0 - 252 bytes        |
+------------+---------+---------+----------------------+
*/
void wifimon_send_action(uint8_t *dst_adr, uint8_t *data, uint8_t size)
{
	management_header_t *headr;
	action_frame_body_header_t *action_frame_header;
	info_element_header_t *element_header;
	uint8_t *element_data;
	uint8_t *frame_ptr;
	uint8_t *buf = action_buf;

	if (size > VENDOR_SPEC_DATA_MAX_SIZE)
		return;

	frame_ptr = buf;
	// ======== Management frame's header
	headr = (management_header_t *)frame_ptr;
	memset(buf, 0, sizeof(management_header_t));
	// Action's subtype is 0x0D
	headr->type = 0x00;
	headr->subtype = 0x0D;
	// Action's destination MAC
	memcpy(headr->dst_adr, dst_adr, 6);
	// Action's source MAC and BSSID is host's MAC address
	mwifi_get_mac(headr->src_adr);
	mwifi_get_mac(headr->bssid);
	frame_ptr += sizeof(management_header_t);

	// ======== Mangement frame's payload
	action_frame_header = (action_frame_body_header_t *)frame_ptr;
	// -------- Action's Category code
	action_frame_header->category = 127; // "127" is vendor-specific action code
	// -------- Action's Details
	// ........ OUI
	memcpy(action_frame_header->oui, oui, OUI_SIZE);
	frame_ptr += sizeof(action_frame_body_header_t);
	// ........ Vendor Specific Content
	// ,,,,,,,, Vendor Specific information element
	element_header = (info_element_header_t *)frame_ptr;
	// Element ID
	element_header->id = 221; // "221" is vendor-specific element ID
	// length
	element_header->length = OUI_SIZE + size;
	frame_ptr += sizeof(info_element_header_t);
	// OUI
	element_data = frame_ptr;
	memcpy(element_data, oui, OUI_SIZE);
	frame_ptr += OUI_SIZE;
	// Vendor Specific Data
	memcpy(frame_ptr, data, size);

	// Send action frame
	mwifi_monitor_send_frame(buf, sizeof(management_header_t) + sizeof(action_frame_body_header_t) + sizeof(info_element_header_t) + OUI_SIZE + size);
}
