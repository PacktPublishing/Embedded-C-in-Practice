#ifndef DRIVERS_FAULT_H
#define DRIVERS_FAULT_H

#include <stdint.h>

typedef enum
{
    FAULT_NONE = 0,
    FAULT_STACK = 2,
    FAULT_PROCESSOR = 3,
    FAULT_ASSERT = 4
} fault_cause_t;

#define ASSERT(condition)                      \
    do                                         \
    {                                          \
        if (!(condition))                      \
        {                                      \
            fault_assert_failed(__LINE__);     \
        }                                      \
    } while (0)

void fault_safe_state(void);
void fault_assert_failed(uint32_t line);
void fault_stop(fault_cause_t cause, uint32_t status, uint32_t detail,
                uint32_t address);

#endif // DRIVERS_FAULT_H
