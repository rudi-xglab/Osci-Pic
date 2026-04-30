#include "RNWF02.h"
#include "../mcc_generated_files/delay.h"


enum WIFI_STATES {
    RESET,
    WAIT_RESET,
    CONNECT,
    WAIT_CONNECT,
    CHECK_ACTIVE,
    ACTIVE = 32
};

typedef struct {
    bool update_SSID;
    unsigned char next_SSID[64];
    bool update_passwd;
    unsigned char next_passwd[64];
    bool update_WPA;
    unsigned char next_WPA[64];
    unsigned int ip[4];
    
    enum WIFI_STATES wifi_state;
    unsigned long int switch_state_time;
} wifi_struct;


int initialize_wifi(wifi_struct *wifi_str);
int send_wifi_command(uart_comm *uart_communication_struct, char *str, char *result);
int Connect_to_network (uart_comm *uart_communication_struct, unsigned char *SSID, unsigned char *passwd, unsigned char WPA_type);