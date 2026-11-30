#include "fault.h"
#include "recovery.h"
#include "blink_code.h"
#include "cpu.h"
#include "reset.h"

/*
 * Every failure that the firmware cannot continue from ends here: write
 * down what happened where a reset cannot erase it, put the outputs in a
 * harmless state, show the cause on the user LED, and start again. The
 * value of each cause doubles as its blink code. Nothing on this path
 * relies on RAM, which the failure may have corrupted, and a second fault
 * while it runs goes straight to the reset.
 */
#define FAULT_BLINK_REPEATS 2u

__attribute__((weak)) void fault_safe_state(void)
{
}

void fault_stop(fault_cause_t cause, uint32_t status, uint32_t detail,
                uint32_t address)
{
    const recovery_fault_t fault =
    {
        .cause = (uint32_t)cause,
        .status = status,
        .detail = detail,
        .address = address
    };

    cpu_disable_interrupts();

    if (recovery_fault_pending())
    {
        reset_system();
    }

    recovery_save_fault(&fault);
    fault_safe_state();
    blink_code_signal((uint8_t)cause, FAULT_BLINK_REPEATS);
    reset_system();
}

void fault_assert_failed(uint32_t line)
{
    fault_stop(FAULT_ASSERT, 0u, line, 0u);
}

void HardFault_Handler(void)
{
    fault_stop(FAULT_PROCESSOR, cpu_fault_status(),
               cpu_hard_fault_status(), cpu_fault_address());
}
