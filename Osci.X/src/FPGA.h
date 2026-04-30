/* 
 * File:   FPGA.h
 * Author: Rudi.Lussana
 *
 * Created on April 29, 2026, 1:22 PM
 */

#ifndef FPGA_H
#define	FPGA_H

#include "../mcc_generated_files/i2c2.h"

#define FPGA_ADDRESS 0x21

#define PERIPHERAL_HMC7044 0x31

void FPGA_Init(unsigned char address);
void Test_Write();

int FPGA_Write(unsigned char peripheral, unsigned int address, unsigned char len, unsigned char *data);
int FPGA_Read(unsigned char peripheral, unsigned int address, unsigned char len, unsigned char *data);


#endif	/* FPGA_H */

