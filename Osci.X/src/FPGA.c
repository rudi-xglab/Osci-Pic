#include "FPGA.h"

unsigned char *FPGA_i2c_address;

void FPGA_Init(unsigned char address)
{
    FPGA_i2c_address = (unsigned char *)malloc(sizeof(unsigned char));
    *FPGA_i2c_address = address;
}


/*void I2CWait(I2C2_MESSAGE_STATUS pstatus)
{
    // Busy wait
    unsigned int wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 100)
        DELAY_microseconds(100);
    //DELAY_milliseconds(10);
}*/

void Test_Write()
{
    
    uint8_t pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x21;
    I2C2_MESSAGE_STATUS pstatus;
        
    // Test stuff...
    pdata[0] = 0x12;
    pdata[1] = 0x5A;
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    I2CWait(pstatus);
}

int FPGA_Write(unsigned char peripheral, unsigned int address, unsigned char len, unsigned char *data)
{
    uint8_t pdata [67];
    uint8_t length = 0;
    I2C2_MESSAGE_STATUS pstatus;
    
    if (len > 64)
        return -1;
        
    pdata[0] = peripheral;
    pdata[1] = (address & 0xFF00) >> 8;
    pdata[2] = (address & 0x00FF);
    memcpy((void *)&pdata[2], (void *)data, len);
    length = len + 3; 
    I2C2_MasterWrite(pdata, length, *FPGA_i2c_address, &pstatus);
    
    I2CWait(pstatus);
}

int FPGA_Read(unsigned char peripheral, unsigned int address, unsigned char len, unsigned char *data)
{
    uint8_t pdata [64];
    uint8_t length = 0;
    I2C2_MESSAGE_STATUS pstatus;
        
    if (len > 64)
        return -1;
    
    pdata[0] = peripheral;
    pdata[1] = (address & 0xFF00) >> 8;
    pdata[2] = (address & 0x00FF);
    length = 3; 
    I2C2_MasterWrite(pdata, length, *FPGA_i2c_address, &pstatus);
    I2CWait(pstatus);
    
    length = len;
    I2C2_MasterRead(pdata, length, *FPGA_i2c_address, &pstatus);
    I2CWait(pstatus);    
    memcpy((void *)data, (void *)&pdata[0], len);
    
    I2CWait(pstatus);
}