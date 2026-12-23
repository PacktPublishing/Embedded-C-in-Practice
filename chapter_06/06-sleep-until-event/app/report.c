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

    log_print(LOG_INFO, message);
}

void report_status(bool sensor_active, uint32_t loop_passes)
{
    char message[80];

    snprintf(message, sizeof(message),
             "status: acquisition %s, loop passes in last 5 s: %lu",
             sensor_active ? "on" : "off",
             (unsigned long)loop_passes);

    log_print(LOG_INFO, message);
}

void report_soil_moisture(uint16_t raw)
{
    char message[32];

    snprintf(message, sizeof(message),
             "soil moisture (raw): %u",
             (unsigned int)raw);

    log_print(LOG_INFO, message);
}

void report_fan_speed(uint8_t percent)
{
    char message[32];

    snprintf(message, sizeof(message),
             "fan speed: %u %%", (unsigned int)percent);

    log_print(LOG_INFO, message);
}