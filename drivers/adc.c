/*
 * File:   adc.c
 * Single-channel ADC driver for the ATmega328PB.
 */

#include <avr/io.h>
#include <stdint.h>
#include "adc.h"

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

/* readSlider()
Reads the value from ADC_read and outputs a degree value from -45 degrees to +45 degrees.
A zone in the middle of the slider should be the fins fully vertical. Far left yields -45 degrees and far right yields +45 degrees.
*/