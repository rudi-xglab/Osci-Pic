#include "../mcc_generated_files/i2c2.h"
#include "../mcc_generated_files/delay.h"


void M24CW1280_ReadByte(unsigned short addr, unsigned char *value)
{
    unsigned char pdata [2];
    uint8_t length = 0;
    uint16_t address = 0x50;
    I2C2_MESSAGE_STATUS pstatus;
    
    // Set address
    pdata[0] = (addr >> 8) & 0x3F;
    pdata[1] = addr & 0xFF;
    length = 2;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    // Busy wait
    unsigned char wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 200)
        DELAY_microseconds(100);
    
    length = 1;    
    I2C2_MasterRead(pdata, length, address, &pstatus);

    // Busy wait
    wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 200)
        DELAY_microseconds(100);
    *value = pdata[0];
    
}
void M24CW1280_WriteByte(unsigned short addr, unsigned char value)
{
    unsigned char pdata [3];
    uint8_t length = 0;
    uint16_t address = 0x50;
    I2C2_MESSAGE_STATUS pstatus;
    
    // Set address
    pdata[0] = (addr >> 8) & 0x3F;
    pdata[1] = addr & 0xFF;
    pdata[2] = value;
    length = 3;    
    I2C2_MasterWrite(pdata, length, address, &pstatus);
    
    // Busy wait
    unsigned char wait = 0;
    while (pstatus == I2C2_MESSAGE_PENDING && wait++ < 200)
        DELAY_microseconds(100);
    DELAY_milliseconds(5);
}


void M24CW1280_ReadDouble(unsigned short address, long double *val)
{
    unsigned char i, val_long[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    for (i = 0; i < 8; ++i)
        M24CW1280_ReadByte(address++, &val_long[i]);
    memcpy((void *)val, (void *)val_long, 8);
}

void M24CW1280_WriteDouble(unsigned short address, long double val)
{
    unsigned char i, val_long[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    memcpy((void *)val_long, (void *)&val, 8);
    for (i = 0; i < 8; ++i)
        M24CW1280_WriteByte(address++, val_long[i]);    
}

void M24CW1280_ReadString(unsigned short address, unsigned char *string, unsigned char length)
{
    unsigned char i;
    for (i = 0; i < length; ++i)
    {
        M24CW1280_ReadByte(address++, &string[i]);
        if (string[i] == '\0')
            break;
    }
    while (i < length)
        string[i++] = '\0';
}

void M24CW1280_WriteString(unsigned short address, unsigned char *string, unsigned char length)
{
    unsigned char i;
    for (i = 0; i < length; ++i)
    {
        M24CW1280_WriteByte(address++, string[i]);
        if (string[i] == '\0')
            break;
    }
    while (i < length)
    {
        M24CW1280_WriteByte(address++, '\0');
        ++i;
    }
    
}
