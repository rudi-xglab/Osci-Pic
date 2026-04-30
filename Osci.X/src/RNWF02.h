/* 
 * File:   RNWF02.h
 * Author: Rudi.Lussana
 *
 * Created on December 20, 2025, 3:53 PM
 */

#ifndef RNWF02_H
#define	RNWF02_H

#include <stdbool.h>

typedef struct {
    unsigned char *send_str[8];
    unsigned char send_pointer;    
    bool send_commit;
    unsigned char *receive_str[8];
    int receive_len[8];
    unsigned char receive_pointer;   
} uart_comm;



void RNWF02_init (uart_comm *uart_communication_struct);
void RNWF02_Write (const char *str, bool terminate);
int RNWF02_Read (const char *str);

int RNWF02_pop_data (uart_comm *uart_communication_struct, unsigned char *output);
void RNWF02_TX_RX (uart_comm *uart_communication_struct);

#endif	/* RNWF02_H */

