#include "dwt_init.h"

// @brief: Initializes the DWT cycle counter for precise timing measurements.
// The DWT (Data Watchpoint and Trace) unit provides a cycle counter that can be used for profiling and benchmarking code execution time. 
// This function enables the DWT unit and starts the cycle counter.
void dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; // DEMCR is the Debug Exception and Monitor Control Register
    DWT->CYCCNT = 0; //CYCCNT is the Cycle Count Register
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; //DWT_CTRL is the Control Register for the DWT
}

void delay_ms(uint32_t ms)
{
    uint32_t ticks = ms * (SystemCoreClock / 1000U);
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < ticks) {}
}

