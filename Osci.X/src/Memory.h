/* 
 * File:   Memory.h
 * Author: Rudi.Lussana
 *
 * Created on April 29, 2026, 11:03 AM
 */

#ifndef MEMORY_H
#define	MEMORY_H


#define MEMORY_DEPTH        256     // Address space: 0x00 to 0xFF
#define ADDR_TEMPERATURE    0x10    // Double: 8 bytes
#define ADDR_HUMIDITY       0x18    // Double: 8 bytes
#define ADDR_PRESSURE       0x20    // Double: 8 bytes

uint8_t SystemMemory [MEMORY_DEPTH];



#endif	/* MEMORY_H */

