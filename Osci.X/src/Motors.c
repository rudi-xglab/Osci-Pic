/* 
 * File:   Motors.c
 * Author: Rudi.Lussana
 *
 * Created on January 4, 2026, 9:59 PM
 */


#ifndef MOTORS_C
#define	MOTORS_C

#include "Motors.h"

extern motors_status_t motors_status;
extern unsigned long int uptime;


int motor_initialize(motor_status_t *motor_status, long double *speed_coeff)
{
    motor_status->current_tracking = 0;
    motor_status->next_tracking = 0;
    motor_status->current_moving = 0;
    motor_status->next_moving = 0;
    
    motor_status->speed = 0;
    motor_status->direction = 0;
    
    motor_status->time_started = 0;
    motor_status->time_stop = 0;
    
    motor_status->speed_coeff[0] = speed_coeff[0];
    motor_status->speed_coeff[1] = speed_coeff[1];
    motor_status->speed_coeff[2] = speed_coeff[2];
    motor_status->speed_coeff[3] = speed_coeff[3];
    
    motor_status->update_speed_coeff = false;
    
    return 0;
}

unsigned int handle_motor(motor_status_t* motor_status, long int time_current)
{
    unsigned int ret = 0;
    
    // Update percentage
    if (motor_status->current_moving)
    {
        motor_status->percentage = 100 * (double)(time_current - motor_status->time_started) / (double)(motor_status->time_stop - motor_status->time_started);
        if (motor_status->percentage >= 100)
            motor_status->next_moving = 0;
        //ret = motor_status->speed_coeff[motor_status->speed];
        ret = motor_status->speed_coeff[1];
    }
    
    // Start moving
    if (!motor_status->current_moving && motor_status->next_moving)
    {
        motor_status->current_moving = 1;
        motor_status->time_started = time_current;
        motor_status->time_stop = time_current + motor_status->movement_duration;
        //ret = motor_status->speed_coeff[motor_status->speed];
        ret = motor_status->speed_coeff[1];
    }
    // Stop moving
    else if (motor_status->current_moving && !motor_status->next_moving)
    {
        motor_status->current_moving = 0;
        ret = 0;
    }
    // If motors not moving and tracking requested, start tracking
    if (!motor_status->current_moving && !motor_status->current_tracking && motor_status->next_tracking)
    {
        motor_status->current_tracking = 1;
        ret = motor_status->speed_coeff[0];
    }
    // If motors not moving and tracking not requested, stop tracking
    else if (!motor_status->current_moving && motor_status->current_tracking && !motor_status->next_tracking)
    {
        motor_status->current_tracking = 0;
        ret = 0;
    }
    
    //return 1000;
    return ret;
}









/*

int motors_move_x(unsigned char speed, unsigned char direction, unsigned long int duration)
{
    return 0;
}

int motors_move_y(unsigned char speed, unsigned char direction, unsigned long int duration)
{
    return 0;
}

int motors_stop()
{
    if (motors_status.tracking_on)
        motors_start_tracking();
    //else
    //    STOP
    return 0;
}

int motors_update(void)
{
    motors_status.percentage = 100 * 100 * (uptime - motors_status.started) / (motors_status.timeout - motors_status.started);
    return 0;
}


int motors_start_tracking(void)
{
    motors_status.tracking_on = 1;
    return 0;
}

int motors_stop_tracking(void)
{
    motors_status.tracking_on = 0;
    return 0;
}
*/

#endif	/* MOTORS_C */

