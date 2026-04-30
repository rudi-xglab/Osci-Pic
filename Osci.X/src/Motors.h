/* 
 * File:   Motors.h
 * Author: Rudi.Lussana
 *
 * Created on January 4, 2026, 9:59 PM
 */

#ifndef MOTORS_H
#define	MOTORS_H

#include <stdbool.h>


typedef struct {
    unsigned char tracking_on;
    unsigned char x_moving;
    unsigned char y_moving;
    
    unsigned long int started;
    unsigned long int timeout;
    unsigned long int percentage;
} motors_status_t;

typedef struct {
    unsigned char current_tracking;
    unsigned char current_moving;
    
    unsigned char next_tracking;
    unsigned char next_moving;
    
    unsigned char speed;
    unsigned char direction;
    
    unsigned long int time_started;
    unsigned long int time_stop;
    unsigned long int movement_duration;
    unsigned long int percentage;
    
    long double speed_coeff[4]; // Tracking, slow, normal, fast
    
    bool update_speed_coeff;
    long double next_speed_coeff[4];
    
} motor_status_t;

int motor_initialize(motor_status_t *motor_status, long double *speed_coeff);
unsigned int handle_motor(motor_status_t* motor_status, long int time_current);

int motors_move_x(unsigned char speed, unsigned char direction, unsigned long int duration);
int motors_move_y(unsigned char speed, unsigned char direction, unsigned long int duration);
int motors_stop(void);
int motors_start_tracking(void);
int motors_stop_tracking(void);


#endif	/* MOTORS_H */

