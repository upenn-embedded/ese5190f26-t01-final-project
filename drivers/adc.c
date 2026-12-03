/*
 * File:   adc.c
 * Single-channel ADC driver for the ATmega328PB.
 */

#include <avr/io.h>
#include <stdint.h>
#include "adc.h"
#include "drivers/uart.h"
#include "drivers/usart1.h"
#include "imu/onboard_imu.h"

void ADC_init(void) {
    DDRC &= ~(1 << PC0);  // PC0 as input
    PORTC &= ~(1 << PC0); // Disable pull-up on PC0
    ADMUX = (1 << REFS0); // AVCC as voltage reference, ADC0 selected

    // Enable ADC, prescaler = 128
    ADCSRA = (1 << ADEN)  |
             (1 << ADPS2) |
             (1 << ADPS1) |
             (1 << ADPS0);

    // Disable digital input buffer on ADC0
    DIDR0 |= (1 << ADC0D);
}

uint16_t ADC_read(void) {
    // Start conversion
    ADCSRA |= (1 << ADSC);
    // Wait until conversion is finished
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

/*
 * readSlider()
 * Reads the slider position on ADC0 and converts it to a fin angle.
 *
 * The 10-bit ADC reading (0-1023) is mapped to degrees as follows:
 *   0    .. 471   ->  -45 .. 0   (linear, far left = -45)
 *   472  .. 552   ->   0         (dead zone, fins vertical)
 *   553  .. 1023  ->   0 .. +45  (linear, far right = +45)
 *
 * The dead zone is SLIDER_CENTER +/- SLIDER_DEADBAND. Both ramps start
 * at 0 at the dead-zone edges, so the output doesn't jump there.
 *
 * Requires: ADC_init() has been called.
 * Returns:  fin angle in degrees, -45 to +45 (int8_t).
 */

#define ADC_MAX          1023
#define SLIDER_CENTER    512
#define SLIDER_DEADBAND  40     // +/- counts around center that read as 0 deg
#define SLIDER_MAX_DEG   45

#define COUNTS_PER_STEP  20
#define DEG_PER_STEP     2

int8_t discrete(uint16_t potentiometer){
    int16_t step  = potentiometer / COUNTS_PER_STEP;
    int16_t angle = step * DEG_PER_STEP - SLIDER_MAX_DEG;

    // clamp above 45 degrees
    if (angle > SLIDER_MAX_DEG)
        angle = SLIDER_MAX_DEG;

    return (int8_t)angle;
}

int8_t readSlider(void) {
    int16_t raw = ADC_read();
    int16_t lo  = SLIDER_CENTER - SLIDER_DEADBAND;  // left edge of dead zone
    int16_t hi  = SLIDER_CENTER + SLIDER_DEADBAND;  // right edge of dead zone
    printf("raw: %d\n",raw);
    printf("low: %d\n",lo);
    printf("high: %d\n",hi);
    
    if (raw >= lo && raw <= hi) {
        return 0;  // fins vertical
    }

    if (raw < lo) {
        // 0 .. lo  ->  -45 .. 0
        return (int8_t)(-((int32_t)(lo - raw) * SLIDER_MAX_DEG / lo));
    }

    // hi .. 1023  ->  0 .. +45
    return (int8_t)((int32_t)(raw - hi) * SLIDER_MAX_DEG / (ADC_MAX - hi));
  
}

void sendADCdata(void){

    char message[50];

    int8_t read_slider = readSlider();

    sprintf(message, "ADC value:%d", read_slider);
    printf("%s", message);
    usart1_sendString(message);
}