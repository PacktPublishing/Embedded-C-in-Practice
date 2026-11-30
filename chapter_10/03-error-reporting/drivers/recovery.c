#include "recovery.h"
#include "backup.h"
#include "reset.h"

/*
 * What the firmware needs to remember across a reset, kept in backup
 * registers: how many unexpected resets happened in a row, and whether
 * the system was doing its job when the last one hit.
 */
#define SLOT_FAILURE_COUNT 0u
#define SLOT_WAS_ACTIVE    1u

static reset_cause_t cause;
static bool after_failure;
static bool active;

void recovery_init(void)
{
    backup_init();
    cause = reset_read_cause();
    after_failure = (cause == RESET_CAUSE_WATCHDOG);

    if (after_failure)
    {
        uint32_t count = backup_read(SLOT_FAILURE_COUNT) + 1u;

        backup_write(SLOT_FAILURE_COUNT, count);
    }
    else
    {
        backup_write(SLOT_FAILURE_COUNT, 0u);
        backup_write(SLOT_WAS_ACTIVE, 0u);
    }

    active = (backup_read(SLOT_WAS_ACTIVE) != 0u);
}

const char *recovery_cause_name(void)
{
    switch (cause)
    {
        case RESET_CAUSE_POWER_ON:
            return "power-on";

        case RESET_CAUSE_PIN:
            return "reset pin";

        case RESET_CAUSE_WATCHDOG:
            return "watchdog";

        case RESET_CAUSE_SOFTWARE:
            return "software";

        default:
            return "other";
    }
}

bool recovery_after_failure(void)
{
    return after_failure;
}

uint32_t recovery_failure_count(void)
{
    return backup_read(SLOT_FAILURE_COUNT);
}

bool recovery_was_active(void)
{
    return active;
}

void recovery_note_active(bool now_active)
{
    if (now_active != active)
    {
        active = now_active;
        backup_write(SLOT_WAS_ACTIVE, active ? 1u : 0u);
    }
}

void recovery_mark_stable(void)
{
    backup_write(SLOT_FAILURE_COUNT, 0u);
}
