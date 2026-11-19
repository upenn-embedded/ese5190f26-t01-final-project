/*
 * File:   usart.c
 * Author: caitl
 *
 * Created on November 18, 2026, 11:21 AM
 */

#define F_CPU 16000000UL

#include <avr/io.h>
#include "usart1.h"

// Initialize USART1 at 9600 baud
void usart1_init(void)
{
    // Set baud rate to 9600
    UBRR1H = 0;
    UBRR1L = 103;
// Normal asynchronous mode
    UCSR1A = 0;

    // Enable transmitter
    UCSR1B = (1 << TXEN1);
 // 8 data bits, no parity, 1 stop bit
    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);
}

// Send one character
void usart1_sendChar(char data)
{
   // Wait until transmit buffer is empty
    while (!(UCSR1A & (1 << UDRE1)))
    {
    }

    //Send character
    UDR1 = data;
}

// Send an entire string
void usart1_sendString(const char *str)
{
    while (*str != '\0')
    {
        usart1_sendChar(*str);
        str++;
    }
}
