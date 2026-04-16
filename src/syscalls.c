#include <sys/stat.h>
#include "uart.h"

// Description: Basic implementation of _write syscall to redirect printf output to UART

int _write(int fd, char *p, int len)
{
    (void)fd;

    for(int i = 0; i < len; i++)
    {
        if(p[i] == '\n')
        {
            uart_putchar('\r'); //Serial terminals expect a \n and \r
        }
        uart_putchar(p[i]);
    }
    return(len);
}