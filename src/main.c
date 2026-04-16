
#include "clock_config.h"
#include "dwt_init.h"
#include "neopixel.h"
#include "gpio_config.h"
#include "uart.h"

void _init(void) {}

int main(void)
{
    clock_init();
    gpio_init();
    dwt_init();
    uart_init(9600);
    
    
    while(1)
    {
        uart_puts("Hello, World!\r\n");

    }
}