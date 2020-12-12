#include "mxos.h"
#include "pwm_driver.h"

WEAK void platform_pwm_init(void)
{
    return;
}

WEAK void platform_set_c(float value)
{
    return;
}

WEAK void platform_set_w(float value)
{
    return;
}

WEAK void platform_set_cw(float color_temperature, float brightness)
{
    float c = (color_temperature / 100.0) * brightness;
    float w = brightness - c;
}

WEAK void platform_set_red(float value)
{
    return;
}

WEAK void platform_set_green(float value)
{
    return;
}

WEAK void platform_set_blue(float value)
{
    return;
}

WEAK void platform_set_rgb(float red, float green, float blue)
{
    return;
}

platform_timer_id platform_timer_new(uint32_t timeout, platform_timer_handler_t function, bool repeat, void* arg)
{
    return mos_timer_new(timeout, function, repeat, arg);
}

void platform_timer_delete(platform_timer_id id)
{
    mos_timer_delete(id);
}

void platform_timer_start(platform_timer_id id)
{
    mos_timer_start(id);
}

void platform_timer_stop(platform_timer_id id)
{
    mos_timer_stop(id);
}

void platform_timer_change(platform_timer_id id, uint32_t timeout)
{
    mos_timer_change(id, timeout);
}

bool platform_timer_is_runing(platform_timer_id id)
{
    return mos_timer_is_runing(id);
}

void platform_timer_reset(platform_timer_id id)
{
    mos_timer_reset(id);
}








