#include "watchdog.h"
#include "iwdg.h"

/*
 * The timeout is a system decision, so it lives here and not in the HAL.
 * It must be longer than the slowest legitimate pass of the main loop.
 */
#define WATCHDOG_TIMEOUT_MS 500u

_Static_assert((WATCHDOG_TIMEOUT_MS >= 1u) &&
               (WATCHDOG_TIMEOUT_MS <= 4096u),
               "the timeout does not fit the 12-bit reload register");

bool watchdog_start(void)
{
    return iwdg_start(WATCHDOG_TIMEOUT_MS) == IWDG_OK;
}

void watchdog_feed(void)
{
    iwdg_refresh();
}
