#include "iwdg.h"
#include "stm32f4xx.h"

/*
 * The independent watchdog counts down on the LSI, a 32 kHz RC oscillator
 * of its own. A prescaler of 32 gives one count per millisecond at the
 * nominal frequency, so the reload value is the timeout in milliseconds,
 * minus one. The real timeout follows the real LSI frequency.
 */
#define IWDG_KEY_ENABLE       0xCCCCu
#define IWDG_KEY_UNLOCK       0x5555u
#define IWDG_KEY_REFRESH      0xAAAAu

#define IWDG_LSI_NOMINAL_HZ   32000u
#define IWDG_PRESCALER        32u
#define IWDG_PRESCALER_DIV32  3u
#define IWDG_RELOAD_MAX       0xFFFu
#define IWDG_UPDATE_GUARD     100000u

_Static_assert(IWDG_LSI_NOMINAL_HZ / IWDG_PRESCALER == 1000u,
               "the prescaler no longer gives one count per ms");

iwdg_status_t iwdg_start(uint32_t timeout_ms)
{
    if ((timeout_ms == 0u) || ((timeout_ms - 1u) > IWDG_RELOAD_MAX))
    {
        return IWDG_ERROR_INVALID_ARG;
    }

    DBGMCU->APB1FZ |= DBGMCU_APB1_FZ_DBG_IWDG_STOP;

    IWDG->KR = IWDG_KEY_ENABLE;
    IWDG->KR = IWDG_KEY_UNLOCK;
    IWDG->PR = IWDG_PRESCALER_DIV32;
    IWDG->RLR = timeout_ms - 1u;

    uint32_t guard = 0u;

    while (IWDG->SR != 0u)
    {
        if (++guard > IWDG_UPDATE_GUARD)
        {
            return IWDG_ERROR_TIMEOUT;
        }
    }

    IWDG->KR = IWDG_KEY_REFRESH;

    return IWDG_OK;
}

void iwdg_refresh(void)
{
    IWDG->KR = IWDG_KEY_REFRESH;
}
