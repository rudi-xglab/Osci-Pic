#include "../mcc_generated_files/i2c2.h"
#include "../mcc_generated_files/delay.h"
#include "MS8607.h"

void I2CWait(I2C2_MESSAGE_STATUS pstatus)
{
    // Busy wait
    unsigned int wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 100)
        DELAY_microseconds(100);
    //DELAY_milliseconds(10);
}

void MS8607_init(TEMP_CALIB *calib_values)
{
    uint8_t pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x76;
    I2C2_MESSAGE_STATUS pstatus;
        
    // Reset sequence
    pdata[0] = 0x1E;
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    I2CWait(pstatus);
    
    // Read Calib values
    unsigned char i;
    for (i = 0; i < 0x7; ++i)
    {
        length = 1;
        pdata[0] = 0xA2 + i*2;
        I2C2_MasterWrite(pdata, length, address, &pstatus);
        I2CWait(pstatus);
        
        length = 2;
        I2C2_MasterRead(pdata, length, address, &pstatus);
        I2CWait(pstatus);
        calib_values->C_val[i] = (long long)pdata[0] << 8 | (long long)pdata[1];
    }
    
    /*
    // Read P & T sequence ?
    
    // Initiate P, T conversion
    pdata[0] = 0x48;
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);

    DELAY_milliseconds(100);
     * */
    
}

void MS8607_Read(TEMP_CALIB calib_values, long int ** thp)
{
    unsigned char pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x76;
    I2C2_MESSAGE_STATUS pstatus;
            
    // Initiate P, T read sequence
    pdata[0] = 0x00;
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    I2CWait(pstatus);
    
    length = 2;    
    I2C2_MasterRead(pdata, length, address, &pstatus);
    
    I2CWait(pstatus);
    
    // Start temperature conversion
    address = 0x76;
    pdata[0] = 0x58;
    length = 1;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    // Read temperature
    address = 0x76;
    pdata[0] = 0x00;
    length = 1;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    length = 3;
    I2C2_MasterRead(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    long long d2 = (long long)pdata[0] << 16 | (long long)pdata[1] <<8 | (long long)pdata[2] << 0;
    long long dT = d2 - (calib_values.C_val[4] << 8);
    long long TEMP = 2000 + ((dT * calib_values.C_val[5]) >> 23);
    (*thp)[0] = TEMP;
    
    
    // Start pressure conversion
    address = 0x76;
    pdata[0] = 0x48;
    length = 1;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    // Read pressure
    address = 0x76;
    pdata[0] = 0x00;
    length = 1;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    length = 3;
    I2C2_MasterRead(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    long int d1 = (long long)pdata[0] << 16 | (long long)pdata[1] <<8 | (long long)pdata[2] << 0;
    long long OFF = (calib_values.C_val[1] << 17) + ((calib_values.C_val[3] * dT) >> 6);
    long long SENS = (calib_values.C_val[0] << 16) + ((calib_values.C_val[2] * dT) >> 7);
    
    
    (*thp)[2] = (((d1 * SENS) >> 21) - OFF) >> 15;
   
    
    //*pressure = *pressure * calib_values.C_val[0] / 2 / 1048576 - calib_values.C_val[1];
    
    
    // Read humidity
    address = 0x40;
    pdata[0] = 0xe5;
    length = 1;
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    
    length = 3;
    I2C2_MasterRead(pdata, length, address, &pstatus);
    I2CWait(pstatus);
    (*thp)[1] = pdata[0] << 8 | pdata[1];

}