/* 
 * File:   HMC7044.h
 * Author: Rudi.Lussana
 *
 * Created on April 30, 2026, 10:33 AM
 */

#ifndef HMC7044_H
#define	HMC7044_H


int HMC7044_Read(unsigned int address, unsigned char *value);
int HMC7044_Write(unsigned int address, unsigned char value);

#endif	/* HMC7044_H */

