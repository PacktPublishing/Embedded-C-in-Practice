#ifndef DRIVERS_WATCHDOG_H
#define DRIVERS_WATCHDOG_H

#include <stdbool.h>

bool watchdog_start(void);
void watchdog_feed(void);

#endif // DRIVERS_WATCHDOG_H
