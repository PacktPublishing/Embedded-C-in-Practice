#ifndef APP_REPORT_H
#define APP_REPORT_H

#include <stdbool.h>
#include <stdint.h>

#include "recovery.h"

void report_temperature(float temperature);
void report_soil_moisture(uint16_t raw);
void report_fan_speed(uint8_t percent);
void report_stack_unused(uint32_t bytes);
void report_reset(const char *cause, uint32_t failures);
void report_events_dropped(uint32_t total);
void report_fault(const recovery_fault_t *fault);

#endif // APP_REPORT_H
