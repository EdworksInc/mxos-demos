/*
 * Copyright (c) 20209 HummingLab.io
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */
#pragma once

#ifndef MXOS_CLI_FUNC
#define MXOS_CLI_FUNC(name)	void name(int argc, char* argv[])
#endif

#define STATE_NONE 0
#define STATE_RECORD 1
#define STATE_PLAY 2

extern int audio_state;
void core_cli_register(void);
