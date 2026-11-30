#ifndef DRIVERS_RECOVERY_H
#define DRIVERS_RECOVERY_H

#include <stdbool.h>
#include <stdint.h>

void recovery_init(void);
const char *recovery_cause_name(void);
bool recovery_after_failure(void);
uint32_t recovery_failure_count(void);
bool recovery_was_active(void);
void recovery_note_active(bool active);
void recovery_mark_stable(void);

#endif // DRIVERS_RECOVERY_H
