/*
 * Copyright (c) 2020 HummingLab.io
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#include "mxos.h"
#include "core_cli.h"
#include "audio_interface.h"

static void change_wifi_conf(const char *ssid, const char *password)
{
	system_context_t *sys_context = system_context();
	mos_mutex_lock(sys_context->flashContentInRam_mutex);
	memset(sys_context->flashContentInRam.mxos_config.ssid, 0 ,
			sizeof(sys_context->flashContentInRam.mxos_config.ssid));
	strncpy(sys_context->flashContentInRam.mxos_config.ssid, ssid, maxSsidLen);

	sys_context->flashContentInRam.mxos_config.channel = 0;
	memset(sys_context->flashContentInRam.mxos_config.bssid, 0x0, 6);
	sys_context->flashContentInRam.mxos_config.security = SECURITY_TYPE_AUTO;

	memset(sys_context->flashContentInRam.mxos_config.key, 0,
			sizeof(sys_context->flashContentInRam.mxos_config.key));
	memset(sys_context->flashContentInRam.mxos_config.user_key, 0,
			sizeof(sys_context->flashContentInRam.mxos_config.user_key));
	strncpy(sys_context->flashContentInRam.mxos_config.key, password, maxKeyLen);
	strncpy(sys_context->flashContentInRam.mxos_config.user_key, password, maxKeyLen);
	sys_context->flashContentInRam.mxos_config.keyLength = strlen(password);
	sys_context->flashContentInRam.mxos_config.user_keyLength = strlen(password);

	sys_context->flashContentInRam.mxos_config.dhcpEnable   = true;
	sys_context->flashContentInRam.mxos_config.configured = allConfigured;
	mos_mutex_unlock(sys_context->flashContentInRam_mutex);
}

static MXOS_CLI_FUNC(cli_wifi)
{
	if (argc == 3) {
		change_wifi_conf(argv[1], argv[2]);
		mxos_system_context_update(mxos_system_context_get());
		mcli_printf("Saved. Please reboot to apply\r\n");
	} else {
		mcli_printf("Invalid Parameter\r\n\r\n");
		mcli_printf("wifi ssid passphrase\r\n");
	}
}

static MXOS_CLI_FUNC(cli_pair)
{
	mcli_printf("Enter Pairing mode...\r\n");
	// TODO
}

static MXOS_CLI_FUNC(cli_record)
{
	mcli_printf("Start recording...\r\n");
	audio_state = STATE_RECORD;
}

static MXOS_CLI_FUNC(cli_play)
{
	mcli_printf("Playing...\r\n");
	audio_state = STATE_PLAY;
}

static mcli_cmd_t main_clis[] = {
	{"wifi", "set wifi ssid and password", cli_wifi},
	{"pair", "start to pair", cli_pair},
	{"play", "play recorded", cli_play},
	{"record", "start to record", cli_record},
};

void core_cli_register(void)
{
	mcli_cmds_add(main_clis, sizeof(main_clis)/sizeof(mcli_cmd_t));
}
