/* 
 * File:   main.c
 * Author: Graham, Caitlin, Zeno
 *
 * Created on November 10, 2026, 11:15 PM
 */

 /* 
  * CURRENT PINS IN USE
  * PB1: Half of Motors
  * PB2: Half of Motors
  * PC4: IMU I2C SDA0
  * PC5: IMU I2C SCL0
  * PC0: ADC Input
  */

#define F_CPU 16000000UL
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/delay.h>
#include "imu/imu.h"
#include "drivers/uart.h"
#include "imu/onboard_imu.h"
#include "motor/motor_driver.h"
#include "drivers/adc.h"

void imu_loop(void){
    
    readIMU();
    Orientation();
    AngularVelocity();
}

int main(void)
{
    pwm_init();
    // Initialize UART
    uart_init();

    
    printf("Before IMU init\r\n");

    initialized_IMU();

    printf("After IMU init\r\n");

    while (1)
    {
        OCR1A = 3200;
        _delay_ms(1000);
        OCR1A = 2400;
        _delay_ms(1000);
        OCR1A = 3200;
        _delay_ms(1000);
        OCR1A = 4000;
        _delay_ms(1000);
 
        imu_loop();
    }

    return 0;
}