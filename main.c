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
  * PD4: Button Input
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

#define BUTTON PD4
int buttonFlag;  // 0 = IMU mode, 1 = slider mode

void imu_loop(void){
    
    readIMU();
    Orientation();
    AngularVelocity();
}

// one slider read per call so the main loop can keep polling the button
void slider_loop(void){
    int8_t sliderVal = readSlider();

    set_fin_angle(sliderVal, FIN_PITCH);
    set_fin_angle(sliderVal, FIN_ROLL);
}

// button press function from Lab 3
void buttonPress(){
    static uint8_t prev = 0;
    // checks to see whether the button has been pressed
    uint8_t now = (PIND & (1<<BUTTON)) != 0;
    
    // if button has been pressed
    if (now && !prev){
        // swap the button flag
        buttonFlag = !buttonFlag;
    }
    // set prev to now
    prev = now;
}

int main(void)
{
    pwm_init();
    // Initialize UART
    uart_init();
    usart1_init();
    ADC_init();

    DDRD &= ~(1<<BUTTON);  // button pin as input
    
    printf("Before IMU init\r\n");

   // uncomment this when imu is connected
    initialized_IMU();

    printf("After IMU init\r\n");

    while (1){
        buttonPress();
        if (buttonFlag == 0){
            // IMU mode: fins follow the IMU, data goes out over Bluetooth
            imu_pwm();
            imu_loop();
            sendIMUdata();
            _delay_ms(100);
        }
        else {
            // slider mode: fins follow the slider
            slider_loop();
        }
    }

    return 0;
}
