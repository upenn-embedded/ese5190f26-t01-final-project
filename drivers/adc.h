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

// Read the slider and map it to a fin angle in degrees (-45 .. +45).
// A dead zone around the slider's center returns 0 (fins vertical).
int8_t readSlider(void);

// Map a raw ADC reading (0-1023) to a fin angle in 2-degree steps,
// one step per 20 ADC counts: 0-19 -> -45, ..., 900+ -> +45.
int8_t discrete(uint16_t potentiometer);

#endif
