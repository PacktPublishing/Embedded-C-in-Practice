#include "blink_code.h"
#include "led.h"
#include "cpu.h"
#include "systick.h"
#include "watchdog.h"

#define BLINK_ON_MS    200u
#define BLINK_OFF_MS   300u
#define BLINK_PAUSE_MS 1500u

/*
 * Busy-waits on the SysTick counter, which keeps counting with
 * interrupts disabled. Requires system_timer_init() to have run.
 */
static void wait_ms_fed(uint32_t ms)
{
    while (ms > 0u)
    {
        if (systick_has_wrapped())
        {
            watchdog_feed();
            ms--;
        }
    }
}

static void wait_ms(uint32_t ms)
{
    while (ms > 0u)
    {
        if (systick_has_wrapped())
        {
            ms--;
        }
    }
}

void blink_code_halt(uint8_t code)
{
    cpu_disable_interrupts();

    for (;;)
    {
        for (uint8_t i = 0u; i < code; i++)
        {
            led_set(true);
            wait_ms(BLINK_ON_MS);
            led_set(false);
            wait_ms(BLINK_OFF_MS);
        }

        wait_ms(BLINK_PAUSE_MS);
    }
}

/*
 * Shows the code a given number of times and returns, so that the caller
 * can reset the system. It feeds the watchdog while it waits, because
 * one round of a code is longer than the watchdog timeout.
 */
void blink_code_signal(uint8_t code, uint8_t repeats)
{
    cpu_disable_interrupts();

    for (uint8_t round = 0u; round < repeats; round++)
    {
        for (uint8_t i = 0u; i < code; i++)
        {
            led_set(true);
            wait_ms_fed(BLINK_ON_MS);
            led_set(false);
            wait_ms_fed(BLINK_OFF_MS);
        }

        wait_ms_fed(BLINK_PAUSE_MS);
    }
}
