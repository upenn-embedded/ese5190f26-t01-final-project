/*
 * File:   usart1.h
 * Author: caitl
 *
 * Created on November 18, 2026, 11:19 AM
 */
#ifndef USART1_H
#define USART1_H

void usart1_init(void);
void usart1_sendChar(char data);
void usart1_sendString(const char *str);

#endif
