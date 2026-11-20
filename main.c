/* 
 * File:   main.c
 * Author: Graham
 *
 * Created on November 10, 2026, 11:15 PM
 */


/* CURRENT PINS IN USE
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
#include "drivers/usart1.h"
#include "imu/onboard_imu.h"
#include "drivers/adc.h"
#include "motor/motor_driver.h"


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
    usart1_init();
    
    printf("Before IMU init\r\n");

   // uncomment this when imu is connected
    initialized_IMU();

    printf("After IMU init\r\n");

    while (1)
    {
        
        usart1_sendString("IMU data test\r\n");

        OCR1A = 3200;
        _delay_ms(1000);
        OCR1A = 2400;
        _delay_ms(1000);
        OCR1A = 3200;
        _delay_ms(1000);
        OCR1A = 4000;
        _delay_ms(1000);
 
        imu_loop();
        imu_pwm();
        //sendIMUdata();
    }

    return 0;
}