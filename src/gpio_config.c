#include "gpio_config.h"
void gpio_init(void)
{
    // Enable GPIOC clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    // Configure PC0 as output (NEOPIXEL on Nucleo F405RG)
    GPIOC->MODER &= ~(0x3 << (0 * 2)); // Clear mode bits for PC0
    GPIOC->MODER |= (0x1 << (0 * 2)); // Set PC0 to output mode
    GPIOC->OTYPER &= ~(0x1 << 0); // Set PC0 to push-pull
    GPIOC->OSPEEDR |= (0x3 << (0 * 2)); // Set PC0 to high speed
    GPIOC->PUPDR &= ~(0x3 << (0 * 2)); // No pull-up, no pull-down

    GPIOC->BSRR = (1 << ( 0 + 16)); // Set PC0 low (reset bit)
}