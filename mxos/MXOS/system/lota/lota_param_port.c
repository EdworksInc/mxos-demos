#include "mxos.h"
#include "lota.h"
#include "mkv.h"

WEAK void lota_mkv_reinit(void)
{
    return;
}

WEAK void lota_param_init( void )
{
    mkv_init( );

    return;
}

WEAK void lota_param_write( LOTA_FLASH_PARAM_S *info )
{
    require( info != NULL, exit );

    lota_mkv_reinit( );

    // save kv: lota_ssid, lota_pass, lota_psk, lota_ch
    mkv_item_set( "lota_ssid", info->ssid, sizeof(info->ssid) );
    mkv_item_set( "lota_bssid", info->bssid, sizeof(info->bssid) );
    mkv_item_set( "lota_pass", info->passphrase, sizeof(info->passphrase) );
    mkv_item_set( "lota_psk", info->psk, sizeof(info->psk) );
    mkv_item_set( "lota_ch", &info->channel, sizeof(info->channel) );
    mkv_item_set( "lota_sec", &info->security, sizeof(info->security) );

    exit:
    return;
}

WEAK void lota_param_read( LOTA_FLASH_PARAM_S *info )
{
    int len = 0;

    require( info != NULL, exit );

    len = sizeof(info->ssid);
    mkv_item_get( "lota_ssid", info->ssid, &len );

    len = sizeof(info->bssid);
    mkv_item_get( "lota_bssid", info->bssid, &len );

    len = sizeof(info->passphrase);
    mkv_item_get( "lota_pass", info->passphrase, &len );

    len = sizeof(info->psk);
    mkv_item_get( "lota_psk", info->psk, &len );

    len = sizeof(info->channel);
    mkv_item_get( "lota_ch", &info->channel, &len );

    len = sizeof(info->security);
    mkv_item_get( "lota_sec", &info->security, &len );

    exit:
    return;
}

WEAK void lota_param_delete( void )
{
    mkv_item_delete( "lota_ssid" );
    mkv_item_delete( "lota_bssid" );
    mkv_item_delete( "lota_pass" );
    mkv_item_delete( "lota_psk" );
    mkv_item_delete( "lota_ch" );
    mkv_item_delete( "lota_sec" );

    return;
}

WEAK bool lota_param_is_vaild( void )
{
    int ret = -1;
    int len = 0;
    char ssid[33] = { 0 };

    len = sizeof(ssid);

    ret = mkv_item_get( "lota_ssid", ssid, &len );
    if ( ret == 0 )
    {
        return true;
    } else
    {
        return false;
    }
}

