/**
 ******************************************************************************
 * @file    dc_motor.c
 * @author  Eshen Wang
 * @version V1.0.0
 * @date    1-May-2015
 * @brief   dc motor operation.
 ******************************************************************************
 *  UNPUBLISHED PROPRIETARY SOURCE CODE
 *  Copyright (c) 2016 MXCHIP Inc.
 *
 *  The contents of this file may not be disclosed to third parties, copied or
 *  duplicated in any form, in whole or in part, without the prior written
 *  permission of MXCHIP Corporation.
 ******************************************************************************
 */

#include "mxos_platform.h"
#include "dc_motor.h"

#define dc_motor_log(M, ...) custom_log("DC_MOTOR", M, ##__VA_ARGS__)
#define dc_motor_log_trace() custom_log_trace("DC_MOTOR")

 
/*------------------------------ USER INTERFACES -----------------------------*/
int dc_motor_init(void)
{
  #if DC_MOTOR_USE_PWM
  merr_t err;
  err = mhal_pwm_open(DC_MOTOR_PWM, DC_MOTOR_PWM_POLARITY, DC_MOTOR_PIN);
  mhal_pwm_set_freq(DC_MOTOR_PWM, DC_MOTOR_PWM_FREQUENCY);
  return err;
  #else
  return mhal_gpio_open( DC_MOTOR_PIN, OUTPUT_PUSH_PULL );
  #endif
}

int dc_motor_set(int value)
{
  #if DC_MOTOR_USE_PWM
  mhal_pwm_set_duty(DC_MOTOR_PWM, value);
  #else
  if (0 == value) {
    mhal_gpio_low( DC_MOTOR_PIN );
  } 
  else {
    mhal_gpio_high( DC_MOTOR_PIN );
  }
  #endif
  
  return 0;
}
