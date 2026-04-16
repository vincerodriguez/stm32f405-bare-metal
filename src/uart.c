
#include "uart.h"

void uart_init(uint32_t baudrate)
{
    // Initialize UART peripheral with the specified baudrate
    // First enable clocks for USART3 and GPIOB (RX: PB11, TX: PB10)
    RCC->APB1ENR |= RCC_APB1ENR_USART3EN; //
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; //

    // Configure GPIOB pins for USART3 alternate function
    GPIOB->MODER &= ~(GPIO_MODER_MODER10 | GPIO_MODER_MODER11); // Clear mode bits for PB10 and PB11
    GPIOB->MODER |= (2U << GPIO_MODER_MODER10_Pos) | (2U << GPIO_MODER_MODER11_Pos); // Set to AF mode: 10-11

    // Set alternate function to AF7 (USART3) for PB10 and PB11
    GPIOB->AFR[1] &= ~((0xFu << ((10u - 8u) * 4u))
                      | (0xFu << ((11u - 8u) * 4u)));
    GPIOB->AFR[1] |=  ((7u << ((10u - 8u) * 4u))
                      | (7u << ((11u - 8u) * 4u)));
    // Configure Baudrate
    // BRR = fck / baudrate
    // For 115200: BRR = 42000000 / 115200 ≈ 364 = 0x16C
    // But USART BRR with OVER8=0 is just fck / baudrate, so we can directly calculate it
    // with 4 fratctional bits. 
    USART3->BRR = (42000000u + baudrate / 2u) / baudrate;


    // Enable USART3, TX and RX
    USART3->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
    
}

void uart_putchar(char c)
{
    // Wait until TXE (Transmit Data Register Empty) is set
    while (!(USART3->SR & USART_SR_TXE));
    USART3->DR = (uint8_t)c; // Write the character to the data register
}

void uart_puts(const char *str)
{
    while(*str)
    {
        uart_putchar(*str++);
    }
}

char uart_getchar(void)
{
    while( !(USART3->SR & USART_SR_RXNE)); // Wait until RXNE (Read Data Register Not Empty) is set
    return (char)(USART3->DR & 0xFF); // Read the received character from the data register
}