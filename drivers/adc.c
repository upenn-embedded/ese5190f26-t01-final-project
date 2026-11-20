/*
 * File:   adc.c
 * Single-channel ADC driver for the ATmega328PB.
 */

#include <avr/io.h>
#include <stdint.h>
#include "adc.h"
#include "drivers/uart.h"


void ADC_init() {
    // Setup for ADC (10bit = 0-1023)
    // Clear power reduction bit for ADC
    PRR0 &= ~(1 << PRADC);

    // Select Vref = AVcc
    ADMUX |= (1 << REFS0);
    ADMUX &= ~(1 << REFS1);

    // Set the ADC clock div by 128
    // 16M/128=125kHz
    ADCSRA |= (1 << ADPS0);
    ADCSRA |= (1 << ADPS1);
    ADCSRA |= (1 << ADPS2);

    // Select Channel ADC0 (pin C0)
    ADMUX &= ~(1 << MUX0);
    ADMUX &= ~(1 << MUX1);
    ADMUX &= ~(1 << MUX2);
    ADMUX &= ~(1 << MUX3);

    ADCSRA |= (1 << ADATE); // Autotriggering of ADC

    // Free running mode ADTS[2:0] = 000
    ADCSRB &= ~(1 << ADTS0);
    ADCSRB &= ~(1 << ADTS1);
    ADCSRB &= ~(1 << ADTS2);

    // Disable digital input buffer on ADC pin
    DIDR0 |= (1 << ADC0D);

    // Enable ADC
    ADCSRA |= (1 << ADEN);

    // Start conversion
    ADCSRA |= (1 << ADSC);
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

int8_t readSlider(void) {
    int16_t raw = ADC_read();
    int16_t lo  = SLIDER_CENTER - SLIDER_DEADBAND;  // left edge of dead zone
    int16_t hi  = SLIDER_CENTER + SLIDER_DEADBAND;  // right edge of dead zone
    printf("raw: %ld\n",raw);
    printf("low: %ld\n",lo);
    printf("high: %ld\n",hi);
    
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
