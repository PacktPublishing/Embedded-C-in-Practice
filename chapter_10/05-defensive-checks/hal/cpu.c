#include "cpu.h"

#include "stm32f4xx.h"

uint32_t cpu_get_stack_pointer(void)
{
    return __get_MSP();
}

void cpu_disable_interrupts(void)
{
    __disable_irq();
}

uint32_t cpu_fault_status(void)
{
    return SCB->CFSR;
}

uint32_t cpu_hard_fault_status(void)
{
    return SCB->HFSR;
}

uint32_t cpu_fault_address(void)
{
    uint32_t status = SCB->CFSR;

    if ((status & SCB_CFSR_BFARVALID_Msk) != 0u)
    {
        return SCB->BFAR;
    }

    if ((status & SCB_CFSR_MMARVALID_Msk) != 0u)
    {
        return SCB->MMFAR;
    }

    return 0u;
}

/*
 * The cycle counter belongs to the DWT unit, the same block that provides
 * watchpoints. It counts processor clock cycles while the core runs, and
 * it needs TRCENA in DEMCR even when no debugger is connected.
 */
void cpu_cycle_counter_start(void)
{
    if ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) != 0u)
    {
        return;
    }

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0u;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t cpu_cycles(void)
{
    return DWT->CYCCNT;
}
