
#include "clock_config.h"
#include "dwt_init.h"
#include "neopixel.h"
#include "gpio_config.h"
#include "uart.h"
#include <stdio.h>


void _init(void) {}

int main(void)
{
    clock_init();
    gpio_init();
    dwt_init();
    uart_init(115200);

    printf("SYSCLK: %lu Hz\n", SystemCoreClock);
    printf("APB1: %lu Hz\n", SystemCoreClock / 1000000);
    printf("APB2: %lu Hz\n", SystemCoreClock / 4000000);
    printf("Hello World!\n");
    
    
    while(1)
    {
    }
}