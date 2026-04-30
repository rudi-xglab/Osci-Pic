#include "../mcc_generated_files/i2c1.h"
#include "../mcc_generated_files/delay.h"


void AHT20_init(void)
{
    uint8_t pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x38;
    I2C1_MESSAGE_STATUS pstatus;
    
    DELAY_milliseconds(50);
    
    // Initialization
    pdata[0] = 0xBE;
    pdata[1] = 0x08;
    pdata[2] = 0x00;
    length = 3;    
    I2C1_MasterWrite(pdata, length, address, &pstatus);
    
    DELAY_milliseconds(20);
    
    // Trigger measurement
    pdata[0] = 0xAC;
    pdata[1] = 0x33;
    pdata[2] = 0x00;
    length = 3;    
    I2C1_MasterWrite(pdata, length, address, &pstatus);

    DELAY_milliseconds(100);
    
}

void AHT20_Read(long int *temperature, long int *humidity)
{
    unsigned char pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x38;
    I2C1_MESSAGE_STATUS pstatus;
    
    length = 7;    
    I2C1_MasterRead(pdata, length, address, &pstatus);

    // Busy wait
    //while (pstatus == I2C1_MESSAGE_PENDING)
    //    DELAY_microseconds(100);
    DELAY_milliseconds(100);
    
    *temperature = ((((long int)pdata[3] & 15) << 16) | ((long int)pdata[4] << 8) | ((long int)pdata[5]));
    *humidity = (((long int)pdata[1] << 12) | ((long int)pdata[2] << 4) | ((long int)pdata[3] >> 4));
    //*temperature = (float)t / 1048576.0 * 200.0 - 50.0;
    //*humidity = (float)h / 1048576.0 * 100.0;
    
    // Trigger new measurement
    pdata[0] = 0xAC;
    pdata[1] = 0x33;
    pdata[2] = 0x00;
    length = 3;    
    I2C1_MasterWrite(pdata, length, address, &pstatus);
    
    // Busy wait
    //while (pstatus == I2C1_MESSAGE_PENDING)
    //    DELAY_microseconds(100);
    
    DELAY_milliseconds(100);
}