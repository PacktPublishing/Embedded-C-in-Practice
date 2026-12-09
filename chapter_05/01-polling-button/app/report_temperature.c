#include "report_temperature.h"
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
