/* 
 * File:   RNWF02.c
 * Author: Rudi.Lussana
 *
 * Created on December 20, 2025, 3:47 PM
 */

#ifndef RNWF02_C
#define	RNWF02_C

#include "../mcc_generated_files/uart6.h"
#include "RNWF02.h"

#define commstr (*uart_communication_struct)
#define RECEIVE_WORDS 4
#define RECEIVE_WORD_LEN 256

void UART_SendString(const char *str, bool terminate)
{
    char current;
    while(*str != '\0')
    {
        current = *str;
        UART6_Write(*str++);
    }
    if (terminate)
    {
        UART6_Write(0x14);
        UART6_Write(0x0A);
    }
}

int UART_ReceiveString(char *str)
{
    unsigned int i = 0;
    int read_data = 0;
    
    i = 0;
    do
    {
        if (!UART6_IsRxReady())
        {
            str[i] = '\0';
            return read_data;
        }
        else
            ++read_data;
        str[i] = UART6_Read();
    }
    while(str[i++] != '\0' && i < RECEIVE_WORD_LEN-1);
    str[RECEIVE_WORD_LEN-1] = '\0';
    
    return read_data;
}

void RNWF02_init (uart_comm *uart_communication_struct)
{        // commstr = *uart_communication_struct
    int i = 0;
    for (i = 0; i < RECEIVE_WORDS; ++i)
    {
        commstr.receive_str[i] = (unsigned char *)malloc(RECEIVE_WORD_LEN * sizeof(unsigned char));
        commstr.send_str[i] = (unsigned char *)malloc(64 * sizeof(unsigned char));
    }
    commstr.receive_pointer = 0;
    commstr.send_commit = false;
    UART6_Initialize();
}

void RNWF02_Write (const char *str, bool terminate)
{
    UART_SendString(str, terminate);
}

int RNWF02_Read (const char *str)
{
    return UART_ReceiveString(str);
}


int RNWF02_pop_data(uart_comm *uart_communication_struct, unsigned char *output)
{        // commstr = *uart_communication_struct
    if (commstr.receive_pointer)
    {
        if (0)
        {
            memcpy(output, commstr.receive_str[commstr.receive_pointer-1], 64*sizeof(unsigned char));
            output[63] = '\0';

            if (commstr.receive_len[commstr.receive_pointer - 1] <= 64)
                --commstr.receive_pointer;
            else
            {
                commstr.receive_len[commstr.receive_pointer - 1] -= 63;
                memcpy(&commstr.receive_str[commstr.receive_pointer-1][0], &commstr.receive_str[commstr.receive_pointer-1][63], 64*sizeof(unsigned char));
            }
        }
        
        else
        {
            memcpy(output, commstr.receive_str[0], 63*sizeof(unsigned char));
            output[63] = '\0';

            if (commstr.receive_len[0] < 64)
            {
                --commstr.receive_pointer;
                unsigned char *tmp_ptr = commstr.receive_str[0];
                unsigned char tmp_len = commstr.receive_len[0];
                int i;
                for (i = 0; i < RECEIVE_WORDS-1; ++i)
                {
                    commstr.receive_len[i] = commstr.receive_len[i+1];
                    commstr.receive_str[i] = commstr.receive_str[i+1];
                }
                commstr.receive_len[RECEIVE_WORDS-1] = tmp_len;
                commstr.receive_str[RECEIVE_WORDS-1] = tmp_ptr;
            }
            else
            {
                commstr.receive_len[0] -= 63;
                memcpy(&commstr.receive_str[0][0], &commstr.receive_str[0][63], (RECEIVE_WORD_LEN-63)*sizeof(unsigned char));
            }
        }
    }
    else
        output[0] = '\0';
    
    return 0;
}

void RNWF02_TX_RX (uart_comm *uart_communication_struct)
{
    if (UART6_IsRxReady())
        {
            commstr.receive_len[commstr.receive_pointer] = RNWF02_Read(commstr.receive_str[commstr.receive_pointer]);
            ++commstr.receive_pointer;
        }
    if (commstr.send_commit)
    {
        unsigned char index = 0;
        while (index != commstr.send_pointer)
        {
            bool terminate = (++index == commstr.send_pointer);
            RNWF02_Write(commstr.send_str[index-1], terminate);
        }
        commstr.send_pointer = 0;
        commstr.send_commit = 0;
    }
}

#endif	/* RNWF02_C */

