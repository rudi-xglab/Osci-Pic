/* 
 * File:   RNWF02.c
 * Author: Rudi.Lussana
 *
 * Created on December 20, 2025, 3:47 PM
 */

#ifndef STUSB4710_C
#define	STUSB4710_C

#include "../mcc_generated_files/i2c2.h"
#include "../mcc_generated_files/delay.h"

void STUSB4710_init (void)
{
    uint8_t pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x28;
    I2C2_MESSAGE_STATUS pstatus;
    
    DELAY_milliseconds(50);
    
    
    
    length = 1;
    pdata[0] = 0x06;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    DELAY_milliseconds(10);
    
    length = 10;    
    I2C2_MasterRead(pdata, length, address, &pstatus);
    
    // Busy wait
    unsigned char wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 200)
        DELAY_microseconds(100);
}




#endif	/* STUSB4710_C */

