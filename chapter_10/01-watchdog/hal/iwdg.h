#ifndef HAL_IWDG_H
#define HAL_IWDG_H

#include <stdint.h>

typedef enum
{
    IWDG_OK = 0,
    IWDG_ERROR_INVALID_ARG,
    IWDG_ERROR_TIMEOUT
} iwdg_status_t;

iwdg_status_t iwdg_start(uint32_t timeout_ms);
void iwdg_refresh(void);

#endif // HAL_IWDG_H
