/**
 ******************************************************************************
 * @file    mxos_system_para_storage.c
 * @author  William Xu
 * @version V1.0.0
 * @date    05-May-2014
 * @brief   This file provide functions to read and write configuration data on
 *          nonvolatile memory.
 ******************************************************************************
 *
 *  UNPUBLISHED PROPRIETARY SOURCE CODE
 *  Copyright (c) 2016 MXCHIP Inc.
 *
 *  The contents of this file may not be disclosed to third parties, copied or
 *  duplicated in any form, in whole or in part, without the prior written
 *  permission of MXCHIP Corporation.
 ******************************************************************************
 */

#include "mxos.h"
#include "mxos_system.h"
#include "system_internal.h"
#include "CheckSumUtils.h"
#include "mkv.h"

/* Update seed number every time*/
static int32_t seedNum = 0;

#define mxos_configIG_SIZE     ( sizeof(system_config_t) - sizeof( boot_table_t ) )
#define CRC_SIZE      ( 2 )

system_context_t* sys_context = NULL;
static mos_mutex_id_t para_flash_mutex = NULL;
//#define para_log(M, ...) custom_log("MXOS Settting", M, ##__VA_ARGS__)

#define para_log(M, ...)

WEAK void appRestoreDefault_callback(void *user_data, uint32_t size)
{

}

mxos_Context_t* system_context_init( void )
{
  void *user_config_data = NULL;

  if (mkv_init() != 0)
    return NULL;

  if( sys_context !=  NULL) {
    free( sys_context );
    sys_context = NULL;
  }

  sys_context = calloc( 1, sizeof(system_context_t) );
  require( sys_context, exit );

  para_log( "Init context: len=%d", sizeof(system_context_t));
  
  sys_context->flashContentInRam_mutex = mos_mutex_new( );
  para_flash_mutex = mos_mutex_new( );
  MXOSReadConfiguration( sys_context );

  if(sys_context->flashContentInRam.mxos_config.magic_number != SYS_MAGIC_NUMBR){
    para_log("Magic number error, restore to default");
#ifdef MFG_MODE_AUTO
    MICORestoreMFG( );
#else
    mxos_system_context_restore( (mxos_Context_t *)sys_context );
#endif
  }

exit:
  return &sys_context->flashContentInRam;
}

mxos_Context_t* mxos_system_context_get( void )
{
  return &sys_context->flashContentInRam;
}

#define MKV_ITEM_SET(name) \
do \
{ \
  require(mkv_item_set(#name, &mxos_configig->name, sizeof(mxos_configig->name)) == 0, exit); \
} while (0)

static merr_t internal_update_config( system_context_t * const inContext )
{
  merr_t err = kGeneralErr;
  mxos_config_t *mxos_configig = &inContext->flashContentInRam.mxos_config;
#ifdef MXOS_EXTRA_AP
  int i;
  char name[18];
#endif
  
  /*Device identification*/
  MKV_ITEM_SET(name);
  /*Wi-Fi configuration*/
  MKV_ITEM_SET(ssid);
  MKV_ITEM_SET(user_key);
  MKV_ITEM_SET(user_keyLength);
  MKV_ITEM_SET(key); 
  MKV_ITEM_SET(keyLength);
  MKV_ITEM_SET(bssid);
  MKV_ITEM_SET(channel);
  MKV_ITEM_SET(security);
  /*Power save configuration*/
  MKV_ITEM_SET(rfPowerSaveEnable);
  MKV_ITEM_SET(mcuPowerSaveEnable);
  /*Local IP configuration*/
  MKV_ITEM_SET(dhcpEnable);
  MKV_ITEM_SET(localIp);
  MKV_ITEM_SET(netMask);
  MKV_ITEM_SET(gateWay);
  MKV_ITEM_SET(dnsServer);
  /*EasyLink configuration*/
  MKV_ITEM_SET(configured);
  /*Services in MXOS system*/
  MKV_ITEM_SET(magic_number);
  /*Update seed number when configuration is changed*/
  MKV_ITEM_SET(seed);
#ifdef MXOS_EXTRA_AP
    system_log("save extra ssid");
    for(i=0; i<5; i++) {
      if (mxos_configig->extra_ap[i].valid == 0)
        continue;
      sprintf(name, "extra_ssid%d", i);
      mkv_item_set(name, mxos_configig->extra_ap[i].ssid, maxSsidLen+1);
      sprintf(name, "extra_key%d", i);
      mkv_item_set(name, mxos_configig->extra_ap[i].key, maxKeyLen+1);
      sprintf(name, "extra_keylen%d", i);
      mkv_item_set(name, &mxos_configig->extra_ap[i].key_len, 1);
    }
#endif

  err = kNoErr;
  
exit:
  return err;
}

merr_t mxos_system_context_restore( mxos_Context_t * const inContext )
{ 
  merr_t err = kNoErr;
  require_action( inContext, exit, err = kNotPreparedErr );

  /*wlan configration is not need to change to a default state, use easylink to do that*/
  memset(&sys_context->flashContentInRam, 0x0, sizeof(system_config_t));
  sprintf(sys_context->flashContentInRam.mxos_config.name, DEFAULT_NAME);
  sys_context->flashContentInRam.mxos_config.configured = unConfigured;
  sys_context->flashContentInRam.mxos_config.rfPowerSaveEnable = false;
  sys_context->flashContentInRam.mxos_config.mcuPowerSaveEnable = false;
  sys_context->flashContentInRam.mxos_config.magic_number = SYS_MAGIC_NUMBR;
  sys_context->flashContentInRam.mxos_config.seed = seedNum;
#ifdef MXOS_BLUETOOTH_ENABLE
  memset(&sys_context->flashContentInRam.bt_config, 0xFF, sizeof(mxos_bt_config_t));
#endif

  para_log("Restore to default");

exit:
  return err;
}

#ifdef MFG_MODE_AUTO
merr_t MXOSRestoreMFG( void )
{ 
  merr_t err = kNoErr;
  require_action( sys_context, exit, err = kNotPreparedErr );

  /*wlan configration is not need to change to a default state, use easylink to do that*/
  sprintf(sys_context->flashContentInRam.mxos_config.name, DEFAULT_NAME);
  sys_context->flashContentInRam.mxos_config.configured = mfgConfigured;
  sys_context->flashContentInRam.mxos_config.magic_number = SYS_MAGIC_NUMBR;

  /*Application's default configuration*/
  appRestoreDefault_callback();

  err = internal_update_config( sys_context );
  require_noerr(err, exit);

exit:
  return err;
}
#endif

#define MKV_ITEM_GET(name) \
do \
{ \
  n = sizeof(mxos_configig->name); \
  mkv_item_get(#name, &mxos_configig->name, &n); \
} while (0)

merr_t MXOSReadConfiguration(system_context_t *inContext)
{
  int n;
#ifdef MXOS_EXTRA_AP
  int i;
  char name[18];
#endif
  mxos_config_t *mxos_configig = &inContext->flashContentInRam.mxos_config;

  /*Device identification*/
  MKV_ITEM_GET(name);
  /*Wi-Fi configuration*/
  MKV_ITEM_GET(ssid);
  MKV_ITEM_GET(user_key);
  MKV_ITEM_GET(user_keyLength);
  MKV_ITEM_GET(key); 
  MKV_ITEM_GET(keyLength);
  MKV_ITEM_GET(bssid);
  MKV_ITEM_GET(channel);
  MKV_ITEM_GET(security);
  /*Power save configuration*/
  MKV_ITEM_GET(rfPowerSaveEnable);
  MKV_ITEM_GET(mcuPowerSaveEnable);
  /*Local IP configuration*/
  MKV_ITEM_GET(dhcpEnable);
  MKV_ITEM_GET(localIp);
  MKV_ITEM_GET(netMask);
  MKV_ITEM_GET(gateWay);
  MKV_ITEM_GET(dnsServer);
  /*EasyLink configuration*/
  MKV_ITEM_GET(configured);
  /*Services in MXOS system*/
  MKV_ITEM_GET(magic_number);
  /*Update seed number when configuration is changed*/
  MKV_ITEM_GET(seed);
#ifdef MXOS_EXTRA_AP
  memset(mxos_configig->extra_ap, 0, sizeof(mxos_configig->extra_ap));
  for(i=0; i<5; i++) {
    n = maxSsidLen+1;
    sprintf(name, "extra_ssid%d", i);
    if (mkv_item_get(name, mxos_configig->extra_ap[i].ssid, &n) != kNoErr) {
        mxos_configig->extra_ap[i].valid = 0;
        continue;
    }
    n = maxKeyLen+1;
    sprintf(name, "extra_key%d", i);
    mkv_item_get(name, mxos_configig->extra_ap[i].key, &n);
    n = 1;
    sprintf(name, "extra_keylen%d", i);
    mkv_item_get(name, &mxos_configig->extra_ap[i].key_len, &n);
    mxos_configig->extra_ap[i].valid = 1;
    system_log("extra AP %d: %s:%s(%d)", i, mxos_configig->extra_ap[i].ssid, mxos_configig->extra_ap[i].key,
        mxos_configig->extra_ap[i].key_len);
  }
#endif

  return kNoErr;
}

merr_t mxos_system_context_update( mxos_Context_t *in_context )
{
  merr_t err = kNoErr;
  require_action( in_context, exit, err = kNotPreparedErr );

  sys_context->flashContentInRam.mxos_config.seed = ++seedNum;

  err = internal_update_config( sys_context );
  require_noerr(err, exit);

exit:
  return err;
}





//static mxos_Context_t * inContext=0;
/******************************************************
 *               Function Definitions
 ******************************************************/
merr_t mxos_ota_switch(uint32_t ota_len, uint16_t ota_crc);

merr_t mxos_ota_switch_to_new_fw( int ota_data_len, uint16_t ota_data_crc )
{
  return mxos_ota_switch(ota_data_len, ota_data_crc);
}
