#include "../mcc_generated_files/i2c2.h"
#include "../mcc_generated_files/delay.h"

unsigned char channel = 3;

void MCP3428_init(void)
{
    uint8_t pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x68;
    I2C2_MESSAGE_STATUS pstatus;
    
    DELAY_milliseconds(50);
    
    // Initialization
    pdata[0] = (channel << 5) | 0b10011000;      // 1, ch1, ch0, single, rate1, rate0, gain1, gain0
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    // Busy wait
    unsigned char wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 200)
        DELAY_microseconds(100);
        
}

void MCP3428_Read(unsigned int **voltage)
{
    unsigned char pdata [10];
    uint8_t length = 0;
    uint16_t address = 0x68;
    I2C2_MESSAGE_STATUS pstatus;
    uint8_t gain [4] = {3, 3, 3, 0};
    
    length = 3;    
    I2C2_MasterRead(pdata, length, address, &pstatus);

    // Busy wait
    unsigned char wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 250)
        DELAY_microseconds(100);
    
    (*voltage)[channel] = (pdata[0] << 8) | pdata[1];
    //*ch = channel;
        
    if (channel == 3)
        channel = 0;
    else
        ++channel;    
    
    // Initialization
    pdata[0] = (channel << 5) | 0b10011000 | (gain[channel] & 0x3);      // 1, ch1, ch0, single, rate1, rate0, gain1, gain0
    length = 1;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    // Busy wait
    wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 250)
        DELAY_microseconds(100);
    
}