/*
 * File:   adc.h
 * Single-channel ADC driver for the ATmega328PB.
 * Reads ADC0 (PC0) with AVCC as the reference, 10-bit right-adjusted result.
 */

#ifndef ADC_H
#define ADC_H

#include <stdint.h>

// Configure PC0 as an analog input and enable the ADC (prescaler 128).
void ADC_init(void);

// Run one blocking conversion on ADC0 and return the result (0-1023).
uint16_t ADC_read(void);

#endif
