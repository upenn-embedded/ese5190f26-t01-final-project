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

    
 printf("Before IMU init\r\n");

initialized_IMU();

printf("After IMU init\r\n");

DDRB |= (1 << PB1);
    while (1)
    {
       PORTB ^= (1 << PB1);
        readIMU();
        Orientation();
        AngularVelocity();
    }

    return 0;
}