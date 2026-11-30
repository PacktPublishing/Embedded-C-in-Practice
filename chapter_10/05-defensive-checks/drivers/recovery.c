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
#define SLOT_FAULT_CAUSE   2u
#define SLOT_FAULT_STATUS  3u
#define SLOT_FAULT_DETAIL  4u
#define SLOT_FAULT_ADDRESS 5u

static reset_cause_t cause;
static bool after_failure;
static bool active;
static recovery_fault_t last_fault;

void recovery_init(void)
{
    backup_init();
    cause = reset_read_cause();

    last_fault.cause = backup_read(SLOT_FAULT_CAUSE);
    last_fault.status = backup_read(SLOT_FAULT_STATUS);
    last_fault.detail = backup_read(SLOT_FAULT_DETAIL);
    last_fault.address = backup_read(SLOT_FAULT_ADDRESS);
    backup_write(SLOT_FAULT_CAUSE, 0u);

    if ((cause != RESET_CAUSE_SOFTWARE) &&
        (cause != RESET_CAUSE_WATCHDOG))
    {
        last_fault.cause = 0u;
    }

    after_failure = (cause == RESET_CAUSE_WATCHDOG) ||
                    (last_fault.cause != 0u);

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

void recovery_save_fault(const recovery_fault_t *fault)
{
    backup_write(SLOT_FAULT_STATUS, fault->status);
    backup_write(SLOT_FAULT_DETAIL, fault->detail);
    backup_write(SLOT_FAULT_ADDRESS, fault->address);
    backup_write(SLOT_FAULT_CAUSE, fault->cause);
}

bool recovery_last_fault(recovery_fault_t *fault)
{
    *fault = last_fault;

    return last_fault.cause != 0u;
}

bool recovery_fault_pending(void)
{
    return backup_read(SLOT_FAULT_CAUSE) != 0u;
}
