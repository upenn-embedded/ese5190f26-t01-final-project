#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "imu/imu.h"
#include "drivers/uart.h"
#include "drivers/i2c.h"
#include "drivers/usart1.h"
#include "imu/onboard_imu.h"
#include "motor/motor_driver.h"
#include <math.h>

// set predetermined values
#define MIDDLE 3200
#define FAR_RIGHT 4800
#define FAR_LEFT 1600

// need to scale the degrees the motor is moving into counts to set OCR1A and OCR1B
// find by looking at where the motor is angled at a certain OCR1A value 1600/45 = 35.6
#define DEGREES_TO_COUNTS 35.6f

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
    // set OCR1A and OCR1B to middle
    OCR1A = MIDDLE;
    OCR1B = MIDDLE;
    // set OCR3A and OCR3B to middle
    OCR3A = MIDDLE;
    OCR3B = MIDDLE;
    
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
    
    // set pitch and roll to be the orientation difference from the middle multiplied by our degrees to counts scaler
    float pitch = MIDDLE - orientation[0] * DEGREES_TO_COUNTS;
    float roll = MIDDLE - orientation[1] * DEGREES_TO_COUNTS;
    float pitch2 = MIDDLE + orientation[0] * DEGREES_TO_COUNTS;
    float roll2 = MIDDLE + orientation[1] * DEGREES_TO_COUNTS;
    
    // clamp pitch and roll to the 45 degree max values
    if (pitch > FAR_RIGHT)
        pitch = FAR_RIGHT;
    if (pitch < FAR_LEFT)
        pitch = FAR_LEFT;
    if (pitch2 > FAR_RIGHT)
        pitch2 = FAR_RIGHT;
    if (pitch2 < FAR_LEFT)
        pitch2 = FAR_LEFT;
    if (roll > FAR_RIGHT)
        roll = FAR_RIGHT;
    if (roll < FAR_LEFT)
        roll = FAR_LEFT;
    if (roll2 > FAR_RIGHT)
        roll2 = FAR_RIGHT;
    if (roll2 < FAR_LEFT)
        roll2 = FAR_LEFT;
    
    // update OCR1A, OCR1B, OCR3A, and OCR3B
    OCR1A = pitch;
    OCR1B = pitch2;
    OCR3A = roll;
    OCR3B = roll2;
    
}

/* Function that takes in a float value between -45 and +45 and an assignent of which fin pair to control
and commands the selected fins to that position.
This will work directly in conjunction with the function in adc.c which reads the position of the slider and outputs
a -45 to +45 value based on the position of the slider.
*/
void set_fin_angle(float angle, fin_pair_t pair){

    // clamp the requested angle to the +/- 45 degree range
    if (angle > 45.0f)
        angle = 45.0f;
    if (angle < -45.0f)
        angle = -45.0f;

    // convert degrees to counts, same convention as imu_pwm (MIDDLE - angle * scaler)
    adc_orientation[0] = (uint16_t)(MIDDLE - angle * DEGREES_TO_COUNTS);
    adc_orientation[1] = (uint16_t)(MIDDLE + angle * DEGREES_TO_COUNTS);

    uint16_t counts = adc_orientation[0];
    uint16_t counts2 = adc_orientation[1];

    // printf("Counts: %d Counts2: %d\r\n", counts, counts2);

    // safety clamp to the physical servo limits
    if (counts > FAR_RIGHT)
        counts = FAR_RIGHT;
    if (counts < FAR_LEFT)
        counts = FAR_LEFT;
    if (counts2 > FAR_RIGHT)
        counts2 = FAR_RIGHT;
    if (counts2 < FAR_LEFT)
        counts2 = FAR_LEFT;

    // OCR1A drives the pitch fins, OCR1B drives the roll fins
    if (pair == FIN_PITCH){
        OCR1A = counts;
        OCR1B= counts2;
    }
    else if (pair == FIN_ROLL){
        OCR3A = counts;
        OCR3B = counts2;
    }
}

// Go middle, then right, then left, then back to middle
void initialize_fins(void){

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

    // set OCR1A and OCR1B to middle
    OCR1A = MIDDLE;
    OCR1B = MIDDLE;
    // set OCR3A and OCR3B to middle
    OCR3A = MIDDLE;
    OCR3B = MIDDLE;

}

void sendADCdata(void){
    char message[50];

        uint16_t pitch = (int)adc_orientation[0];
        uint16_t roll = (int)adc_orientation[1];

    sprintf(message, "Pitch:%d Roll:%d\r\n", pitch, roll);
    printf("%s", message);
    usart1_sendString(message);
}