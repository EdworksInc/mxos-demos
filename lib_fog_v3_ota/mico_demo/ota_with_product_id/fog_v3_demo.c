#include "mico.h"
#include "user_config.h"
#include "user_ota.h"
#include "common_api.h"

#define app_log(format, ...)                    custom_log("fog_v3_demo", format, ##__VA_ARGS__)

static mico_semaphore_t wait_sem = NULL;
USER_OTA_CONTEXT user_ota_context;

static void micoNotify_WifiStatusHandler( WiFiEvent status, void* const inContext )
{
    UNUSED_PARAMETER( inContext );
    switch ( status )
    {
        case NOTIFY_STATION_UP:
            mico_rtos_set_semaphore( &wait_sem );
            break;
        case NOTIFY_STATION_DOWN:
            case NOTIFY_AP_UP:
            case NOTIFY_AP_DOWN:
            break;
    }
}

void wifi_module_ota_state_callback( FOG_V3_OTA_STATE_E state, uint32_t sys_args )
{
    FOG_V3_OTA_SUCCESS_INFO_S *ota_info = NULL;

    if ( FOG_V3_OTA_STATE_MD5_SUCCESS == state )
    {
        require( ota_info != NULL, exit );

        app_log("ota filed download and check success, file len: %ld, crc16:%d", ota_info->ota_len, ota_info->crc );

        user_ota_upload_log_with_product_id( user_ota_context.ota_task_id );

        mico_ota_switch_to_new_fw( ota_info->ota_len, ota_info->crc );
        MicoSystemReboot( );
    }

    exit:
    return;
}

int application_start( void )
{
    OSStatus err = kGeneralErr;
    bool is_need_ota = false;

    mico_rtos_init_semaphore( &wait_sem, 1 );

    /*Register user function for MiCO nitification: WiFi status changed */
    err = mico_system_notify_register( mico_notify_WIFI_STATUS_CHANGED, (void *) micoNotify_WifiStatusHandler, NULL );
    require_noerr( err, exit );

    /* Start MiCO system functions according to mico_config.h*/
    mico_system_init( mico_system_context_init( 0 ) );

    mico_rtos_get_semaphore( &wait_sem, MICO_WAIT_FOREVER );

    err = user_ota_check_with_product_id( &is_need_ota, &user_ota_context );
    require_noerr( err, exit );

    if ( is_need_ota == true )
    {
        err = user_ota_start( &user_ota_context, wifi_module_ota_state_callback );
        require_noerr( err, exit );
    }

    exit:
    return err;
}

