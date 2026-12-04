/* 
 * File:   main.c
 * Author: everybody
 *
 * Created on November 10, 2026, 11:15 PM
 */


/* CURRENT PINS IN USE
  * PB1: OCR1A Motor 1 Control
  * PB2: OCR1B Motor 3 Control
  * PD0: OCR3A Motor 2 Control
  * PD2: OCR3B Motor 4 Control
  * PB3: Logic shifter input
  * PC4: IMU I2C SDA0
  * PC5: IMU I2C SCL0
  * PD3: IMU ISR1
  * PC0: ADC Input
  * PD4: Button Input
  * PD5: LED Output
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
#include "imu/isr.h"
#include "drivers/i2c.h"

#define BUTTON PD4
#define LED PD5
int buttonFlag;  // 0 = IMU mode, 1 = slider mode
int recoveryFlag;
uint8_t flatCount = 0;

void imu_loop(void){
    
    readIMU();
    //Orientation();
    AngularVelocity();
}

// one slider read per call so the main loop can keep polling the button
void slider_loop(void){
    int8_t sliderVal = readSlider();

    printf("Slider Value: %d\r\n", sliderVal);

    set_fin_angle(sliderVal, FIN_PITCH);
    set_fin_angle(sliderVal, FIN_ROLL);
    char message[40];
    sprintf(message, "Pitch:%d Roll:%d\r\n", sliderVal, sliderVal);
usart1_sendString(message);
}

#define DEBOUNCE_MS 20

// button press function from Lab 3, with debouncing.
// A mechanical button "bounces" for a few ms, producing several fake edges.
// When the reading changes, wait DEBOUNCE_MS and confirm it's still changed
// before accepting it, so one physical press = exactly one toggle.
void buttonPress(void){
    static uint8_t prev = 0;   // last *confirmed* (debounced) button state
    uint8_t now = (PIND & (1<<BUTTON)) == 0;

    if (now != prev){
        _delay_ms(DEBOUNCE_MS);
        now = (PIND & (1<<BUTTON)) == 0;

        if (now != prev){
            // only toggle on a confirmed press (rising edge), not on release
            if (now){
                buttonFlag = !buttonFlag;
            }
            prev = now;
        }
    }
}

void LED_status(void){

    DDRD |= (1<<LED);
    PORTD |= (1<<LED);
}

int main(void)
{
    pwm_init();
    // Initialize UART
    uart_init();
    usart1_init();
    ADC_init();

    DDRD &= ~(1<<BUTTON);  // button pin as input
    PORTD &= ~(1<<BUTTON);
    DDRD |= (1<<LED); // led pin as output
    
    printf("Before IMU init\r\n");

    initialized_IMU();

    printf("After IMU init\r\n");
    
    // ISR DISABLED FOR TESTING: tilt interrupt setup commented out
    // mcu_int1_init();
    // sei();

    while (1){
        buttonPress();
        if (buttonFlag == 0){
            // ISR DISABLED FOR TESTING: recovery mode commented out
            // // Enter recovery mode if ISR has been triggered
            // if (tiltFlag && recoveryFlag == 0){
            //     // if this is the first cycle, trigger recovery mode
            //     tilt_recovery();
            //     recoveryFlag = 1;
            // }
            // // if we're in active recovery readIMU and orientation data
            // if (recoveryFlag == 1){
            //
            //     readIMU();
            //     Orientation();
            //     // if rocket is not flat increment a count variable to stall until rocket is flat
            //     if (orientation[0] < 5 && orientation[0] > -5 && orientation[1] < 5 && orientation[1] > -5){
            //         flatCount++;
            //     }
            //     else
            //         flatCount = 0;
            //
            //     // once count is 5, reset all flags, read d6d_src to drop latch
            //     if (flatCount == 5){
            //         tiltFlag = 0;
            //         recoveryFlag = 0;
            //         flatCount = 0;
            //         uint8_t src;
            //         i2c_status_t d6d_src = IMU_read_d6d_src(&src);
            //         if (d6d_src != I2C_OK) {
            //             printf("D6D_SRC read failed: %d\r\n", d6d_src);
            //
            //         }
            //     }
            //     // sendIMUdata over bluetooth and toggle LED while in recovery mode
            //     _delay_ms(20);
            //     sendIMUdata();
            //     PORTD ^= (1<<LED);
            //     continue;
            // }

            // Move onto standard IMU mode: fins follow the IMU, data goes out over Bluetooth
            imu_pwm();
            PORTD |= (1 << PD7);
            imu_loop();
            PORTD &= ~(1 << PD7);
            sendIMUdata();
            PORTD &= ~(1<<LED);
            _delay_ms(20);
        }
        else {
            // slider mode: fins follow the slider
            // ISR DISABLED FOR TESTING: recovery resets and latch clear commented out
            // tiltFlag = 0;
            // recoveryFlag = 0;
            // flatCount = 0;
            // uint8_t src;
            // IMU_read_d6d_src(&src);

            slider_loop();
            // servos only update at 50 Hz (20 ms), so no need to spin faster
            PORTD |= (1<<LED);
            // sendADCdata();
            _delay_ms(20);
        }
    }

    return 0;
}