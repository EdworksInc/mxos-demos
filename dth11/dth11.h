#ifndef __DHT11_H_
#define __DHT11_H_
 
#include "mxos_common.h"
// #include "mxos_board.h"


#ifndef DHT11_DATA
#define DHT11_DATA             MODULE_PIN_34
#endif

// Set GPIO Direction
#define DHT11_IO_IN()          mhal_gpio_open( DHT11_DATA, INPUT_PULL_UP );                                         
#define DHT11_IO_OUT()         mhal_gpio_open( DHT11_DATA, OUTPUT_PUSH_PULL );

// Set Data output state
#define DHT11_DATA_Clr()       mhal_gpio_low(DHT11_DATA) 
#define DHT11_DATA_Set()       mhal_gpio_high(DHT11_DATA)

// get DATA input state
#define DHT11_DQ_IN            mhal_gpio_value(DHT11_DATA)

//-------------------------------- USER INTERFACES -----------------------------

uint8_t DHT11_Init(void); //Init DHT11


uint8_t DHT11_Read_Data(uint8_t *temperature,uint8_t *humidity); 

uint8_t DHT11_Read_Byte(void);//Read One Byte


uint8_t DHT11_Read_Bit(void);//Read One Bit


uint8_t DHT11_Check(void);


void DHT11_Rst(void);


void Delay_ms(uint16_t nms);


void Delay_us(uint32_t nus);
// delay func
//void Delay_Init(uint8_t SYSCLK);
#endif  // __DHT11_H_
