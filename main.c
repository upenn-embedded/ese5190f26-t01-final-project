/* 
 * File:   main.c
 * Author: Graham
 *
 * Created on November 10, 2026, 11:15 PM
 */

#define F_CPU 16000000UL
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/delay.h>
#include "imu/imu.h"
#include "imu/uart.h"
#include "imu/onboard_imu.h"



int main(void)
{
    // Initialize UART
    uart_init();

    
    // Initialize IMU
    initialized_IMU();


    while (1)
    {
        readIMU();

        Orientation();
        // Wait 1 second for testing
       
       AngularVelocity();
        _delay_ms(20);
    }

    return 0;
}