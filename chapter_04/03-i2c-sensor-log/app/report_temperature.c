#include "report_temperature.h"
#include "log.h"
#include <stdio.h>

void report_temperature(float temperature)
{
    char message[32];

    snprintf(message, sizeof(message),
             "temperature: %.2f C",
             (double)temperature);

    log_print(LOG_INFO, message);
}
