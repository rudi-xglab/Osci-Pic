/* 
 * File:   24CW1280.h
 * Author: Rudi.Lussana
 *
 * Created on January 14, 2026, 3:15 PM
 */

#ifndef D24CW1280_H
#define	D24CW1280_H


void M24CW1280_ReadByte(unsigned short address, unsigned char *value);
void M24CW1280_WriteByte(unsigned short address, unsigned char value);

void M24CW1280_ReadDouble(unsigned short address, long double *val);
void M24CW1280_WriteDouble(unsigned short address, long double val);

void M24CW1280_ReadString(unsigned short address, unsigned char *string, unsigned char length);
void M24CW1280_WriteString(unsigned short address, unsigned char *string, unsigned char length);


#endif	/* D24CW1280_H */

