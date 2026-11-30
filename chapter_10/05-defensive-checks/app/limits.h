#ifndef APP_LIMITS_H
#define APP_LIMITS_H

#include <stdbool.h>
#include <stdint.h>

void limits_reset(void);
void limits_check_temperature(float celsius);
void limits_check_probe(uint16_t raw);
bool limits_temperature_high(void);
bool limits_probe_high(void);
bool limits_temperature_plausible(float celsius);

#endif // APP_LIMITS_H
