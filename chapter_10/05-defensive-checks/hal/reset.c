#include "reset.h"
#include "stm32f4xx.h"

/*
 * The reset flags in RCC_CSR are sticky: they survive every reset except
 * a power-on, and they accumulate until RMVF clears them. Reading them
 * once at startup and clearing them right away keeps each boot honest.
 * The order of the tests matters, because some resets set more than one
 * flag.
 */
reset_cause_t reset_read_cause(void)
{
    uint32_t flags = RCC->CSR;
    reset_cause_t cause = RESET_CAUSE_OTHER;

    if ((flags & RCC_CSR_IWDGRSTF) != 0u)
    {
        cause = RESET_CAUSE_WATCHDOG;
    }
    else if ((flags & RCC_CSR_SFTRSTF) != 0u)
    {
        cause = RESET_CAUSE_SOFTWARE;
    }
    else if ((flags & RCC_CSR_PORRSTF) != 0u)
    {
        cause = RESET_CAUSE_POWER_ON;
    }
    else if ((flags & RCC_CSR_PINRSTF) != 0u)
    {
        cause = RESET_CAUSE_PIN;
    }

    RCC->CSR |= RCC_CSR_RMVF;

    return cause;
}

void reset_system(void)
{
    NVIC_SystemReset();
}
