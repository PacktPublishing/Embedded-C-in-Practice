#ifndef HAL_RESET_H
#define HAL_RESET_H

typedef enum
{
    RESET_CAUSE_POWER_ON,
    RESET_CAUSE_PIN,
    RESET_CAUSE_WATCHDOG,
    RESET_CAUSE_SOFTWARE,
    RESET_CAUSE_OTHER
} reset_cause_t;

reset_cause_t reset_read_cause(void);
void reset_system(void);

#endif // HAL_RESET_H
