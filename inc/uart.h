#ifndef UART_H
#define UART_H

#include "stm32f4xx.h"
#include <stdint.h>

void uart_init(uint32_t baudrate);
void uart_putchar(char c);
void uart_puts(const char *s);
char uart_getchar(void);


#endif
