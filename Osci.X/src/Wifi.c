/* 
 * File:   Wifi.c
 * Author: Rudi.Lussana
 *
 * Created on February 10, 2026, 5:59 PM
 */

#ifndef WIFI_C
#define	WIFI_C

#include "RNWF02.h"
#include "Wifi.h"

#define commstr (*uart_communication_struct)

int initialize_wifi(wifi_struct *wifi_str)
{
    wifi_str->wifi_state = RESET;
    wifi_str->update_SSID = false;
    wifi_str->update_passwd = false;
    wifi_str->update_WPA = false;
    return 0;
}

int send_wifi_command(uart_comm *uart_communication_struct, char *str, char *result)
{
    while (commstr.receive_pointer)
        RNWF02_pop_data(uart_communication_struct, result);
    
    
    if (commstr.send_pointer < 8)
    {
        memcpy(commstr.send_str[commstr.send_pointer++], str, strlen(str) + 1);
        commstr.send_commit = 1;
    }
    
    int i = 0;
    while ((commstr.send_commit || !commstr.receive_pointer) && i < 100)
    {
        DELAY_milliseconds(10);
        ++i;
    }
    
    RNWF02_pop_data(uart_communication_struct, result);

    return 0;
}

int Connect_to_network (uart_comm *uart_communication_struct, unsigned char *SSID, unsigned char *passwd, unsigned char WPA_type)
{
    char str[128], strin[96];
    //send_wifi_command(uart_communication_struct, "AT+SNTPC=1,0\0", str);//DELAY_milliseconds(100);
                
    //send_wifi_command(uart_communication_struct, "AT+SNTPC=1,0", str);//DELAY_milliseconds(100);
    //send_wifi_command(uart_communication_struct, "AT+WIFIC=11", str);//DELAY_milliseconds(100);
    send_wifi_command(uart_communication_struct, "AT+WAP=0", str);//DELAY_milliseconds(100);
    send_wifi_command(uart_communication_struct, "AT+WSTA=0", str);//DELAY_milliseconds(100);
    sprintf(strin, "AT+WSTAC=1,\"%s\"", SSID);
    send_wifi_command(uart_communication_struct, strin, str);//DELAY_milliseconds(100);
    sprintf(strin, "AT+WSTAC=3,\"%s\"", passwd);
    send_wifi_command(uart_communication_struct, strin, str);//DELAY_milliseconds(100);
    sprintf(strin, "AT+WSTAC=2,%d", WPA_type & 0xF);
    send_wifi_command(uart_communication_struct, strin, str);//DELAY_milliseconds(100);
    send_wifi_command(uart_communication_struct, "AT+WIFIC=20,1", str);                        // POWER SAVE, if necessary
    send_wifi_command(uart_communication_struct, "AT+WSTA=1", str);//DELAY_milliseconds(100);
    return 0;
}


#endif	/* WIFI_C */

