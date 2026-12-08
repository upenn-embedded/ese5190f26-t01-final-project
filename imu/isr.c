#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "imu.h"
#include "drivers/uart.h"
#include "drivers/i2c.h"
#include "motor/motor_driver.h"
#include "imu/onboard_imu.h"
#include <avr/interrupt.h>

#define IMU_INT1 PD3

volatile uint8_t tiltFlag = 0;

void mcu_int1_init(){

    DDRD &= ~(1 << IMU_INT1);

    // INT1 related ISR calls
    EICRA |= (1 << ISC11) | (1 << ISC10);
    EIFR |= (1 << INTF1);
    EIMSK |= (1 << INT1);

    // in case latch is high upon start, have INT1 release latch
    if (PIND & (1 << IMU_INT1)){
        uint8_t src;
        i2c_status_t d6d_src = IMU_read_d6d_src(&src);
        if (d6d_src != I2C_OK)
            printf("D6D_SRC read failed: %d\r\n", d6d_src);
    }

}

ISR(INT1_vect){

    // on ISR trigger, set tiltflag to 1
    tiltFlag = 1;
}

// clear the tilt flag, read in d6d_src (only way to get the IMU to release LIR holding INT1 high), 
// initialize our fins, and then delay before returning to the IMU
void tilt_recovery(void){

    initialize_fins();
    _delay_ms(100);
    uint8_t src;
    i2c_status_t d6d_src = IMU_read_d6d_src(&src);
    if (d6d_src != I2C_OK)
        printf("D6D_SRC read failed: %d\r\n", d6d_src);
}