#ifndef __PWM_DRIVER_H__
#define __PWM_DRIVER_H__

#include "mxos.h"

WEAK void platform_pwm_init(void);
WEAK void platform_set_c(float value);
WEAK void platform_set_w(float value);
WEAK void platform_set_cw(float color_temperature, float brightness);
WEAK void platform_set_red(float value);
WEAK void platform_set_green(float value);
WEAK void platform_set_blue(float value);
WEAK void platform_set_rgb(float red, float green, float blue);

typedef void* platform_timer_id;
typedef void (*platform_timer_handler_t)(void* arg);

platform_timer_id platform_timer_new(uint32_t timeout, platform_timer_handler_t function, bool repeat, void* arg);

void platform_timer_delete(platform_timer_id id);

void platform_timer_start(platform_timer_id id);

void platform_timer_stop(platform_timer_id id);

void platform_timer_change(platform_timer_id id, uint32_t timeout);

bool platform_timer_is_runing(platform_timer_id id);

void platform_timer_reset(platform_timer_id id);

#endif
