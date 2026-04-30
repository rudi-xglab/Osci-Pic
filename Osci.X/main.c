/**
  Generated main.c file from MPLAB Code Configurator

  @Company
    Microchip Technology Inc.

  @File Name
    main.c

  @Summary
    This is the generated main.c using PIC24 / dsPIC33 / PIC32MM MCUs.

  @Description
    This source file provides main entry point for system initialization and application code development.
    Generation Information :
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.171.5
        Device            :  PIC24FJ256GB406
    The generated drivers are tested against the following:
        Compiler          :  XC16 v2.10
        MPLAB 	          :  MPLAB X v6.05
*/

/*
    (c) 2020 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/

/**
  Section: Included Files
*/
#include <string.h>

#include "mcc_generated_files/system.h"
#include "mcc_generated_files/delay.h"
#include "mcc_generated_files/spi1.h"
#include "src/MS8607.h"
#include "src/HMC7044.h"
#include "src/FPGA.h"
#include "src/Memory.h"

/*
                         Main application
 */
TEMP_CALIB calib_values;


void SPI_Interrupt_Handler(void)
{
    uint8_t dataTx[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t dataRx[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    SPI1_Exchange8bitBuffer(SystemMemory[ADDR_TEMPERATURE], 8, dataRx);
}

void SlaveI2C_collision()
{
    
}
void SlaveI2C_master()
{
    
}
void SlaveI2C_slave()
{
    
}


int main(void)
{
    long int thp[3], *thp_ptr = &thp[0];

    
    // initialize the device
    SYSTEM_Initialize();
    MS8607_init(&calib_values);
    FPGA_Init(FPGA_ADDRESS);
    
    i2c3_driver_setBusCollisionISR(SlaveI2C_collision);
    i2c3_driver_setMasterI2cISR(SlaveI2C_master);
    i2c3_driver_setSlaveI2cISR(SlaveI2C_slave);

    SS1_FSYNC1_SetInterruptHandler(SPI_Interrupt_Handler);

    
    DELAY_milliseconds(100);

    while (1)
    {
        double tmp;
        MS8607_Read(calib_values, &thp_ptr);
        tmp = thp_ptr[0] / 100.0;
        memcpy(SystemMemory[ADDR_TEMPERATURE], &tmp, sizeof(long double));
        tmp = thp_ptr[1] * 125.0/ 65536.0 - 6.0;
        memcpy(SystemMemory[ADDR_HUMIDITY], &tmp, sizeof(long double));
        tmp = thp_ptr[2] / 100.0;
        memcpy(SystemMemory[ADDR_PRESSURE], &tmp, sizeof(long double));

        double stocazzo = 1;
        
        unsigned char val;
        HMC7044_Read(0x0078, &val);     // 0x01
        HMC7044_Read(0x0079, &val);     // 0x52
        HMC7044_Read(0x007A, &val);     // 0x04
        
        HMC7044_Read(0x0082, &val);     // Current PLL1 status
        HMC7044_Read(0x008F, &val);     // Current PLL2 status
        
        
        
        HMC7044_Write(0x00F8, 0x19);    // Configure output 4 (P) as CMOS output
        HMC7044_Write(0x010C, 0x19);    // Configure output 6 (P) as CMOS output
        HMC7044_Write(0x0134, 0x1A);    // Configure output 10 (N) as CMOS output
        HMC7044_Write(0x0152, 0x19);    // Configure output 13 (P) as CMOS output
        
        DELAY_milliseconds(1000);
    }

    return 1;
}
/**
 End of File
*/

