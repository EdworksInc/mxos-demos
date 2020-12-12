/**
 ******************************************************************************
 * @file    peripheral_names.h
 * @author  Yang Haibo
 * @version V1.0.0
 * @date    06-May-2020
 * @brief   This file provides current module's peripheral names
 ******************************************************************************
 */

#ifndef __PERIPHERAL_NAMES_H__
#define __PERIPHERAL_NAMES_H__

#define GPIO_BASE 0x00802800
#define GPIO_ADDR(pin) (GPIO_BASE + pin * 4)
#define GPIO_HIGH (1<<1)
#define GPIO_LOW  (~(1 << 1))

typedef enum 
{
    GPIO0 = 0,
    GPIO1,
    GPIO6 = 6,
    GPIO7,
    GPIO8,
    GPIO9,
    GPIO10,
    GPIO11,
    GPIO14 = 14,
    GPIO15,
    GPIO16,
    GPIO17,
    GPIO20 = 20,
    GPIO21,
    GPIO22,
    GPIO23,
    GPIO24,
    GPIO26 = 26,
    GPIO28 = 28,   
    GPIONUM,
} GPIO_INDEX ;


enum
{
    UART1 = 0,
    UART2,
};

enum
{
    SPI1 = 0,
};

enum
{
    I2C1 = 0,
    I2C2
};

enum
{
    PWM0 = 0,
    PWM1,
    PWM2,
    PWM3,
    PWM4,
    PWM5,
};

enum
{
    ADC1,
    ADC2,
    ADC3,
    ADC4,
    ADC5,
    ADC6,
};

enum
{
    SDIO1 = 0,
};

#endif
