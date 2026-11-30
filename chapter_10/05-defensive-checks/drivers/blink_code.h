#ifndef DRIVERS_BLINK_CODE_H
#define DRIVERS_BLINK_CODE_H

#include <stdint.h>

void blink_code_halt(uint8_t code);
void blink_code_signal(uint8_t code, uint8_t repeats);

#endif // DRIVERS_BLINK_CODE_H
