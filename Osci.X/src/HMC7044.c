#include "HMC7044.h"
#include "FPGA.h"

int HMC7044_Read(unsigned int address, unsigned char *value)
{
    FPGA_Read(PERIPHERAL_HMC7044, address, 1, value);
}


int HMC7044_Write(unsigned int address, unsigned char value)
{
    FPGA_Write(PERIPHERAL_HMC7044, address, 1, value);
}