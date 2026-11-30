#ifndef HAL_BACKUP_H
#define HAL_BACKUP_H

#include <stdint.h>

#define BACKUP_REGISTER_COUNT 20u

void backup_init(void);
uint32_t backup_read(uint8_t index);
void backup_write(uint8_t index, uint32_t value);

#endif // HAL_BACKUP_H
