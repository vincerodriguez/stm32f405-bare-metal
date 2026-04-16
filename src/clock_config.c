#include "clock_config.h"

void clock_init(void)
{
    RCC->CR |= RCC_CR_HSEON; // Enable HSE
    while (!(RCC->CR & RCC_CR_HSERDY)); // Wait until HSE is ready
    FLASH->ACR = FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;

    RCC->PLLCFGR = (12u  << RCC_PLLCFGR_PLLM_Pos)
                  | (336u << RCC_PLLCFGR_PLLN_Pos)
                  | (0u   << RCC_PLLCFGR_PLLP_Pos)   /* 0 = divide by 2 */
                  | RCC_PLLCFGR_PLLSRC_HSE
                  | (7u   << RCC_PLLCFGR_PLLQ_Pos);

    RCC->CR |= RCC_CR_PLLON; // Enable PLL
    while (!(RCC->CR & RCC_CR_PLLRDY)); // Wait until PLL is on

    /*Configure bus prescalers
     * AHB  = SYSCLK / 1  = 168MHz
     * APB1 = AHB / 4     = 42MHz  (max 42MHz)
     * APB2 = AHB / 2     = 84MHz  (max 84MHz)
     */
    RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV4
               | RCC_CFGR_PPRE2_DIV2;

    /*Select PLL as system clock source */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;

    /* Wait until PLL is used as system clock */
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
    {
        /* If this hangs, the switch failed */
    }

    /* Update the SystemCoreClock variable so other code
     * (SysTick, UART baud rate, etc.) uses the right frequency */
    SystemCoreClockUpdate();
}