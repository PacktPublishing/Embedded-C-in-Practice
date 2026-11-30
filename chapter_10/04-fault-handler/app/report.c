#include "report.h"
#include "log.h"
#include <stdint.h>
#include <stdio.h>

void report_temperature(float temperature)
{
    char message[32];

    float scaled = temperature * 100.0f;
    int32_t centi = (int32_t)((scaled >= 0.0f) ? (scaled + 0.5f)
                                                 : (scaled - 0.5f));

    const char *sign = (centi < 0) ? "-" : "";
    uint32_t magnitude = (uint32_t)((centi < 0) ? -centi : centi);

    snprintf(message, sizeof(message), "temperature: %s%lu.%02lu C", sign,
             (unsigned long)(magnitude / 100U),
             (unsigned long)(magnitude % 100U));

    log_info(message);
}

void report_soil_moisture(uint16_t raw)
{
    char message[32];

    snprintf(message, sizeof(message),
             "soil moisture (raw): %u",
             (unsigned int)raw);

    log_info(message);
}

void report_fan_speed(uint8_t percent)
{
    char message[32];

    snprintf(message, sizeof(message),
             "fan speed: %u %%", (unsigned int)percent);

    log_info(message);
}

void report_stack_unused(uint32_t bytes)
{
    char message[32];

    snprintf(message, sizeof(message),
             "stack: %lu bytes never used", (unsigned long)bytes);

    log_info(message);
}

void report_reset(const char *cause, uint32_t failures)
{
    char message[48];

    snprintf(message, sizeof(message),
             "reset: %s, failures in a row: %lu",
             cause, (unsigned long)failures);

    log_info(message);
}

void report_events_dropped(uint32_t total)
{
    char message[40];

    snprintf(message, sizeof(message),
             "events: %lu dropped so far", (unsigned long)total);

    log_warning(message);
}

void report_fault(const recovery_fault_t *fault)
{
    char message[80];

    snprintf(message, sizeof(message),
             "fault: cause %lu, status 0x%08lx, detail 0x%08lx, "
             "address 0x%08lx",
             (unsigned long)fault->cause, (unsigned long)fault->status,
             (unsigned long)fault->detail, (unsigned long)fault->address);

    log_error(message);
}
