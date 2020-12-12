/**
 ******************************************************************************
 * @file    os.c
 * @author  Yang Haibo
 * @version V1.0.0
 * @date    20-May-2019
 * @brief   MOS demo!
 ******************************************************************************
 *
 *  The MIT License
 *  Copyright (c) 2019 MXCHIP Inc.
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is furnished
 *  to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in
 *  all copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 *  WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
 *  IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 ******************************************************************************
 */

#include "mxos.h"
#include "prj\sensor\dth11\DTH11.h"

#define app_log(M, ...) MXOS_LOG(CONFIG_APP_DEBUG, "Sensor", M, ##__VA_ARGS__)


/* demo DTH11 */

static void sensor_demo(void)
{
	  merr_t err = kNoErr;
    uint8_t dth11_temp_data = 0;
    uint8_t dth11_hum_data  = 0;
    err = DHT11_Init();
    require_noerr_action( err, exit, app_log("Error : unable to Init DTH11") );
    
  exit:
    return 0;    
}



int main(void)
{       
	  merr_t err = kNoErr;
    uint8_t dth11_temp_data = 0;
    uint8_t dth11_hum_data  = 0;
    err = DHT11_Init();
    require_noerr_action( err, exit, app_log("Error : unable to Init DTH11") );
    
    app_log("Demo Sensor - DTH11");
    while(1) {
        mos_sleep(1);
        err = DHT11_Read_Data(&dth11_temp_data, &dth11_hum_data);        
        require_noerr_action( err, exit, app_log("Error : Can't Read Data") );
        app_log("DTH11  T: %3.1f C  H: %3.1f %", (float)dth11_temp_data, (float)dth11_hum_data);
    }

  exit:
    return 0;
}
