#ifndef DRIVERS_RECOVERY_H
#define DRIVERS_RECOVERY_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t cause;
    uint32_t status;
    uint32_t detail;
    uint32_t address;
} recovery_fault_t;

void recovery_init(void);
const char *recovery_cause_name(void);
bool recovery_after_failure(void);
uint32_t recovery_failure_count(void);
bool recovery_was_active(void);
void recovery_note_active(bool active);
void recovery_mark_stable(void);
void recovery_save_fault(const recovery_fault_t *fault);
bool recovery_last_fault(recovery_fault_t *fault);
bool recovery_fault_pending(void);

#endif // DRIVERS_RECOVERY_H
