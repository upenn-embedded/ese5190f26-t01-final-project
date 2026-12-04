#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "imu/imu.h"
#include "drivers/uart.h"
#include "drivers/i2c.h"
#include "drivers/usart1.h"
#include "imu/onboard_imu.h"
#include "motor/motor_driver.h"
#include <math.h>

// Timer 1 and Timer 3 run at 2 MHz, so each compare count is 0.5 us.
// These values are the measured safe pulse widths converted to timer counts.
// The +/-45 degree command range maps linearly from each fin's neutral to
// its measured safe endpoints.
#define MAX_FIN_ANGLE 45.0f

#define FIN1_MIDDLE       2960U  // PB1, 1.48 ms
#define FIN1_AT_NEG45     3680U  // PB1, 1.84 ms
#define FIN1_AT_POS45     2300U  // PB1, 1.15 ms

#define FIN2_MIDDLE       3000U  // PB2, 1.50 ms
#define FIN2_AT_NEG45     2300U  // PB2, 1.15 ms
#define FIN2_AT_POS45     3640U  // PB2, 1.82 ms

#define FIN3_MIDDLE       3000U  // PD0, 1.50 ms
#define FIN3_AT_NEG45     3720U  // PD0, 1.86 ms
#define FIN3_AT_POS45     2340U  // PD0, 1.17 ms

#define FIN4_MIDDLE       3140U  // PD2, 1.57 ms
#define FIN4_AT_NEG45     2460U  // PD2, 1.23 ms
#define FIN4_AT_POS45     3840U  // PD2, 1.92 ms

static uint16_t angle_to_counts(float angle,
                                uint16_t middle,
                                uint16_t at_neg45,
                                uint16_t at_pos45)
{
    if (angle < -MAX_FIN_ANGLE)
        angle = -MAX_FIN_ANGLE;
    if (angle > MAX_FIN_ANGLE)
        angle = MAX_FIN_ANGLE;

    if (angle < 0.0f) {
        return (uint16_t)(middle +
            (-angle / MAX_FIN_ANGLE) * ((float)at_neg45 - middle) + 0.5f);
    }

    return (uint16_t)(middle +
        (angle / MAX_FIN_ANGLE) * ((float)at_pos45 - middle) + 0.5f);
}

float adc_orientation[2];

// motor is activated by a 50hz square wave
// it then sets it's position via the duty cycle
// because of this, it makes sense to use non-inverting fast PWM
// where we can control the top value and use OCR1A to then manipulate the duty cycle
void pwm_init(void){
    
    // need to send individual signals to each motor so that they mirror each other

    // Timer 1 OCR1A and OCR1B outputs are PB1 and PB2
    PORTB &= ~(1<<PB1);
    PORTB &= ~(1<<PB2);
    DDRB |= (1<<PB1);
    DDRB |= (1<<PB2);

    // Timer 3 OCR3A and OCR3B outputs are PD0 and PD2
    PORTD &= ~(1<<PD0);

    // a very fun fact about this line, unlike other output pins, PD2 is shared by OC3B (Timer3) and OC4B (Timer4), 
    // combined through the Output Compare Modulator. On this pin, the PORTD2 bit selects the gate type:
    //   PORTD2 = 0 -> PD2 = OC3B AND OC4B
    //   PORTD2 = 1 -> PD2 = OC3B OR  OC4B
    // because Timer4 is not running, initializing PORTD2 how we normally would: PORTD &= ~(1<<PD2); 
    // will lead to there being no output on PD2. Orring it to 1 is what allows the port to go high even if Timer4 is off.
    PORTD |= (1<<PD2);
    DDRD |= (1<<PD0);
    DDRD |= (1<<PD2);
    
    // period is TOP + 1
    ICR1 = 39999;
    ICR3 = 39999;
    // Start each fin at its individually calibrated neutral pulse.
    OCR1A = FIN1_MIDDLE;
    OCR1B = FIN2_MIDDLE;
    OCR3A = FIN3_MIDDLE;
    OCR3B = FIN4_MIDDLE;
    
    // mode 14: Fast PWM where top is ICR1. Our period is 50hz = 20ms or TOP + 1,
    // so 0.02*16000000 = 320000 <- our top value with no prescaler
    // top at most can be 65535, so need to prescale by something to get ticks below that
    // if we do 8, 320000/8 -> 40000 which is under 65535 and will maximize our resolution
    TCCR1A = (1 << WGM11) | (1<<COM1A1) | (1 << COM1B1);
    TCCR1B = (1 << WGM12) | (1 << WGM13) | (1 << CS11);
    TCCR3A = (1<<COM3A1) | (1 << COM3B1) | (1 << WGM31);
    TCCR3B = (1 << WGM33) | (1 << WGM32) | (1<<CS31);
    
    TIMSK1 = 0;
    
}

// OCR1A and OCR1B will act as our pitch angles and OCR3A and OCR3B as our roll angles
void imu_pwm(void){

    // pull orientation values
    Orientation();
    
    // Keep the existing opposing command directions for each fin pair.
    OCR1A = angle_to_counts(orientation[0], FIN1_MIDDLE,
                            FIN1_AT_NEG45, FIN1_AT_POS45);
    OCR1B = angle_to_counts(orientation[0], FIN2_MIDDLE,
                            FIN2_AT_NEG45, FIN2_AT_POS45);
    OCR3A = angle_to_counts(orientation[1], FIN3_MIDDLE,
                            FIN3_AT_NEG45, FIN3_AT_POS45);
    OCR3B = angle_to_counts(orientation[1], FIN4_MIDDLE,
                            FIN4_AT_NEG45, FIN4_AT_POS45);
    
}

/* Function that takes in a float value between -45 and +45 and an assignent of which fin pair to control
and commands the selected fins to that position.
This will work directly in conjunction with the function in adc.c which reads the position of the slider and outputs
a -45 to +45 value based on the position of the slider.
*/
void set_fin_angle(float angle, fin_pair_t pair){
    uint16_t counts;
    uint16_t counts2;

    if (pair == FIN_PITCH){
        counts = angle_to_counts(angle, FIN1_MIDDLE,
                                 FIN1_AT_NEG45, FIN1_AT_POS45);
        counts2 = angle_to_counts(angle, FIN2_MIDDLE,
                                  FIN2_AT_NEG45, FIN2_AT_POS45);
        adc_orientation[0] = counts;
        adc_orientation[1] = counts2;
        OCR1A = counts;
        OCR1B = counts2;
    }
    else if (pair == FIN_ROLL){
        counts = angle_to_counts(angle, FIN3_MIDDLE,
                                 FIN3_AT_NEG45, FIN3_AT_POS45);
        counts2 = angle_to_counts(angle, FIN4_MIDDLE,
                                  FIN4_AT_NEG45, FIN4_AT_POS45);
        adc_orientation[0] = counts;
        adc_orientation[1] = counts2;
        OCR3A = counts;
        OCR3B = counts2;
    }
}

// Go middle, then right, then left, then back to middle
void initialize_fins(void){

<<<<<<< HEAD
    // set OCR1A and OCR1B to middle
    OCR1A = MIDDLE;
    OCR1B = MIDDLE;
    // set OCR3A and OCR3B to middle
    OCR3A = MIDDLE;
    OCR3B = MIDDLE;
    _delay_ms(2000);

    OCR1A = FAR_RIGHT;
    OCR1B = FAR_LEFT;
    OCR3A = FAR_RIGHT;
    OCR3B = FAR_LEFT;
    _delay_ms(2000);

    OCR1A = FAR_LEFT;
    OCR1B = FAR_RIGHT;
    OCR3A = FAR_LEFT;
    OCR3B = FAR_RIGHT;
    _delay_ms(2000);
=======
    // Move each fin to its calibrated neutral.
    OCR1A = FIN1_MIDDLE;
    OCR1B = FIN2_MIDDLE;
    OCR3A = FIN3_MIDDLE;
    OCR3B = FIN4_MIDDLE;
    _delay_ms(500);

    OCR1A = FIN1_AT_NEG45;
    OCR1B = FIN2_AT_NEG45;
    OCR3A = FIN3_AT_NEG45;
    OCR3B = FIN4_AT_NEG45;
    _delay_ms(500);

    OCR1A = FIN1_AT_POS45;
    OCR1B = FIN2_AT_POS45;
    OCR3A = FIN3_AT_POS45;
    OCR3B = FIN4_AT_POS45;
    _delay_ms(500);
>>>>>>> a1480cd936e5c58326bb368dfd9f9ea1b37213c0

    // Return each fin to its calibrated neutral.
    OCR1A = FIN1_MIDDLE;
    OCR1B = FIN2_MIDDLE;
    OCR3A = FIN3_MIDDLE;
    OCR3B = FIN4_MIDDLE;

}

void sendADCdata(void){
    char message[50];

        uint16_t pitch = (int)adc_orientation[0];
        uint16_t roll = (int)adc_orientation[1];

    sprintf(message, "Pitch:%d Roll:%d\r\n", pitch, roll);
    printf("%s", message);
    usart1_sendString(message);
}
